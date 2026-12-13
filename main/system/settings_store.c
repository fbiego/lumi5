#include "settings_store.h"

#include <string.h>

#include "custom/app_screens/app_screens.h"
#include "custom/wallpaper/wallpaper.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "nvs.h"
#include "nvs_flash.h"
#include "tab5_clock.h"

enum {
    SETTINGS_VERSION = 8,
    SETTINGS_V1_COUNT = 18,
    SETTINGS_V2_COUNT = 21,
    SETTINGS_V3_COUNT = 23,
    SETTINGS_V4_COUNT = 24,
    SETTINGS_V5_COUNT = 25,
    SETTINGS_V6_COUNT = 26,
    SETTINGS_V7_COUNT = 27,
    SAVE_DELAY_MS = 500,
    SAVE_RETRY_MS = 5000,
};

typedef enum {
    SETTING_INT,
    SETTING_ORIENTATION,
    SETTING_COLOR,
    SETTING_WALLPAPER,
} setting_type_t;

/* Keep the on-flash field order. Restore orientation before wallpapers. */
static const struct {
    lv_subject_t **subject;
    setting_type_t type;
    int32_t min;
    int32_t max;
} settings[] = {
    {&sb_system_theme, SETTING_INT, 0, 1},
    {&sb_system_orientation, SETTING_ORIENTATION, 0, 1},
    {&sb_system_brightness, SETTING_INT, 1, 100},
    {&sb_system_theme_color, SETTING_COLOR, 0, 0xffffff},
    {&sb_home_tile_opa, SETTING_INT, 0, 255},
    {&sb_navbar_opa, SETTING_INT, 20, 255},
    {&sb_navbar_follow_theme, SETTING_INT, 0, 1},
    {&sb_navbar_hideable, SETTING_INT, 0, 1},
    {&sb_homescreen_wallpaper, SETTING_WALLPAPER, 0, INT32_MAX},
    {&sb_lockscreen_wallpaper, SETTING_WALLPAPER, 0, INT32_MAX},
    {&sb_preview_usb_host_power, SETTING_INT, 0, 1},
    {&sb_system_wifi_enabled, SETTING_INT, 0, 1},
    {&sb_preview_external_antenna, SETTING_INT, 0, 1},
    {&sb_preview_show_system_apps, SETTING_INT, 0, 1},
    {&sb_preview_automatic_time, SETTING_INT, 0, 1},
    {&sb_preview_use_24_hour_time, SETTING_INT, 0, 1},
    {&sb_preview_automatic_sync, SETTING_INT, 0, 1},
    {&sb_preview_automatic_update_checks, SETTING_INT, 0, 1},
    {&sb_screen_timeout, SETTING_INT, 0, 3},
    {&sb_wake_double_tap, SETTING_INT, 0, 1},
    {&sb_screen_charger_on, SETTING_INT, 0, 1},
    {&sb_sounds_lock, SETTING_INT, 0, 1},
    {&sb_sounds_keyboard, SETTING_INT, 0, 1},
    {&sb_system_time_offset, SETTING_INT, 0, TAB5_CLOCK_OFFSET_COUNT - 1},
    {&sb_system_auto_rotate, SETTING_INT, 0, 1},
    {&sb_media_volume, SETTING_INT, 0, 100},
    {&sb_system_espnow_enabled, SETTING_INT, 0, 1},
    {&sb_notification_sounds, SETTING_INT, 0, 1},
    {&sb_notification_peek, SETTING_INT, 0, 1},
};

#define SETTINGS_COUNT (sizeof(settings) / sizeof(settings[0]))

typedef struct {
    uint32_t version;
    int32_t values[SETTINGS_COUNT];
} settings_snapshot_t;

typedef struct {
    settings_snapshot_t snapshot;
    bool flush;
} save_request_t;

static const char *TAG = "settings_store";
static const char *SETTINGS_KEY = "prefs";
static const char *LANGUAGE_KEY = "ui_language";
static const char *const language_codes[] = {"en", "de", "pt", "hu", "fr", "es"};
static uint8_t language_index;
static nvs_handle_t nvs;
static QueueHandle_t save_queue;
static SemaphoreHandle_t flush_done;
static esp_err_t flush_result;
static settings_snapshot_t saved;
static bool observing;
static int32_t manual_orientation;

static settings_snapshot_t capture_settings(void)
{
    if (!lumia_subject_get_system_auto_rotate()) {
        manual_orientation = lumia_app_preferred_orientation();
    }
    settings_snapshot_t snapshot = { .version = SETTINGS_VERSION };
    for (size_t i = 0; i < SETTINGS_COUNT; i++) {
        lv_subject_t *subject = *settings[i].subject;
        switch (settings[i].type) {
        case SETTING_INT:
            snapshot.values[i] = lv_subject_get_int(subject);
            break;
        case SETTING_ORIENTATION:
            snapshot.values[i] = manual_orientation;
            break;
        case SETTING_COLOR:
            snapshot.values[i] = lv_color_to_int(lv_subject_get_color(subject)) & 0xffffff;
            break;
        case SETTING_WALLPAPER:
            snapshot.values[i] = lumia_wallpaper_get_id(subject);
            break;
        }
    }
    return snapshot;
}

static void restore_settings(void)
{
    settings_snapshot_t snapshot = {0};
    size_t size = sizeof(snapshot);
    esp_err_t result = nvs_get_blob(nvs, SETTINGS_KEY, &snapshot, &size);
    if (result == ESP_ERR_NVS_NOT_FOUND) return;
    size_t count = 0;
    switch (snapshot.version) {
    case 1: count = SETTINGS_V1_COUNT; break;
    case 2: count = SETTINGS_V2_COUNT; break;
    case 3: count = SETTINGS_V3_COUNT; break;
    case 4: count = SETTINGS_V4_COUNT; break;
    case 5: count = SETTINGS_V5_COUNT; break;
    case 6: count = SETTINGS_V6_COUNT; break;
    case 7: count = SETTINGS_V7_COUNT; break;
    case SETTINGS_VERSION: count = SETTINGS_COUNT; break;
    }
    size_t expected_size = sizeof(snapshot.version) + count * sizeof(snapshot.values[0]);
    if (result != ESP_OK || count == 0 || size != expected_size) {
        ESP_LOGW(TAG, "Could not restore settings (%s)",
                 result == ESP_OK ? "unsupported format" : esp_err_to_name(result));
        return;
    }

    for (size_t i = 0; i < count; i++) {
        int32_t value = snapshot.values[i];
        if (value < settings[i].min || value > settings[i].max) continue;

        lv_subject_t *subject = *settings[i].subject;
        switch (settings[i].type) {
        case SETTING_INT:
        case SETTING_ORIENTATION:
            lv_subject_set_int(subject, value);
            break;
        case SETTING_COLOR:
            lv_subject_set_color(subject, lv_color_hex(value));
            break;
        case SETTING_WALLPAPER:
            lumia_wallpaper_set_id(subject, value);
            break;
        }
    }
    ESP_LOGI(TAG, "Restored settings from NVS");
}

static void settings_changed(lv_observer_t *observer, lv_subject_t *subject)
{
    (void)observer;
    (void)subject;
    if (observing) {
        save_request_t request = { .snapshot = capture_settings() };
        xQueueOverwrite(save_queue, &request);
    }
}

static void save_settings_task(void *arg)
{
    (void)arg;
    save_request_t pending = { .snapshot = saved };
    esp_err_t previous_result = ESP_OK;

    for (;;) {
        TickType_t wait = previous_result == ESP_OK ? portMAX_DELAY : pdMS_TO_TICKS(SAVE_RETRY_MS);
        if (xQueueReceive(save_queue, &pending, wait) == pdTRUE) {
            // Save the final value after a slider, switch, or wallpaper selection settles.
            while (!pending.flush &&
                   xQueueReceive(save_queue, &pending, pdMS_TO_TICKS(SAVE_DELAY_MS)) == pdTRUE) {}
        }
        esp_err_t result = ESP_OK;
        if (previous_result != ESP_OK || memcmp(&pending.snapshot, &saved, sizeof(saved)) != 0) {
            result = nvs_set_blob(nvs, SETTINGS_KEY, &pending.snapshot, sizeof(saved));
            if (result == ESP_OK) result = nvs_commit(nvs);
        }
        if (result == ESP_OK) {
            saved = pending.snapshot;
        } else if (result != previous_result) {
            ESP_LOGW(TAG, "Could not save settings (%s)", esp_err_to_name(result));
        }
        if (pending.flush) {
            flush_result = result;
            pending.flush = false;
            xSemaphoreGive(flush_done);
        }
        previous_result = result;
    }
}

static void language_changed(lv_event_t *event)
{
    lv_obj_t *dropdown = lv_event_get_current_target_obj(event);
    uint32_t selected = lv_dropdown_get_selected(dropdown);
    if (selected >= sizeof(language_codes) / sizeof(language_codes[0]) || selected == language_index) return;

    nvs_handle_t language_storage;
    esp_err_t result = nvs_open("lumia", NVS_READWRITE, &language_storage);
    if (result == ESP_OK) {
        result = nvs_set_u8(language_storage, LANGUAGE_KEY, (uint8_t)selected);
        if (result == ESP_OK) result = nvs_commit(language_storage);
        nvs_close(language_storage);
    }
    if (result != ESP_OK) ESP_LOGW(TAG, "Could not save UI language (%s)", esp_err_to_name(result));

    language_index = (uint8_t)selected;
    lv_translation_set_language(language_codes[language_index]);
}

void settings_store_bind_language(lv_obj_t *dropdown)
{
    if (!dropdown || lv_dropdown_get_option_count(dropdown) != sizeof(language_codes) / sizeof(language_codes[0])) return;
    lv_dropdown_set_selected(dropdown, language_index);
    lv_obj_add_event_cb(dropdown, language_changed, LV_EVENT_VALUE_CHANGED, NULL);
}

esp_err_t settings_store_start(void)
{
    esp_err_t result = nvs_flash_init();
    if (result != ESP_OK) return result;
    result = nvs_open("lumia", NVS_READWRITE, &nvs);
    if (result != ESP_OK) return result;

    restore_settings();
    uint8_t stored_language;
    if (nvs_get_u8(nvs, LANGUAGE_KEY, &stored_language) == ESP_OK &&
        stored_language < sizeof(language_codes) / sizeof(language_codes[0])) {
        language_index = stored_language;
        lv_translation_set_language(language_codes[language_index]);
    }
    manual_orientation = lumia_app_preferred_orientation();
    saved = capture_settings();
    save_queue = xQueueCreate(1, sizeof(save_request_t));
    flush_done = xSemaphoreCreateBinary();
    if (!save_queue || !flush_done ||
        xTaskCreate(save_settings_task, "settings_save", 3072, NULL, 2, NULL) != pdPASS) {
        if (save_queue) vQueueDelete(save_queue);
        if (flush_done) vSemaphoreDelete(flush_done);
        nvs_close(nvs);
        return ESP_ERR_NO_MEM;
    }

    for (size_t i = 0; i < SETTINGS_COUNT; i++) {
        lv_subject_add_observer(*settings[i].subject, settings_changed, NULL);
    }
    observing = true;
    return ESP_OK;
}

esp_err_t settings_store_flush(void)
{
    if (!observing) return ESP_ERR_INVALID_STATE;
    save_request_t request = { .snapshot = capture_settings(), .flush = true };
    xQueueOverwrite(save_queue, &request);
    xSemaphoreTake(flush_done, portMAX_DELAY);
    return flush_result;
}
