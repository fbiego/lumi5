#include "bsp/esp-bsp.h"
#include "camera_preview.h"
#include "esp_err.h"
#include "esp_log.h"
#include "lumia.h"
#include "settings_store.h"
#include "tab5_battery.h"
#include "tab5_charging.h"
#include "tab5_clock.h"
#include "tab5_screen_power.h"
#include "tab5_sounds.h"

static const char *TAG = "lumi5";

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

void lumia_subject_system_orientation_change(int32_t value)
{
    if (value != 0 && value != 1) {
        return;
    }

    const bool landscape = value == 1;
    lv_display_t *display = lv_display_get_default();
    lv_display_rotation_t rotation = landscape ? LV_DISPLAY_ROTATION_90 : LV_DISPLAY_ROTATION_0;

    lumia_set_target(landscape ? LUMIA_TARGET_LANDSCAPE : LUMIA_TARGET_PORTRAIT);
    if (lv_display_get_rotation(display) != rotation) {
        bsp_display_rotate(display, rotation);
    }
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

    if (bsp_display_start() == NULL) {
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
    esp_err_t settings_result = settings_store_start();
    if (settings_result != ESP_OK) {
        ESP_LOGW(TAG, "Could not start settings storage (%s)", esp_err_to_name(settings_result));
    }
    esp_err_t clock_result = tab5_clock_start();
    if (clock_result != ESP_OK) {
        ESP_LOGW(TAG, "Could not restore RTC (%s)", esp_err_to_name(clock_result));
    }
    lv_subject_set_int(&sb_battery_charge_enabled, charge_result == ESP_OK);
    camera_preview_init();
    start_boot_screen();
    bsp_display_unlock();

    esp_err_t battery_result = tab5_battery_start(charge_result == ESP_OK);
    if (battery_result != ESP_OK) {
        ESP_LOGW(TAG, "Could not start battery monitoring (%s)", esp_err_to_name(battery_result));
    }

    ESP_ERROR_CHECK(bsp_display_brightness_set(lumia_subject_get_system_brightness()));
}
