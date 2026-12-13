#include "tab5_clock.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>

#include "bsp/esp-bsp.h"
#include "cJSON.h"
#include "custom/settings_screen/settings_screen.h"
#include "driver/i2c_master.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "settings_store.h"

enum {
    RTC_ADDRESS = 0x32,
    RTC_SECONDS = 0x10,
    RTC_FLAGS = 0x1d,
    RTC_CONTROL0 = 0x1e,
    RTC_CONTROL1 = 0x1f,
    RTC_FLAG_VLF = 0x02,
    RTC_FLAGS_KEEP_OTHER_EVENTS = 0xbc,
    RTC_STOP = 0x40,
    RTC_BACKUP_SWITCHOVER = 0x10,
    RTC_BACKUP_CHARGE = 0x20,
    RTC_TIMEOUT_MS = 20,
    SYNC_TIMEOUT_MS = 8000,
    SYNC_BODY_CAPACITY = 128,
};

static const char *TAG = "tab5_clock";
static const char *TIME_URL = "http://iot.fbiego.com/api/v1/time";
static const int64_t SYNC_INTERVAL_US = 24 * 60 * 60 * INT64_C(1000000);
static const int64_t SYNC_RETRY_US = 5 * 60 * INT64_C(1000000);
// Minutes east of UTC, in the order of the Time & Language dropdown.
static const int16_t utc_offset_minutes[] = {
    -720, -660, -600, -570, -540, -480, -420, -360, -300, -240,
    -210, -180, -120, -60, 0, 60, 120, 180, 210, 240,
    270, 300, 330, 345, 360, 390, 420, 480, 525, 540,
    570, 600, 630, 660, 720, 765, 780, 840,
};
_Static_assert(sizeof(utc_offset_minutes) / sizeof(utc_offset_minutes[0]) == TAB5_CLOCK_OFFSET_COUNT,
               "The offset table must match the settings dropdown");
static i2c_master_dev_handle_t rtc;
static bool clock_valid;
static lv_obj_t *time_overlay;
static lv_obj_t *sync_status_label;
static const char *sync_status = "not_synced";
static int64_t next_auto_sync;
static bool sync_pending;
static bool sync_requested;
static bool sync_discard;

static void request_sync(bool manual);

static uint32_t offset_index(void)
{
    int32_t index = lv_subject_get_int(sb_system_time_offset);
    return index >= 0 && index < TAB5_CLOCK_OFFSET_COUNT ? index : TAB5_CLOCK_UTC_OFFSET_INDEX;
}

static int32_t offset_seconds(void)
{
    return utc_offset_minutes[offset_index()] * 60;
}

static struct tm *time_at_offset(time_t utc, unsigned offset, struct tm *date)
{
    time_t local = utc + utc_offset_minutes[offset] * 60;
    return gmtime_r(&local, date);
}

static struct tm *local_clock(time_t utc, struct tm *date)
{
    return time_at_offset(utc, offset_index(), date);
}

static void format_clock_time(const struct tm *date, char *text, size_t size)
{
    const char *format = lv_subject_get_int(sb_preview_use_24_hour_time) ? "%H:%M" : "%I:%M %p";
    strftime(text, size, format, date);
}

void tab5_clock_format_offset(unsigned offset, char *text, size_t size)
{
    struct tm date;
    if (clock_valid && offset < TAB5_CLOCK_OFFSET_COUNT && time_at_offset(time(NULL), offset, &date)) {
        format_clock_time(&date, text, size);
    } else {
        snprintf(text, size, "--:--");
    }
}

static esp_err_t rtc_read(uint8_t reg, uint8_t *data, size_t size)
{
    return i2c_master_transmit_receive(rtc, &reg, 1, data, size, RTC_TIMEOUT_MS);
}

static esp_err_t rtc_write_reg(uint8_t reg, uint8_t value)
{
    const uint8_t data[] = { reg, value };
    return i2c_master_transmit(rtc, data, sizeof(data), RTC_TIMEOUT_MS);
}

static int from_bcd(uint8_t value)
{
    int tens = value >> 4;
    int units = value & 0x0f;
    return tens <= 9 && units <= 9 ? tens * 10 + units : -1;
}

static uint8_t to_bcd(int value)
{
    return (value / 10 << 4) | (value % 10);
}

static struct tm default_time(void)
{
    static const char *months[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec",
    };
    struct tm date = { .tm_year = 126, .tm_mday = 1, .tm_hour = 12, .tm_isdst = -1 };
    char month[4];
    int day;
    int year;
    if (sscanf(__DATE__, "%3s %d %d", month, &day, &year) == 3 && year >= 2000 && year <= 2099) {
        for (int i = 0; i < 12; i++) {
            if (strcmp(month, months[i]) == 0) {
                date.tm_year = year - 1900;
                date.tm_mon = i;
                date.tm_mday = day;
                break;
            }
        }
    }
    return date;
}

static esp_err_t rtc_open(void)
{
    if (!rtc) {
        i2c_master_bus_handle_t bus = bsp_i2c_get_handle();
        if (!bus) return ESP_ERR_INVALID_STATE;
        const i2c_device_config_t config = { .device_address = RTC_ADDRESS, .scl_speed_hz = 400000 };
        esp_err_t result = i2c_master_bus_add_device(bus, &config, &rtc);
        if (result != ESP_OK) return result;
    }

    uint8_t control;
    esp_err_t result = rtc_read(RTC_CONTROL1, &control, 1);
    if (result != ESP_OK) return result;
    // The Tab5 uses a rechargeable supercapacitor on the RTC backup supply.
    uint8_t backup = control | RTC_BACKUP_SWITCHOVER | RTC_BACKUP_CHARGE;
    return backup == control ? ESP_OK : rtc_write_reg(RTC_CONTROL1, backup);
}

static esp_err_t rtc_load(time_t *epoch)
{
    uint8_t status[2];
    esp_err_t result = rtc_read(RTC_FLAGS, status, sizeof(status));
    if (result != ESP_OK) return result;
    if (status[0] & RTC_FLAG_VLF) return ESP_ERR_INVALID_STATE;

    uint8_t data[7];
    result = rtc_read(RTC_SECONDS, data, sizeof(data));
    if (result != ESP_OK) return result;
    struct tm date = {
        .tm_sec = from_bcd(data[0] & 0x7f),
        .tm_min = from_bcd(data[1] & 0x7f),
        .tm_hour = from_bcd(data[2] & 0x3f),
        .tm_mday = from_bcd(data[4] & 0x3f),
        .tm_mon = from_bcd(data[5] & 0x1f) - 1,
        .tm_year = from_bcd(data[6]) + 100,
        .tm_isdst = -1,
    };
    if (date.tm_sec < 0 || date.tm_sec > 59 || date.tm_min < 0 || date.tm_min > 59 ||
        date.tm_hour < 0 || date.tm_hour > 23 || date.tm_mday < 1 || date.tm_mday > 31 ||
        date.tm_mon < 0 || date.tm_mon > 11 || date.tm_year < 100) return ESP_ERR_INVALID_STATE;

    int day = date.tm_mday;
    time_t seconds = mktime(&date);
    if (seconds == (time_t)-1 || date.tm_mday != day) return ESP_ERR_INVALID_STATE;
    if (status[1] & RTC_STOP) {
        result = rtc_write_reg(RTC_CONTROL0, status[1] & ~RTC_STOP);
        if (result != ESP_OK) return result;
    }
    *epoch = seconds;
    return ESP_OK;
}

static esp_err_t rtc_save(const struct tm *date)
{
    if (date->tm_year < 100 || date->tm_year > 199) return ESP_ERR_INVALID_ARG;

    const uint8_t data[] = {
        RTC_SECONDS, to_bcd(date->tm_sec), to_bcd(date->tm_min), to_bcd(date->tm_hour),
        1u << date->tm_wday, to_bcd(date->tm_mday), to_bcd(date->tm_mon + 1),
        to_bcd(date->tm_year - 100),
    };
    uint8_t control;
    esp_err_t result = rtc_read(RTC_CONTROL0, &control, 1);
    if (result != ESP_OK) return result;
    result = rtc_write_reg(RTC_CONTROL0, control | RTC_STOP);
    if (result == ESP_OK) result = i2c_master_transmit(rtc, data, sizeof(data), RTC_TIMEOUT_MS);
    esp_err_t resume = rtc_write_reg(RTC_CONTROL0, control & ~RTC_STOP);
    if (result != ESP_OK) return result;
    if (resume != ESP_OK) return resume;
    return rtc_write_reg(RTC_FLAGS, RTC_FLAGS_KEEP_OTHER_EVENTS);
}

static void clock_refresh(lv_timer_t *timer)
{
    char clock_text[16] = "--:--";
    char date_text[32] = "Clock unavailable";
    time_t now = time(NULL);
    struct tm date;
    if (clock_valid && local_clock(now, &date)) {
        format_clock_time(&date, clock_text, sizeof(clock_text));
        size_t used = strftime(date_text, sizeof(date_text), "%A, %B", &date);
        snprintf(date_text + used, sizeof(date_text) - used, " %d", date.tm_mday);
    }
    if (strcmp(clock_text, lv_subject_get_string(sb_system_time)) != 0) {
        lv_subject_copy_string(sb_system_time, clock_text);
    }
    if (strcmp(date_text, lv_subject_get_string(sb_system_date)) != 0) {
        lv_subject_copy_string(sb_system_date, date_text);
    }

    if (timer && lv_subject_get_int(sb_preview_automatic_time) &&
        lv_subject_get_int(sb_wifi_connected) && esp_timer_get_time() >= next_auto_sync) {
        request_sync(false);
    }
}

static esp_err_t apply_time(time_t epoch)
{
    const struct timeval value = { .tv_sec = epoch };
    if (settimeofday(&value, NULL) != 0) return ESP_FAIL;
    clock_valid = true;
    clock_refresh(NULL);
    return ESP_OK;
}

static esp_err_t save_utc_time(time_t epoch)
{
    struct tm date;
    if (!gmtime_r(&epoch, &date)) return ESP_ERR_INVALID_ARG;
    esp_err_t result = rtc_open();
    if (result == ESP_OK) result = rtc_save(&date);
    return result == ESP_OK ? apply_time(epoch) : result;
}

static void set_sync_status(const char *status)
{
    sync_status = status;
    if (sync_status_label) lv_label_set_translation_tag(sync_status_label, status);
}

static esp_err_t read_network_time(time_t *epoch)
{
    const esp_http_client_config_t config = {
        .url = TIME_URL,
        .timeout_ms = SYNC_TIMEOUT_MS,
        .disable_auto_redirect = true,
    };
    esp_http_client_handle_t client = esp_http_client_init(&config);
    if (!client) return ESP_ERR_NO_MEM;

    esp_err_t result = esp_http_client_set_header(client, "Cache-Control", "no-cache");
    if (result == ESP_OK) result = esp_http_client_open(client, 0);
    char body[SYNC_BODY_CAPACITY];
    int bytes = 0;
    if (result == ESP_OK) {
        int64_t length = esp_http_client_fetch_headers(client);
        if (length < 0 || esp_http_client_get_status_code(client) != 200) {
            result = ESP_FAIL;
        } else if (length >= SYNC_BODY_CAPACITY) {
            result = ESP_ERR_INVALID_SIZE;
        } else {
            bytes = esp_http_client_read_response(client, body, sizeof(body));
            if (bytes <= 0 || bytes == SYNC_BODY_CAPACITY || (length > 0 && bytes != length) ||
                !esp_http_client_is_complete_data_received(client) || memchr(body, '\0', bytes)) {
                result = ESP_ERR_INVALID_RESPONSE;
            }
        }
    }
    esp_http_client_cleanup(client);
    if (result != ESP_OK) return result;

    body[bytes] = '\0';
    cJSON *json = cJSON_ParseWithLengthOpts(body, bytes + 1, NULL, true);
    const cJSON *timestamp = cJSON_IsObject(json) ? cJSON_GetObjectItemCaseSensitive(json, "timestamp") : NULL;
    // The RTC supports 2000–2099. Check the range before converting to an integer.
    if (cJSON_IsNumber(timestamp) && timestamp->valuedouble >= 946684800.0 &&
        timestamp->valuedouble < 4102444800.0 &&
        timestamp->valuedouble == (time_t)timestamp->valuedouble) {
        *epoch = (time_t)timestamp->valuedouble;
    } else {
        result = ESP_ERR_INVALID_RESPONSE;
    }
    cJSON_Delete(json);
    return result;
}

static void sync_clock_task(void *arg)
{
    (void)arg;
    time_t epoch;
    esp_err_t result = read_network_time(&epoch);
    if (bsp_display_lock(0)) {
        sync_pending = false;
        if (!sync_discard && (sync_requested || lv_subject_get_int(sb_preview_automatic_time))) {
            bool fetched = result == ESP_OK;
            if (fetched) result = save_utc_time(epoch);
            if (result == ESP_OK) {
                next_auto_sync = esp_timer_get_time() + SYNC_INTERVAL_US;
                set_sync_status("time_synced");
            } else {
                next_auto_sync = esp_timer_get_time() + SYNC_RETRY_US;
                set_sync_status(fetched ? "time_save_failed"
                                        : "time_sync_failed");
                ESP_LOGW(TAG, "Time sync failed (%s)", esp_err_to_name(result));
            }
        } else if (!sync_discard) {
            set_sync_status("time_sync_off");
        }
        bsp_display_unlock();
    }
    vTaskDelete(NULL);
}

static void request_sync(bool manual)
{
    if (sync_pending) {
        if (manual) {
            sync_requested = true;
            sync_discard = false;
            set_sync_status("time_syncing");
        }
        return;
    }
    if (!lv_subject_get_int(sb_wifi_connected)) {
        if (manual) set_sync_status("time_sync_wifi");
        return;
    }

    sync_pending = true;
    sync_requested = manual;
    sync_discard = false;
    next_auto_sync = esp_timer_get_time() + SYNC_RETRY_US;
    set_sync_status("time_syncing");
    if (xTaskCreate(sync_clock_task, "clock_sync", 8192, NULL, 3, NULL) != pdPASS) {
        sync_pending = false;
        set_sync_status("time_sync_start_failed");
    }
}

void tab5_clock_request_sync(void)
{
    request_sync(true);
}

static struct tm current_time(void)
{
    time_t now = time(NULL);
    struct tm date;
    if (clock_valid && local_clock(now, &date)) return date;
    date = default_time();
    now = mktime(&date);
    if (now != (time_t)-1) local_clock(now, &date);
    return date;
}

static void save_manual_time(lv_event_t *event)
{
    lv_obj_t *dialog = lv_event_get_user_data(event);
    struct tm date = current_time();
    date.tm_hour = lv_roller_get_selected(lv_obj_find_by_name(dialog, "hour_roller"));
    date.tm_min = lv_roller_get_selected(lv_obj_find_by_name(dialog, "minute_roller"));
    date.tm_sec = 0;

    // Interpret the selected local date and time with the chosen fixed offset.
    time_t local = mktime(&date);
    esp_err_t result = local == (time_t)-1 ? ESP_ERR_INVALID_ARG
                                          : save_utc_time(local - offset_seconds());
    if (result == ESP_OK) {
        sync_discard = true;
        next_auto_sync = esp_timer_get_time() + SYNC_INTERVAL_US;
        set_sync_status("time_set_manually");
        lv_obj_delete(time_overlay);
        return;
    }

    ESP_LOGW(TAG, "Could not set the RTC (%s)", esp_err_to_name(result));
    lv_obj_t * description = lv_obj_get_child_by_type(dialog, 1, &lv_label_class);
    if (description) lv_label_set_text(description, "time_save_failed");
}

static void cancel_manual_time(lv_event_t *event)
{
    (void)event;
    lv_obj_delete(time_overlay);
}

static void open_manual_time(lv_event_t *event)
{
    if (time_overlay) return;
    lv_obj_t *button = lv_event_get_current_target_obj(event);
    time_overlay = lv_obj_create(lv_obj_get_screen(button));
    if (!time_overlay) return;

    lv_obj_null_on_delete(&time_overlay);
    lv_obj_remove_style_all(time_overlay);
    lv_obj_set_size(time_overlay, lv_pct(100), lv_pct(100));
    lv_obj_center(time_overlay);
    lv_obj_set_style_bg_color(time_overlay, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(time_overlay, LV_OPA_50, 0);
    lv_obj_set_clickable(time_overlay, true);
    lv_obj_set_scrollable(time_overlay, false);

    lv_obj_t *dialog = wp_dialog_hhmm_create(time_overlay, "Set time", "Choose the hour and minute.");
    lv_obj_t *hour = dialog ? lv_obj_find_by_name(dialog, "hour_roller") : NULL;
    lv_obj_t *minute = dialog ? lv_obj_find_by_name(dialog, "minute_roller") : NULL;
    lv_obj_t *save = dialog ? lv_obj_find_by_name(dialog, "save_button") : NULL;
    lv_obj_t *cancel = dialog ? lv_obj_find_by_name(dialog, "cancel_button") : NULL;
    if (!hour || !minute || !save || !cancel) {
        lv_obj_delete(time_overlay);
        return;
    }

    struct tm date = current_time();
    lv_roller_set_selected(hour, date.tm_hour, LV_ANIM_OFF);
    lv_roller_set_selected(minute, date.tm_min, LV_ANIM_OFF);
    lv_obj_add_event_cb(save, save_manual_time, LV_EVENT_CLICKED, dialog);
    lv_obj_add_event_cb(cancel, cancel_manual_time, LV_EVENT_CLICKED, NULL);
}

static void attach_time_view(lv_obj_t *content)
{
    lv_obj_t *offset = lv_obj_get_child_by_type(content, 0, &lv_dropdown_class);
    if (offset && lv_dropdown_get_option_count(offset) == TAB5_CLOCK_OFFSET_COUNT) {
        // The UI export sets the options after binding, which resets the selection.
        lv_dropdown_set_selected(offset, offset_index());
    }

    lv_obj_t *language = lv_obj_get_child_by_name(content, "ui_language");
    if (!language) language = lv_obj_get_child_by_type(content, 1, &lv_dropdown_class);
    settings_store_bind_language(language);

    lv_obj_t *button = lv_obj_find_by_name(content, "set_time_manual");
    if (!button) return;
    lv_obj_add_event_cb(button, open_manual_time, LV_EVENT_CLICKED, NULL);

    lv_obj_t *label = lv_obj_get_child_by_name(content, "time_sync_status");
    if (!label) {
        lv_obj_t *row = lv_obj_get_parent(button);
        label = lv_obj_get_child(content, lv_obj_get_index(row) + 1);
    }
    if (label && lv_obj_check_type(label, &lv_label_class)) {
        sync_status_label = label;
        lv_obj_null_on_delete(&sync_status_label);
        lv_obj_set_width(label, lv_pct(100));
        lv_label_set_translation_tag(label, sync_status);
    }
}

static void automatic_time_changed(lv_observer_t *observer, lv_subject_t *subject)
{
    (void)observer;
    if (lv_subject_get_int(subject)) next_auto_sync = 0;
}

static void time_offset_changed(lv_observer_t *observer, lv_subject_t *subject)
{
    (void)observer;
    (void)subject;
    clock_refresh(NULL);
}

esp_err_t tab5_clock_start(void)
{
    // Newlib's mktime uses TZ. Treat calendar fields as UTC for RTC conversions.
    if (setenv("TZ", "UTC0", 1) != 0) return ESP_ERR_NO_MEM;
    tzset();

    lumia_settings_set_time_view_handler(attach_time_view);
    lv_timer_t *timer = lv_timer_create(clock_refresh, 1000, NULL);
    if (!timer) return ESP_ERR_NO_MEM;
    lv_subject_add_observer(sb_preview_automatic_time, automatic_time_changed, NULL);
    lv_subject_add_observer(sb_system_time_offset, time_offset_changed, NULL);

    esp_err_t result = rtc_open();
    if (result != ESP_OK) return result;
    time_t epoch;
    result = rtc_load(&epoch);
    if (result == ESP_ERR_INVALID_STATE) {
        struct tm date = default_time();
        epoch = mktime(&date);
        result = epoch == (time_t)-1 ? ESP_ERR_INVALID_ARG : rtc_save(&date);
        if (result == ESP_OK) ESP_LOGI(TAG, "Initialized RTC to noon on the firmware build date");
    }
    return result == ESP_OK ? apply_time(epoch) : result;
}
