#include "bsp/esp-bsp.h"
#include "apps/tab5_city_clocks.h"
#include "apps/tab5_m5burner.h"
#include "apps/tab5_radio_ui.h"
#include "esp_err.h"
#include "esp_log.h"
#include "lumia.h"
#include "media/camera_preview.h"
#include "media/tab5_sounds.h"
#include "power/tab5_battery.h"
#include "power/tab5_charging.h"
#include "power/tab5_screen_power.h"
#include "system/settings_store.h"
#include "system/tab5_auto_rotate.h"
#include "system/tab5_clock.h"
#include "system/tab5_screen_lock.h"
#include "system/tab5_system_actions.h"
#include "system/tab5_update.h"
#include "wifi/tab5_wifi.h"
#include "wifi/tab5_nearby_chat.h"
#include "wifi/tab5_wifi_ui.h"

static const char *TAG = "lumi5";

static lv_display_t *start_display(void)
{
    bsp_display_cfg_t config = {
        .lvgl_port_cfg = ESP_LVGL_PORT_INIT_CONFIG(),
        .buffer_size = BSP_LCD_H_RES * CONFIG_BSP_LCD_DRAW_BUF_HEIGHT,
#if CONFIG_BSP_LCD_DRAW_BUF_DOUBLE
        .double_buffer = true,
#endif
        .flags = {
            .buff_dma = true,
            .sw_rotate = true,
        },
    };
    // Keep display rendering on CPU 0 and continuous audio playback on CPU 1.
    config.lvgl_port_cfg.task_affinity = 0;
#if LV_USE_LOTTIE
    // With LV_OS_NONE, ThorVG rasterizes on taskLVGL and needs a 16 KiB local render pool.
    config.lvgl_port_cfg.task_stack = 32 * 1024;
#endif
    return bsp_display_start_with_config(&config);
}

void wp_button_events_cb(lv_event_t *event)
{
    const char *action = lv_event_get_user_data(event);
    if (!action) return;
    if (lv_streq(action, "system_restart")) {
        tab5_system_action_request(false);
    } else if (lv_streq(action, "system_shutdown")) {
        tab5_system_action_request(true);
    } else if (lv_streq(action, "system_recovery")) {
        tab5_system_recovery_request();
    } else if (lv_streq(action, "check_system_update")) {
        tab5_update_check();
    } else if (lv_streq(action, "check_c6_online")) {
        tab5_update_check_c6(false);
    } else if (lv_streq(action, "check_c6_card")) {
        tab5_update_check_c6(true);
    } else if (lv_streq(action, "system_run_update")) {
        tab5_update_install();
    } else if (lv_streq(action, "time_sync")) {
        tab5_clock_request_sync();
    } else if (lv_streq(action, "wifi_scan") && !tab5_wifi_scan()) {
        tab5_wifi_ui_status("Wi-Fi is unavailable. Try again.");
    }
}

static void show_home(lv_obj_t *boot)
{
    lv_obj_set_hidden(lv_layer_top(), false);
    lv_obj_t *home = screen_home_create();
    if (!home) {
        ESP_LOGE(TAG, "Could not create the Home screen");
        return;
    }
    lv_screen_load(home);
    if (boot) lv_obj_delete(boot);

    esp_err_t result = tab5_screen_power_start();
    if (result != ESP_OK) {
        ESP_LOGW(TAG, "Could not initialize screen timeout (%s)", esp_err_to_name(result));
    }
    result = tab5_auto_rotate_start();
    if (result != ESP_OK) {
        ESP_LOGW(TAG, "Could not start auto-rotate (%s)", esp_err_to_name(result));
    }
    ESP_LOGI(TAG, "Home screen ready");
}

static void boot_finished(lv_timer_t *timer)
{
    show_home(lv_timer_get_user_data(timer));
}

static void start_boot_screen(void)
{
    lv_obj_t *boot = screen_boot_create();
    lv_timer_t *timer = boot ? lv_timer_create(boot_finished, 1200, boot) : NULL;
    if (timer) {
        lv_timer_set_repeat_count(timer, 1);
        lv_obj_set_hidden(lv_layer_top(), true);
        lv_screen_load(boot);
    } else {
        show_home(boot);
    }
    tab5_sounds_play_boot();
}

void lumia_subject_system_brightness_change(int32_t value)
{
    if (!tab5_screen_power_is_off()) ESP_ERROR_CHECK(bsp_display_brightness_set(value));
}

void app_main(void)
{
    esp_err_t charge_result = tab5_charging_enable();
    if (charge_result == ESP_OK) {
        ESP_LOGI(TAG, "Battery charger enabled in standard mode");
    } else {
        ESP_LOGW(TAG, "Could not enable battery charger (%s)", esp_err_to_name(charge_result));
    }

    if (start_display() == NULL) {
        ESP_LOGE(TAG, "Could not start the display");
        return;
    }

    esp_err_t sound_result = tab5_sounds_start();
    if (sound_result != ESP_OK) {
        ESP_LOGW(TAG, "Could not start the speaker (%s)", esp_err_to_name(sound_result));
    }

    if (!bsp_display_lock(0)) {
        ESP_LOGE(TAG, "Could not lock LVGL");
        return;
    }

    lumia_set_target(LUMIA_TARGET_PORTRAIT);
    lumia_init(NULL);
    lv_subject_set_int(sb_system_time_offset, TAB5_CLOCK_UTC_OFFSET_INDEX);
    esp_err_t settings_result = settings_store_start();
    if (settings_result != ESP_OK) {
        ESP_LOGW(TAG, "Could not start settings storage (%s)", esp_err_to_name(settings_result));
    }
    esp_err_t screen_lock_result = tab5_screen_lock_start();
    if (screen_lock_result != ESP_OK) {
        ESP_LOGW(TAG, "Could not load the screen lock (%s)", esp_err_to_name(screen_lock_result));
    }
    tab5_nearby_chat_init();
    esp_err_t wifi_result = tab5_wifi_start();
    if (wifi_result != ESP_OK) {
        ESP_LOGW(TAG, "Could not initialize Wi-Fi settings (%s)", esp_err_to_name(wifi_result));
    }
    esp_err_t clock_result = tab5_clock_start();
    if (clock_result != ESP_OK) {
        ESP_LOGW(TAG, "Could not restore RTC (%s)", esp_err_to_name(clock_result));
    }
    esp_err_t city_clocks_result = tab5_city_clocks_start();
    if (city_clocks_result != ESP_OK) {
        ESP_LOGW(TAG, "Could not load city clocks (%s)", esp_err_to_name(city_clocks_result));
    }
    lv_subject_set_int(sb_battery_charge_enabled, charge_result == ESP_OK);
    camera_preview_init();
    tab5_radio_ui_init();
    tab5_m5burner_init();
    tab5_update_init();
    start_boot_screen();
    bsp_display_unlock();

    esp_err_t battery_result = tab5_battery_start(charge_result == ESP_OK);
    if (battery_result != ESP_OK) {
        ESP_LOGW(TAG, "Could not start battery monitoring (%s)", esp_err_to_name(battery_result));
    }

    ESP_ERROR_CHECK(bsp_display_brightness_set(lumia_subject_get_system_brightness()));
}
