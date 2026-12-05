#include "tab5_radio_ui.h"

#include <string.h>

#include "custom/app_screens/app_screens.h"
#include "custom/keyboard/keyboard.h"
#include "lumia.h"
#include "media/tab5_radio.h"
#include "nvs.h"

enum {
    PRESET_COUNT = 2, MAX_SAVED_LINKS = 8, STATION_NAME_SIZE = 80,
    MEDIA_STOPPED = 0, MEDIA_PAUSED = 1, MEDIA_PLAYING = 2,
};

typedef struct {
    char name[STATION_NAME_SIZE];
    char url[TAB5_RADIO_URL_SIZE];
} radio_station_t;

typedef struct {
    lv_obj_t *title;
    lv_obj_t *status;
    lv_obj_t *stations;
    lv_obj_t *add;
    lv_obj_t *overlay;
    tab5_radio_status_t displayed_status;
} radio_view_t;

static const char *NVS_NAMESPACE = "radio";
static const char *NVS_LINKS_KEY = "links";
static char saved_links[MAX_SAVED_LINKS][TAB5_RADIO_URL_SIZE];
static radio_station_t presets[PRESET_COUNT];
static radio_station_t selected;
static radio_view_t *active_view;
static bool paused;

static bool radio_is_active(tab5_radio_status_t state)
{
    return state == TAB5_RADIO_PLAYING || state == TAB5_RADIO_CONNECTING ||
           state == TAB5_RADIO_BUFFERING;
}

static void publish_media_state(tab5_radio_status_t status)
{
    int state = radio_is_active(status) ? MEDIA_PLAYING : paused ? MEDIA_PAUSED : MEDIA_STOPPED;
    const char *track = state == MEDIA_STOPPED ? "" : selected.name;
    const char *app = state == MEDIA_STOPPED ? "" : "Internet Radio";
    if (!lv_streq(lv_subject_get_string(sb_media_track), track)) {
        lv_subject_copy_string(sb_media_track, track);
    }
    if (!lv_streq(lv_subject_get_string(sb_media_app), app)) {
        lv_subject_copy_string(sb_media_app, app);
    }
    if (lv_subject_get_int(sb_media_state) != state) lv_subject_set_int(sb_media_state, state);
}

static const char *radio_status_text(tab5_radio_status_t status)
{
    switch (status) {
    case TAB5_RADIO_CONNECTING: return "Connecting…";
    case TAB5_RADIO_BUFFERING: return "Buffering…";
    case TAB5_RADIO_PLAYING: return "Playing live";
    case TAB5_RADIO_CONNECTION_FAILED: return "Could not read the stream. Check Wi-Fi and try Play.";
    case TAB5_RADIO_STREAM_ENDED: return "Stream ended. Tap Play to reconnect.";
    case TAB5_RADIO_UNSUPPORTED: return "Use a direct MP3 or AAC stream link.";
    case TAB5_RADIO_AUDIO_FAILED: return "Could not open the speaker.";
    case TAB5_RADIO_NO_MEMORY: return "Not enough memory to play the stream.";
    case TAB5_RADIO_STOPPED: return "Stopped";
    }
    return "";
}

static void update_status(radio_view_t *view)
{
    view->displayed_status = tab5_radio_status();
    lv_label_set_text(view->status, paused ? "Paused" : radio_status_text(view->displayed_status));
}

static void refresh_status(lv_timer_t *timer)
{
    (void)timer;
    tab5_radio_status_t status = tab5_radio_status();
    if (active_view && active_view->displayed_status != status) update_status(active_view);
    publish_media_state(status);
}

static void play_selected(void)
{
    const char *error = NULL;
    if (!lv_subject_get_int(sb_wifi_connected)) {
        error = "Connect to Wi-Fi to play.";
    } else if (!tab5_radio_play(selected.url)) {
        error = "Could not start playback.";
    } else {
        paused = false;
    }
    refresh_status(NULL);
    if (error && active_view) lv_label_set_text(active_view->status, error);
}

static void play_clicked(lv_event_t *event)
{
    (void)event;
    if (!radio_is_active(tab5_radio_status())) play_selected();
}

static void stop_clicked(lv_event_t *event)
{
    (void)event;
    paused = false;
    tab5_radio_stop();
    refresh_status(NULL);
    if (active_view) update_status(active_view);
}

static bool read_station(lv_obj_t *row, radio_station_t *station)
{
    lv_obj_t *title = lv_obj_get_child_by_type(row, 0, &lv_label_class);
    lv_obj_t *detail = lv_obj_get_child_by_type(row, 1, &lv_label_class);
    if (!title || !detail) return false;
    strlcpy(station->name, lv_label_get_text(title), sizeof(station->name));
    strlcpy(station->url, lv_label_get_text(detail), sizeof(station->url));
    return true;
}

static void update_station_title(void)
{
    if (active_view) lv_label_set_text(active_view->title, selected.name);
}

static void station_clicked(lv_event_t *event)
{
    if (!read_station(lv_event_get_current_target_obj(event), &selected)) return;
    update_station_title();
    paused = false;
    tab5_radio_stop();
    play_selected();
}

static void bind_station(lv_obj_t *row)
{
    lv_obj_set_clickable(row, true);
    lv_obj_add_event_cb(row, station_clicked, LV_EVENT_CLICKED, NULL);
}

static void link_station(radio_station_t *station, const char *url)
{
    const char *host = strstr(url, "://") + 3;
    size_t size = LV_MIN(strcspn(host, "/?#"), sizeof(station->name) - 1);
    memcpy(station->name, host, size);
    station->name[size] = '\0';
    strlcpy(station->url, url, sizeof(station->url));
}

static void add_station_row(radio_view_t *view, const char *url)
{
    radio_station_t station;
    link_station(&station, url);
    lv_obj_t *row = app_preview_row_create(view->stations, station.name, station.url);
    if (row) {
        lv_obj_move_to_index(row, lv_obj_get_index(view->add));
        bind_station(row);
    }
}

static const char *station_url(int index)
{
    return index < PRESET_COUNT ? presets[index].url : saved_links[index - PRESET_COUNT];
}

static void step_station(int direction)
{
    const int count = PRESET_COUNT + MAX_SAVED_LINKS;
    int index = direction > 0 ? count - 1 : 0;
    for (int i = 0; i < count; i++) {
        if (lv_streq(station_url(i), selected.url)) {
            index = i;
            break;
        }
    }
    for (int i = 0; i < count; i++) {
        index = (index + direction + count) % count;
        const char *url = station_url(index);
        if (!url[0]) continue;
        if (lv_streq(url, selected.url)) return;
        if (index < PRESET_COUNT) selected = presets[index];
        else link_station(&selected, url);
        update_station_title();
        if (paused) refresh_status(NULL);
        else {
            tab5_radio_stop();
            play_selected();
        }
        return;
    }
}

static void media_button_clicked(lv_event_t *event)
{
    const void *icon = lv_image_get_src(lv_event_get_current_target_obj(event));
    if (icon == icon_music_play && paused) {
        play_selected();
    } else if (icon == icon_music_pause && radio_is_active(tab5_radio_status())) {
        paused = true;
        tab5_radio_stop();
        refresh_status(NULL);
    } else if (icon == icon_music_previous) {
        step_station(-1);
    } else if (icon == icon_music_next) {
        step_station(1);
    }
}

static void bind_media_card(const char *view_name)
{
    lv_obj_t *view = lv_obj_find_by_name(lv_layer_top(), view_name);
    lv_obj_t *card = view ? lv_obj_find_by_name(view, "media_card_0") : NULL;
    if (!card) return;
    for (int i = 0; i < 4; i++) {
        char name[sizeof("image_button_0")];
        lv_snprintf(name, sizeof(name), "image_button_%d", i);
        lv_obj_t *button = lv_obj_find_by_name(card, name);
        if (button) lv_obj_add_event_cb(button, media_button_clicked, LV_EVENT_CLICKED, NULL);
    }
}

static void lockscreen_changed(lv_observer_t *observer, lv_subject_t *subject)
{
    (void)observer;
    if (lv_subject_get_int(subject)) bind_media_card("lockscreen_view_0");
}

static void close_dialog(radio_view_t *view)
{
    lumia_keyboard_close();
    lv_obj_delete(view->overlay);
}

static void cancel_dialog(lv_event_t *event)
{
    close_dialog(lv_event_get_user_data(event));
}

static bool save_links(void)
{
    nvs_handle_t handle;
    if (nvs_open(NVS_NAMESPACE, NVS_READWRITE, &handle) != ESP_OK) return false;
    esp_err_t result = nvs_set_blob(handle, NVS_LINKS_KEY, saved_links, sizeof(saved_links));
    if (result == ESP_OK) result = nvs_commit(handle);
    nvs_close(handle);
    return result == ESP_OK;
}

static void save_link(lv_event_t *event)
{
    radio_view_t *view = lv_event_get_user_data(event);
    lv_obj_t *dialog = lv_obj_get_child(view->overlay, 0);
    lv_obj_t *field = lv_obj_get_child_by_type(dialog, 0, &lv_textarea_class);
    lv_obj_t *help = lv_obj_get_child_by_type(dialog, 1, &lv_label_class);
    const char *url = lv_textarea_get_text(field);
    if (!tab5_radio_valid_url(url)) {
        lv_label_set_text(help, "Enter a direct http:// or https:// stream link.");
        return;
    }

    for (uint32_t i = 1; i < lv_obj_get_child_count(view->stations); i++) {
        lv_obj_t *row = lv_obj_get_child(view->stations, i);
        lv_obj_t *detail = lv_obj_get_child_by_type(row, 1, &lv_label_class);
        if (detail && lv_streq(lv_label_get_text(detail), url)) {
            lv_label_set_text(help, "This station is already saved.");
            return;
        }
    }

    for (size_t i = 0; i < MAX_SAVED_LINKS; i++) {
        if (saved_links[i][0]) continue;
        strlcpy(saved_links[i], url, sizeof(saved_links[i]));
        if (!save_links()) {
            memset(saved_links[i], 0, sizeof(saved_links[i]));
            lv_label_set_text(help, "Could not save the stream link.");
            return;
        }
        add_station_row(view, saved_links[i]);
        close_dialog(view);
        return;
    }
    lv_label_set_text(help, "The saved station list is full.");
}

static void add_clicked(lv_event_t *event)
{
    radio_view_t *view = lv_event_get_user_data(event);
    if (view->overlay) return;
    view->overlay = lv_obj_create(lv_obj_get_screen(view->add));
    if (!view->overlay) return;
    lv_obj_null_on_delete(&view->overlay);
    lv_obj_remove_style_all(view->overlay);
    lv_obj_set_size(view->overlay, lv_pct(100), lv_pct(100));
    lv_obj_center(view->overlay);
    lv_obj_set_style_bg_color(view->overlay, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(view->overlay, LV_OPA_50, 0);
    lv_obj_set_clickable(view->overlay, true);
    lv_obj_set_scrollable(view->overlay, false);

    lv_obj_t *dialog = wp_dialog_text_input_create(view->overlay, "Add stream link",
                                                   "Enter a direct MP3 or AAC stream URL.", false);
    lv_obj_t *field = dialog ? lv_obj_get_child_by_type(dialog, 0, &lv_textarea_class) : NULL;
    lv_obj_t *save = dialog ? lv_obj_find_by_name(dialog, "save_button") : NULL;
    lv_obj_t *cancel = dialog ? lv_obj_find_by_name(dialog, "cancel_button") : NULL;
    if (!field || !save || !cancel) {
        close_dialog(view);
        return;
    }
    lumia_keyboard_align_dialog(dialog);
    lv_textarea_set_one_line(field, true);
    lv_textarea_set_max_length(field, TAB5_RADIO_URL_SIZE - 1);
    lv_textarea_set_placeholder_text(field, "https://");
    lv_obj_add_event_cb(save, save_link, LV_EVENT_CLICKED, view);
    lv_obj_add_event_cb(cancel, cancel_dialog, LV_EVENT_CLICKED, view);
}

static void view_deleted(lv_event_t *event)
{
    radio_view_t *view = lv_event_get_user_data(event);
    if (active_view == view) active_view = NULL;
    if (view->overlay) lv_obj_delete(view->overlay);
    lv_free(view);
}

static void attach_radio(lv_obj_t *screen)
{
    lv_obj_t *page = lv_obj_get_child(screen, 0);
    lv_obj_t *body = page ? app_page_get_body(page) : NULL;
    if (!body) return;
    // screen_radio defines the playback controls followed by the saved stations panel.
    lv_obj_t *controls = lv_obj_get_child(body, 0);
    lv_obj_t *stations = lv_obj_get_child(body, 1);
    if (!controls || !stations) return;
    lv_obj_t *title = lv_obj_get_child_by_type(controls, 0, &lv_label_class);
    lv_obj_t *buttons = lv_obj_get_child(controls, 3);
    lv_obj_t *play = buttons ? lv_obj_get_child(buttons, 0) : NULL;
    lv_obj_t *stop = buttons ? lv_obj_get_child(buttons, 1) : NULL;
    lv_obj_t *add = lv_obj_get_child(stations, -1);
    if (!title || !play || !stop || !add) return;

    radio_view_t *view = lv_malloc(sizeof(*view));
    if (!view) return;
    *view = (radio_view_t){
        .title = title,
        .stations = stations,
        .add = add,
        .status = wp_text_create(controls),
    };
    if (!view->status || !lv_obj_add_event_cb(screen, view_deleted, LV_EVENT_DELETE, view)) {
        if (view->status) lv_obj_delete(view->status);
        lv_free(view);
        return;
    }
    active_view = view;
    lv_obj_set_width(view->status, lv_pct(100));
    lv_obj_move_to_index(view->status, 1);
    lv_obj_t *stop_text = lv_obj_get_child_by_type(stop, 0, &lv_label_class);
    if (stop_text) lv_label_set_text(stop_text, "Stop");
    lv_obj_add_event_cb(play, play_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(stop, stop_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(add, add_clicked, LV_EVENT_CLICKED, view);

    for (int32_t i = 1; i < lv_obj_get_index(add); i++) {
        lv_obj_t *row = lv_obj_get_child(stations, i);
        bind_station(row);
        if (i <= PRESET_COUNT && read_station(row, &presets[i - 1]) && !selected.url[0]) {
            selected = presets[i - 1];
        }
    }
    if (selected.name[0]) update_station_title();
    for (size_t i = 0; i < MAX_SAVED_LINKS; i++) {
        if (saved_links[i][0]) add_station_row(view, saved_links[i]);
    }
    update_status(view);
}

void tab5_radio_ui_init(void)
{
    nvs_handle_t handle;
    if (nvs_open(NVS_NAMESPACE, NVS_READONLY, &handle) == ESP_OK) {
        size_t size = sizeof(saved_links);
        esp_err_t result = nvs_get_blob(handle, NVS_LINKS_KEY, saved_links, &size);
        nvs_close(handle);
        if (result != ESP_OK || size != sizeof(saved_links)) memset(saved_links, 0, sizeof(saved_links));
        for (size_t i = 0; i < MAX_SAVED_LINKS; i++) {
            if (!memchr(saved_links[i], '\0', sizeof(saved_links[i])) ||
                !tab5_radio_valid_url(saved_links[i])) {
                memset(saved_links[i], 0, sizeof(saved_links[i]));
            }
        }
    }
    lumia_app_screens_set_radio(attach_radio);
    lv_subject_copy_string(sb_media_artist, "");
    refresh_status(NULL);
    bind_media_card("status_view_0");
    lv_subject_add_observer(sb_lockscreen_visible, lockscreen_changed, NULL);
    lv_timer_create(refresh_status, 200, NULL);
}
