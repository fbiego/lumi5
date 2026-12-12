#include "tab5_weather.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "apps/tab5_weather_api.h"
#include "bsp/esp-bsp.h"
#include "custom/app_screens/app_screens.h"
#include "custom/keyboard/keyboard.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs.h"

#define WEATHER_NVS_KEY "weather_city_v1"
#define REFRESH_INTERVAL_US (15LL * 60 * 1000000)
#define RETRY_INTERVAL_US (60LL * 1000000)

typedef struct {
    lv_obj_t *city;
    lv_obj_t *status;
    lv_obj_t *results;
    lv_obj_t *forecast;
    lv_obj_t *overlay;
    lv_timer_t *timer;
    uint32_t id;
    weather_place_t matches[WEATHER_MAX_PLACES];
} weather_view_t;

typedef enum { SEARCH_CITY, GET_FORECAST } weather_job_kind_t;

typedef struct {
    weather_job_kind_t kind;
    uint32_t view_id;
    weather_place_t place;
    char query[WEATHER_QUERY_SIZE];
    union {
        weather_forecast_t forecast;
        struct {
            weather_place_t places[WEATHER_MAX_PLACES];
            size_t count;
        } matches;
    } result;
} weather_job_t;

static const char *TAG = "weather";
static weather_view_t *active;
static uint32_t view_id;
static weather_place_t selected_city;
static weather_forecast_t cached_forecast;
static int64_t updated_at_us;
static int64_t last_attempt_us;
static bool busy;

static void maybe_refresh(weather_view_t *view, bool manual);
static void select_city(lv_event_t *event);

static bool wifi_connected(void)
{
    return lv_subject_get_int(sb_wifi_connected) != 0;
}

static bool save_city(const weather_place_t *place)
{
    nvs_handle_t handle;
    if (nvs_open("lumia", NVS_READWRITE, &handle) != ESP_OK) return false;
    esp_err_t err = nvs_set_blob(handle, WEATHER_NVS_KEY, place, sizeof(*place));
    if (err == ESP_OK) err = nvs_commit(handle);
    nvs_close(handle);
    return err == ESP_OK;
}

static void restore_city(void)
{
    nvs_handle_t handle;
    if (nvs_open("lumia", NVS_READONLY, &handle) != ESP_OK) return;
    weather_place_t place;
    size_t size = sizeof(place);
    if (nvs_get_blob(handle, WEATHER_NVS_KEY, &place, &size) == ESP_OK && size == sizeof(place) &&
        place.name[0] && memchr(place.name, '\0', sizeof(place.name)) &&
        memchr(place.region, '\0', sizeof(place.region)) &&
        place.latitude_e5 >= -9000000 && place.latitude_e5 <= 9000000 &&
        place.longitude_e5 >= -18000000 && place.longitude_e5 <= 18000000) {
        selected_city = place;
    }
    nvs_close(handle);
}

static lv_obj_t *make_label(lv_obj_t *parent, const char *text, bool title)
{
    lv_obj_t *label = title ? wp_title_create(parent) : wp_text_create(parent);
    if (label) lv_label_set_text(label, text);
    return label;
}

static void set_forecast_status(weather_view_t *view)
{
    if (!selected_city.name[0]) {
        lv_label_set_text(view->status, "Choose a city to see its weather.");
    } else if (!wifi_connected()) {
        lv_label_set_text(view->status, updated_at_us ? "Offline. Showing the last forecast."
                                                      : "Connect to Wi-Fi to load weather.");
    } else if (updated_at_us) {
        const char *time = cached_forecast.local_time;
        lv_label_set_text_fmt(view->status, "Conditions at %.5s local time · %.10s", time + 11, time);
    } else {
        lv_label_set_text(view->status, "Forecast pending.");
    }
}

static void render_forecast(weather_view_t *view)
{
    lv_obj_clean(view->forecast);
    lv_obj_set_hidden(view->forecast, !updated_at_us);
    if (!updated_at_us) return;

    const weather_forecast_t *forecast = &cached_forecast;
    lv_obj_t *temperature = make_label(view->forecast, "", true);
    if (temperature) {
        lv_obj_set_style_text_font(temperature, font_inter_120, LV_PART_MAIN);
        lv_label_set_text_fmt(temperature, "%d°C", forecast->temperature);
    }
    make_label(view->forecast, tab5_weather_conditions(forecast->code), false);
    lv_obj_t *today = make_label(view->forecast, "", false);
    if (today) lv_label_set_text_fmt(today, "High %d°C  /  Low %d°C", forecast->days[0].high, forecast->days[0].low);

    make_label(view->forecast, "Next three days", true);
    for (int i = 1; i < WEATHER_DAYS; i++) {
        const weather_day_t *day = &forecast->days[i];
        char detail[96];
        lv_snprintf(detail, sizeof(detail), "%s  /  %d°C high  /  %d°C low",
                    tab5_weather_conditions(day->code), day->high, day->low);
        lv_obj_t *row = app_preview_row_create(view->forecast, day->date, detail);
        lv_obj_t *label = row ? lv_obj_get_child_by_type(row, 1, &lv_label_class) : NULL;
        if (label) lv_label_set_long_mode(label, LV_LABEL_LONG_MODE_WRAP);
    }
}

static void show_search_status(weather_view_t *view, const char *text)
{
    lv_obj_clean(view->results);
    lv_obj_set_hidden(view->results, false);
    make_label(view->results, text, false);
}

static void show_matches(weather_view_t *view, const weather_job_t *job)
{
    if (!job->result.matches.count) {
        show_search_status(view, "No matching cities. Try a different name.");
        return;
    }
    lv_obj_clean(view->results);
    lv_obj_set_hidden(view->results, false);
    make_label(view->results, "Select a matching city", true);
    for (size_t i = 0; i < job->result.matches.count; i++) {
        weather_place_t *place = &view->matches[i];
        *place = job->result.matches.places[i];
        lv_obj_t *row = app_preview_row_create(view->results, place->name, place->region);
        if (!row) continue;
        lv_obj_set_clickable(row, true);
        lv_obj_t *label = lv_obj_get_child_by_type(row, 1, &lv_label_class);
        if (label) lv_label_set_long_mode(label, LV_LABEL_LONG_MODE_WRAP);
        lv_obj_add_event_cb(row, select_city, LV_EVENT_CLICKED, place);
    }
}

static void weather_task(void *arg)
{
    weather_job_t *job = arg;
    bool success;
    if (job->kind == SEARCH_CITY) {
        success = tab5_weather_search(job->query, job->result.matches.places, &job->result.matches.count);
    } else {
        success = tab5_weather_forecast(&job->place, &job->result.forecast);
    }
    if (!success) ESP_LOGW(TAG, "Open-Meteo %s failed", job->kind == SEARCH_CITY ? "search" : "forecast");

    if (bsp_display_lock(0)) {
        busy = false;
        if (job->kind == SEARCH_CITY) {
            if (active && active->id == job->view_id) {
                if (success) show_matches(active, job);
                else show_search_status(active, "City search failed. Try again.");
            } else if (active) {
                maybe_refresh(active, false);
            }
        } else if (success) {
            cached_forecast = job->result.forecast;
            updated_at_us = esp_timer_get_time();
            if (active) {
                render_forecast(active);
                set_forecast_status(active);
            }
        } else if (active) {
            lv_label_set_text(active->status, updated_at_us ? "Refresh failed. Showing the last forecast."
                                                           : "Could not load weather. Try Refresh.");
        }
        bsp_display_unlock();
    }
    free(job);
    vTaskDelete(NULL);
}

static bool start_job(weather_view_t *view, weather_job_kind_t kind, const char *query)
{
    if (busy) return false;
    weather_job_t *job = calloc(1, sizeof(*job));
    if (!job) return false;
    job->kind = kind;
    job->view_id = view->id;
    if (query) strlcpy(job->query, query, sizeof(job->query));
    else job->place = selected_city;
    busy = true;
    if (xTaskCreate(weather_task, "weather", 8192, job, 3, NULL) == pdPASS) return true;
    busy = false;
    free(job);
    return false;
}

static void maybe_refresh(weather_view_t *view, bool manual)
{
    if (!selected_city.name[0] || !wifi_connected()) {
        set_forecast_status(view);
        return;
    }
    if (busy) return;
    int64_t now = esp_timer_get_time();
    if (!manual && ((updated_at_us && now - updated_at_us < REFRESH_INTERVAL_US) ||
                    (last_attempt_us && now - last_attempt_us < RETRY_INTERVAL_US))) return;
    last_attempt_us = now;
    if (start_job(view, GET_FORECAST, NULL)) lv_label_set_text(view->status, "Updating weather…");
    else lv_label_set_text(view->status, "Could not start weather refresh. Try again.");
}

static void select_city(lv_event_t *event)
{
    weather_view_t *view = active;
    if (!view) return;
    const weather_place_t *place = lv_event_get_user_data(event);
    if (busy) {
        lv_label_set_text(view->status, "Please wait for the current request to finish.");
        return;
    }
    if (!save_city(place)) {
        lv_label_set_text(view->status, "Could not save this city. Try again.");
        return;
    }
    selected_city = *place;
    updated_at_us = 0;
    last_attempt_us = 0;
    lv_obj_clean(view->results);
    lv_obj_set_hidden(view->results, true);
    lv_label_set_text_fmt(view->city, "%s%s%s", selected_city.name, selected_city.region[0] ? ", " : "",
                          selected_city.region);
    render_forecast(view);
    maybe_refresh(view, true);
}

static void close_dialog(weather_view_t *view)
{
    if (!view->overlay) return;
    lv_obj_delete(view->overlay);
    view->overlay = NULL;
}

static void cancel_search(lv_event_t *event)
{
    close_dialog(lv_event_get_user_data(event));
}

static void submit_search(lv_event_t *event)
{
    weather_view_t *view = lv_event_get_user_data(event);
    lv_obj_t *dialog = lv_obj_get_child(view->overlay, 0);
    lv_obj_t *field = lv_obj_get_child_by_type(dialog, 0, &lv_textarea_class);
    lv_obj_t *help = lv_obj_get_child_by_type(dialog, 1, &lv_label_class);
    const char *query = lv_textarea_get_text(field);
    while (isspace((unsigned char)*query)) query++;
    size_t length = strlen(query);
    while (length && isspace((unsigned char)query[length - 1])) length--;
    if (length < 2 || length >= WEATHER_QUERY_SIZE) {
        lv_label_set_text(help, length < 2 ? "Enter at least two characters." : "Try a shorter city name.");
        return;
    }
    if (!wifi_connected()) {
        lv_label_set_text(help, "Connect to Wi-Fi to search for a city.");
        return;
    }

    char trimmed[WEATHER_QUERY_SIZE];
    memcpy(trimmed, query, length);
    trimmed[length] = '\0';
    if (!start_job(view, SEARCH_CITY, trimmed)) {
        lv_label_set_text(help, "Could not start the search. Try again in a moment.");
        return;
    }
    close_dialog(view);
    show_search_status(view, "Searching for cities…");
}

static void search_clicked(lv_event_t *event)
{
    weather_view_t *view = lv_event_get_user_data(event);
    if (view->overlay) return;
    if (!wifi_connected()) {
        show_search_status(view, "Connect to Wi-Fi to search for a city.");
        return;
    }

    lv_obj_t *screen = lv_obj_get_screen(view->city);
    view->overlay = lv_obj_create(screen);
    if (!view->overlay) return;
    lv_obj_null_on_delete(&view->overlay);
    lv_obj_remove_style_all(view->overlay);
    lv_obj_set_size(view->overlay, lv_pct(100), lv_pct(100));
    lv_obj_center(view->overlay);
    lv_obj_set_style_bg_color(view->overlay, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(view->overlay, LV_OPA_50, LV_PART_MAIN);
    lv_obj_set_clickable(view->overlay, true);
    lv_obj_set_scrollable(view->overlay, false);

    lv_obj_t *dialog = wp_dialog_text_input_create(view->overlay, "Choose a city",
                                                   "Enter your city name.", false);
    lv_obj_t *field = dialog ? lv_obj_get_child_by_type(dialog, 0, &lv_textarea_class) : NULL;
    lv_obj_t *help = dialog ? lv_obj_get_child_by_type(dialog, 1, &lv_label_class) : NULL;
    lv_obj_t *save = dialog ? lv_obj_find_by_name(dialog, "save_button") : NULL;
    lv_obj_t *cancel = dialog ? lv_obj_find_by_name(dialog, "cancel_button") : NULL;
    if (!field || !help || !save || !cancel) {
        close_dialog(view);
        return;
    }
    lumia_keyboard_align_dialog(dialog);
    lv_textarea_set_one_line(field, true);
    lv_textarea_set_max_length(field, WEATHER_QUERY_SIZE - 1);
    lv_textarea_set_placeholder_text(field, "City name");
    lv_obj_t *button_text = lv_obj_get_child_by_type(save, 0, &lv_label_class);
    if (button_text) lv_label_set_text(button_text, "Search");
    lv_obj_add_event_cb(save, submit_search, LV_EVENT_CLICKED, view);
    lv_obj_add_event_cb(field, submit_search, LV_EVENT_READY, view);
    lv_obj_add_event_cb(cancel, cancel_search, LV_EVENT_CLICKED, view);
}

static void refresh_clicked(lv_event_t *event)
{
    maybe_refresh(lv_event_get_user_data(event), true);
}

static void refresh_timer(lv_timer_t *timer)
{
    maybe_refresh(lv_timer_get_user_data(timer), false);
}

static void wifi_changed(lv_observer_t *observer, lv_subject_t *subject)
{
    (void)subject;
    weather_view_t *view = lv_observer_get_user_data(observer);
    set_forecast_status(view);
    maybe_refresh(view, false);
}

static void screen_deleted(lv_event_t *event)
{
    weather_view_t *view = lv_event_get_user_data(event);
    if (active == view) active = NULL;
    close_dialog(view);
    if (view->timer) lv_timer_delete(view->timer);
    lv_free(view);
}

static void attach_weather(lv_obj_t *screen)
{
    lv_obj_t *page = lv_obj_get_child(screen, 0);
    lv_obj_t *body = page ? app_page_get_body(page) : NULL;
    if (!body) return;

    weather_view_t *view = lv_zalloc(sizeof(*view));
    if (!view) return;
    lv_obj_clean(body);
    lv_obj_t *controls = app_panel_create(body);
    view->results = app_panel_create(body);
    view->forecast = app_panel_create(body);
    lv_obj_t *credits = app_panel_create(body);
    if (!controls || !view->results || !view->forecast || !credits) goto failed;

    view->city = make_label(controls, "Weather location", true);
    view->status = make_label(controls, "", false);
    lv_obj_t *search = wp_button_create(controls, "Choose city", "none");
    lv_obj_t *refresh = wp_button_create(controls, "Refresh weather", "none");
    if (!view->city || !view->status || !search || !refresh ||
        !lv_obj_add_event_cb(screen, screen_deleted, LV_EVENT_DELETE, view)) goto failed;

    make_label(credits, "Weather by Open-Meteo · City data by GeoNames", false);
    view->id = ++view_id;
    active = view;
    if (selected_city.name[0]) {
        lv_label_set_text_fmt(view->city, "%s%s%s", selected_city.name,
                              selected_city.region[0] ? ", " : "", selected_city.region);
    }
    lv_obj_set_width(search, lv_pct(100));
    lv_obj_set_width(refresh, lv_pct(100));
    lv_obj_set_clickable(search, true);
    lv_obj_set_clickable(refresh, true);
    lv_obj_add_event_cb(search, search_clicked, LV_EVENT_CLICKED, view);
    lv_obj_add_event_cb(refresh, refresh_clicked, LV_EVENT_CLICKED, view);
    lv_obj_set_hidden(view->results, true);
    render_forecast(view);
    view->timer = lv_timer_create(refresh_timer, 30000, view);
    lv_subject_add_observer_obj(sb_wifi_connected, wifi_changed, screen, view);
    return;

failed:
    lv_obj_clean(body);
    make_label(body, "Could not open Weather.", false);
    lv_free(view);
}

void tab5_weather_init(void)
{
    restore_city();
    lumia_app_screens_set_weather(attach_weather);
}
