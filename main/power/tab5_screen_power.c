#include "tab5_screen_power.h"

#include "bsp/esp-bsp.h"
#include "custom/lockscreen/lockscreen.h"
#include "custom/navigation_gesture/navigation_gesture.h"
#include "custom/status_overlay/status_overlay.h"
#include "driver/usb_serial_jtag.h"
#include "esp_log.h"
#include "tab5_battery.h"

enum {
    TIMEOUT_CHECK_MS = 200,
    DOUBLE_TAP_MS = 400,
    TAP_SLOP_PX = 32,
    DOUBLE_TAP_RADIUS_PX = 64,
};

typedef enum {
    SCREEN_ON,
    SCREEN_LOCKING,
    SCREEN_WAITING_FOR_REFRESH,
    SCREEN_OFF,
} screen_state_t;

static const char *TAG = "screen_power";
static const uint32_t timeout_ms[] = { 30000, 60000, 300000, 600000 };
static lv_display_t *display;
static screen_state_t state;
static bool sleeping_on_timeout;
static lv_point_t press_point;
static lv_point_t first_tap_point;
static uint32_t first_tap_tick;
static bool waiting_for_second_tap;

bool tab5_screen_power_is_off(void)
{
    return state == SCREEN_OFF;
}

static bool keep_screen_on(void)
{
    return lumia_subject_get_screen_charger_on() &&
           (usb_serial_jtag_is_connected() || tab5_battery_has_external_power());
}

static bool points_near(lv_point_t first, lv_point_t second, int32_t radius)
{
    return LV_ABS(first.x - second.x) <= radius && LV_ABS(first.y - second.y) <= radius;
}

static void wake_tap(lv_event_t *event)
{
    lv_indev_t *input = lv_event_get_indev(event);
    if (!input || lv_indev_get_type(input) != LV_INDEV_TYPE_POINTER) return;

    lv_point_t point;
    lv_indev_get_point(input, &point);
    if (lv_event_get_code(event) == LV_EVENT_PRESSED) {
        press_point = point;
        return;
    }
    if (!points_near(press_point, point, TAP_SLOP_PX)) {
        waiting_for_second_tap = false;
        return;
    }

    if (lumia_subject_get_wake_double_tap()) {
        bool second_tap = waiting_for_second_tap && lv_tick_elaps(first_tap_tick) <= DOUBLE_TAP_MS &&
                          points_near(first_tap_point, point, DOUBLE_TAP_RADIUS_PX);
        waiting_for_second_tap = !second_tap;
        if (!second_tap) {
            first_tap_point = point;
            first_tap_tick = lv_tick_get();
            return;
        }
    }

    esp_err_t result = bsp_display_brightness_set(lumia_subject_get_system_brightness());
    if (result != ESP_OK) {
        ESP_LOGW(TAG, "Could not wake the backlight (%s)", esp_err_to_name(result));
        return;
    }
    state = SCREEN_ON;
    lv_display_trigger_activity(display);
    lv_obj_delete(lv_event_get_current_target_obj(event));
}

static void screen_refresh_complete(lv_event_t *event)
{
    (void)event;
    if (state != SCREEN_WAITING_FOR_REFRESH) return;
    state = SCREEN_ON;
    lv_display_trigger_activity(display);
    if (sleeping_on_timeout && keep_screen_on()) return;

    // This overlay consumes wake gestures while keeping the BSP's touch input running.
    lv_obj_t *wake_area = lv_obj_create(lv_display_get_layer_top(display));
    if (!wake_area) return;
    lv_obj_remove_style_all(wake_area);
    lv_obj_set_size(wake_area, lv_pct(100), lv_pct(100));
    lv_obj_set_scrollable(wake_area, false);
    lv_obj_set_clickable(wake_area, true);
    lv_obj_add_event_cb(wake_area, wake_tap, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(wake_area, wake_tap, LV_EVENT_SHORT_CLICKED, NULL);

    esp_err_t result = bsp_display_backlight_off();
    if (result != ESP_OK) {
        ESP_LOGW(TAG, "Could not turn off the backlight (%s)", esp_err_to_name(result));
        lv_obj_delete(wake_area);
        return;
    }
    waiting_for_second_tap = false;
    state = SCREEN_OFF;
}

static void lockscreen_ready(void)
{
    state = SCREEN_WAITING_FOR_REFRESH;
    // An already-visible lock screen may have nothing pending to draw.
    const lv_area_t pixel = { 0, 0, 0, 0 };
    lv_obj_invalidate_area(lv_display_get_layer_top(display), &pixel);
}

static void request_sleep(bool automatic)
{
    if (state != SCREEN_ON) return;
    state = SCREEN_LOCKING;
    sleeping_on_timeout = automatic;
    if (!lumia_status_overlay_lock(!automatic, lockscreen_ready)) {
        state = SCREEN_ON;
        lv_display_trigger_activity(display);
    }
}

static void manual_sleep(void)
{
    request_sleep(false);
}

static void check_timeout(lv_timer_t *timer)
{
    (void)timer;
    if (state != SCREEN_ON) return;
    if (keep_screen_on()) {
        lv_display_trigger_activity(display);
        return;
    }
    unsigned choice = lumia_subject_get_screen_timeout();
    if (choice < sizeof(timeout_ms) / sizeof(timeout_ms[0]) &&
        lv_display_get_inactive_time(display) >= timeout_ms[choice]) {
        request_sleep(true);
    }
}

esp_err_t tab5_screen_power_start(void)
{
    display = lv_display_get_default();
    if (!display) return ESP_ERR_INVALID_STATE;

    lv_timer_t *timer = lv_timer_create(check_timeout, TIMEOUT_CHECK_MS, NULL);
    if (!timer) return ESP_ERR_NO_MEM;
    if (!lv_display_add_event_cb(display, screen_refresh_complete, LV_EVENT_REFR_READY, NULL)) {
        lv_timer_delete(timer);
        return ESP_ERR_NO_MEM;
    }
    lumia_navigation_set_sleep_handler(manual_sleep);
    lumia_lockscreen_set_sleep_handler(manual_sleep);
    lv_display_trigger_activity(display);
    return ESP_OK;
}
