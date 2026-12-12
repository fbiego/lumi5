
/**
 * @file subjects.c
 * generated from globals.xml. DO NOT EDIT MANUALLY.
 */

/*********************
 *      INCLUDES
 *********************/
                 
#include "subjects.h"
#include "../../lumia.h" 

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void color_subject_observer_cb(lv_observer_t * observer, lv_subject_t * subject);
static void int_subject_observer_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *  INIT 
 **********************/

void lumia_subjects_init(void)
{

    /* Attach observers for change notifications */
    lv_subject_add_observer(sb_system_theme, int_subject_observer_cb, (void *)lumia_subject_system_theme_change);
    lv_subject_add_observer(sb_system_orientation, int_subject_observer_cb, (void *)lumia_subject_system_orientation_change);
    lv_subject_add_observer(sb_system_auto_rotate, int_subject_observer_cb, (void *)lumia_subject_system_auto_rotate_change);
    lv_subject_add_observer(sb_system_brightness, int_subject_observer_cb, (void *)lumia_subject_system_brightness_change);
    lv_subject_add_observer(sb_system_theme_color, color_subject_observer_cb, (void *)lumia_subject_system_theme_color_change);
    lv_subject_add_observer(sb_home_tile_opa, int_subject_observer_cb, (void *)lumia_subject_home_tile_opa_change);
    lv_subject_add_observer(sb_home_tile_expand, int_subject_observer_cb, (void *)lumia_subject_home_tile_expand_change);
    lv_subject_add_observer(sb_system_pad_right, int_subject_observer_cb, (void *)lumia_subject_system_pad_right_change);
    lv_subject_add_observer(sb_system_pad_bottom, int_subject_observer_cb, (void *)lumia_subject_system_pad_bottom_change);
    lv_subject_add_observer(sb_navbar_opa, int_subject_observer_cb, (void *)lumia_subject_navbar_opa_change);
    lv_subject_add_observer(sb_navbar_theme_color, color_subject_observer_cb, (void *)lumia_subject_navbar_theme_color_change);
    lv_subject_add_observer(sb_navbar_follow_theme, int_subject_observer_cb, (void *)lumia_subject_navbar_follow_theme_change);
    lv_subject_add_observer(sb_navbar_visible, int_subject_observer_cb, (void *)lumia_subject_navbar_visible_change);
    lv_subject_add_observer(sb_navbar_hideable, int_subject_observer_cb, (void *)lumia_subject_navbar_hideable_change);
    lv_subject_add_observer(sb_status_view_visible, int_subject_observer_cb, (void *)lumia_subject_status_view_visible_change);
    lv_subject_add_observer(sb_lockscreen_visible, int_subject_observer_cb, (void *)lumia_subject_lockscreen_visible_change);
    lv_subject_add_observer(sb_battery_percent, int_subject_observer_cb, (void *)lumia_subject_battery_percent_change);
    lv_subject_add_observer(sb_battery_voltage_mv, int_subject_observer_cb, (void *)lumia_subject_battery_voltage_mv_change);
    lv_subject_add_observer(sb_battery_current_ma, int_subject_observer_cb, (void *)lumia_subject_battery_current_ma_change);
    lv_subject_add_observer(sb_battery_power_mw, int_subject_observer_cb, (void *)lumia_subject_battery_power_mw_change);
    lv_subject_add_observer(sb_battery_charge_state, int_subject_observer_cb, (void *)lumia_subject_battery_charge_state_change);
    lv_subject_add_observer(sb_battery_presence, int_subject_observer_cb, (void *)lumia_subject_battery_presence_change);
    lv_subject_add_observer(sb_battery_charge_enabled, int_subject_observer_cb, (void *)lumia_subject_battery_charge_enabled_change);
    lv_subject_add_observer(sb_screen_lock, int_subject_observer_cb, (void *)lumia_subject_screen_lock_change);
    lv_subject_add_observer(sb_system_wifi_enabled, int_subject_observer_cb, (void *)lumia_subject_system_wifi_enabled_change);
    lv_subject_add_observer(sb_system_espnow_enabled, int_subject_observer_cb, (void *)lumia_subject_system_espnow_enabled_change);
    lv_subject_add_observer(sb_sounds_lock, int_subject_observer_cb, (void *)lumia_subject_sounds_lock_change);
    lv_subject_add_observer(sb_sounds_keyboard, int_subject_observer_cb, (void *)lumia_subject_sounds_keyboard_change);
    lv_subject_add_observer(sb_wake_double_tap, int_subject_observer_cb, (void *)lumia_subject_wake_double_tap_change);
    lv_subject_add_observer(sb_screen_timeout, int_subject_observer_cb, (void *)lumia_subject_screen_timeout_change);
    lv_subject_add_observer(sb_screen_charger_on, int_subject_observer_cb, (void *)lumia_subject_screen_charger_on_change);
    lv_subject_add_observer(sb_system_volume, int_subject_observer_cb, (void *)lumia_subject_system_volume_change);
    lv_subject_add_observer(sb_system_time_offset, int_subject_observer_cb, (void *)lumia_subject_system_time_offset_change);
    lv_subject_add_observer(sb_system_airplane, int_subject_observer_cb, (void *)lumia_subject_system_airplane_change);
    lv_subject_add_observer(sb_system_bluetooth, int_subject_observer_cb, (void *)lumia_subject_system_bluetooth_change);
    lv_subject_add_observer(sb_media_volume, int_subject_observer_cb, (void *)lumia_subject_media_volume_change);
    lv_subject_add_observer(sb_media_state, int_subject_observer_cb, (void *)lumia_subject_media_state_change);
    lv_subject_add_observer(sb_notification_count, int_subject_observer_cb, (void *)lumia_subject_notification_count_change);
    lv_subject_add_observer(sb_notification_sounds, int_subject_observer_cb, (void *)lumia_subject_notification_sounds_change);
    lv_subject_add_observer(sb_notification_peek, int_subject_observer_cb, (void *)lumia_subject_notification_peek_change);

}

/**********************
 * SET FUNCTIONS
 **********************/

void lumia_subject_set_system_theme(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_system_theme, value);
    lv_unlock();
}

void lumia_subject_set_system_orientation(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_system_orientation, value);
    lv_unlock();
}

void lumia_subject_set_system_auto_rotate(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_system_auto_rotate, value);
    lv_unlock();
}

void lumia_subject_set_system_brightness(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_system_brightness, value);
    lv_unlock();
}

void lumia_subject_set_system_time(const char * value)
{
    lv_lock();
    lv_subject_copy_string(sb_system_time, value);
    lv_unlock();
}

void lumia_subject_set_system_date(const char * value)
{
    lv_lock();
    lv_subject_copy_string(sb_system_date, value);
    lv_unlock();
}

void lumia_subject_set_system_theme_color(lv_color_t value)
{
    lv_lock();
    lv_subject_set_color(sb_system_theme_color, value);
    lv_unlock();
}

void lumia_subject_set_home_tile_opa(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_home_tile_opa, value);
    lv_unlock();
}

void lumia_subject_set_home_tile_expand(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_home_tile_expand, value);
    lv_unlock();
}

void lumia_subject_set_system_pad_right(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_system_pad_right, value);
    lv_unlock();
}

void lumia_subject_set_system_pad_bottom(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_system_pad_bottom, value);
    lv_unlock();
}

void lumia_subject_set_navbar_opa(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_navbar_opa, value);
    lv_unlock();
}

void lumia_subject_set_navbar_theme_color(lv_color_t value)
{
    lv_lock();
    lv_subject_set_color(sb_navbar_theme_color, value);
    lv_unlock();
}

void lumia_subject_set_navbar_follow_theme(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_navbar_follow_theme, value);
    lv_unlock();
}

void lumia_subject_set_navbar_visible(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_navbar_visible, value);
    lv_unlock();
}

void lumia_subject_set_navbar_hideable(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_navbar_hideable, value);
    lv_unlock();
}

void lumia_subject_set_status_view_visible(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_status_view_visible, value);
    lv_unlock();
}

void lumia_subject_set_lockscreen_visible(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_lockscreen_visible, value);
    lv_unlock();
}

void lumia_subject_set_homescreen_wallpaper(void * value)
{
    lv_lock();
    lv_subject_set_pointer(sb_homescreen_wallpaper, value);
    lv_unlock();
}

void lumia_subject_set_lockscreen_wallpaper(void * value)
{
    lv_lock();
    lv_subject_set_pointer(sb_lockscreen_wallpaper, value);
    lv_unlock();
}

void lumia_subject_set_battery_percent(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_battery_percent, value);
    lv_unlock();
}

void lumia_subject_set_battery_voltage_mv(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_battery_voltage_mv, value);
    lv_unlock();
}

void lumia_subject_set_battery_current_ma(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_battery_current_ma, value);
    lv_unlock();
}

void lumia_subject_set_battery_power_mw(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_battery_power_mw, value);
    lv_unlock();
}

void lumia_subject_set_battery_charge_state(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_battery_charge_state, value);
    lv_unlock();
}

void lumia_subject_set_battery_presence(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_battery_presence, value);
    lv_unlock();
}

void lumia_subject_set_battery_charge_enabled(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_battery_charge_enabled, value);
    lv_unlock();
}

void lumia_subject_set_screen_lock(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_screen_lock, value);
    lv_unlock();
}

void lumia_subject_set_system_wifi_enabled(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_system_wifi_enabled, value);
    lv_unlock();
}

void lumia_subject_set_system_espnow_enabled(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_system_espnow_enabled, value);
    lv_unlock();
}

void lumia_subject_set_wifi_connected(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_wifi_connected, value);
    lv_unlock();
}

void lumia_subject_set_wifi_connected_name(const char * value)
{
    lv_lock();
    lv_subject_copy_string(sb_wifi_connected_name, value);
    lv_unlock();
}

void lumia_subject_set_sounds_lock(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_sounds_lock, value);
    lv_unlock();
}

void lumia_subject_set_sounds_keyboard(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_sounds_keyboard, value);
    lv_unlock();
}

void lumia_subject_set_wake_double_tap(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_wake_double_tap, value);
    lv_unlock();
}

void lumia_subject_set_screen_timeout(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_screen_timeout, value);
    lv_unlock();
}

void lumia_subject_set_screen_charger_on(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_screen_charger_on, value);
    lv_unlock();
}

void lumia_subject_set_system_volume(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_system_volume, value);
    lv_unlock();
}

void lumia_subject_set_system_time_offset(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_system_time_offset, value);
    lv_unlock();
}

void lumia_subject_set_system_airplane(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_system_airplane, value);
    lv_unlock();
}

void lumia_subject_set_system_bluetooth(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_system_bluetooth, value);
    lv_unlock();
}

void lumia_subject_set_media_volume(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_media_volume, value);
    lv_unlock();
}

void lumia_subject_set_media_artist(const char * value)
{
    lv_lock();
    lv_subject_copy_string(sb_media_artist, value);
    lv_unlock();
}

void lumia_subject_set_media_track(const char * value)
{
    lv_lock();
    lv_subject_copy_string(sb_media_track, value);
    lv_unlock();
}

void lumia_subject_set_media_app(const char * value)
{
    lv_lock();
    lv_subject_copy_string(sb_media_app, value);
    lv_unlock();
}

void lumia_subject_set_media_state(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_media_state, value);
    lv_unlock();
}

void lumia_subject_set_notification_count(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_notification_count, value);
    lv_unlock();
}

void lumia_subject_set_notification_sounds(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_notification_sounds, value);
    lv_unlock();
}

void lumia_subject_set_notification_peek(int32_t value)
{
    lv_lock();
    lv_subject_set_int(sb_notification_peek, value);
    lv_unlock();
}

/**********************
 * GET FUNCTIONS
 **********************/

int32_t lumia_subject_get_system_theme(void)
{
    return lv_subject_get_int(sb_system_theme);
}

int32_t lumia_subject_get_system_orientation(void)
{
    return lv_subject_get_int(sb_system_orientation);
}

int32_t lumia_subject_get_system_auto_rotate(void)
{
    return lv_subject_get_int(sb_system_auto_rotate);
}

int32_t lumia_subject_get_system_brightness(void)
{
    return lv_subject_get_int(sb_system_brightness);
}

lv_color_t lumia_subject_get_system_theme_color(void)
{
    return lv_subject_get_color(sb_system_theme_color);
}

int32_t lumia_subject_get_home_tile_opa(void)
{
    return lv_subject_get_int(sb_home_tile_opa);
}

int32_t lumia_subject_get_home_tile_expand(void)
{
    return lv_subject_get_int(sb_home_tile_expand);
}

int32_t lumia_subject_get_system_pad_right(void)
{
    return lv_subject_get_int(sb_system_pad_right);
}

int32_t lumia_subject_get_system_pad_bottom(void)
{
    return lv_subject_get_int(sb_system_pad_bottom);
}

int32_t lumia_subject_get_navbar_opa(void)
{
    return lv_subject_get_int(sb_navbar_opa);
}

lv_color_t lumia_subject_get_navbar_theme_color(void)
{
    return lv_subject_get_color(sb_navbar_theme_color);
}

int32_t lumia_subject_get_navbar_follow_theme(void)
{
    return lv_subject_get_int(sb_navbar_follow_theme);
}

int32_t lumia_subject_get_navbar_visible(void)
{
    return lv_subject_get_int(sb_navbar_visible);
}

int32_t lumia_subject_get_navbar_hideable(void)
{
    return lv_subject_get_int(sb_navbar_hideable);
}

int32_t lumia_subject_get_status_view_visible(void)
{
    return lv_subject_get_int(sb_status_view_visible);
}

int32_t lumia_subject_get_lockscreen_visible(void)
{
    return lv_subject_get_int(sb_lockscreen_visible);
}

int32_t lumia_subject_get_battery_percent(void)
{
    return lv_subject_get_int(sb_battery_percent);
}

int32_t lumia_subject_get_battery_voltage_mv(void)
{
    return lv_subject_get_int(sb_battery_voltage_mv);
}

int32_t lumia_subject_get_battery_current_ma(void)
{
    return lv_subject_get_int(sb_battery_current_ma);
}

int32_t lumia_subject_get_battery_power_mw(void)
{
    return lv_subject_get_int(sb_battery_power_mw);
}

int32_t lumia_subject_get_battery_charge_state(void)
{
    return lv_subject_get_int(sb_battery_charge_state);
}

int32_t lumia_subject_get_battery_presence(void)
{
    return lv_subject_get_int(sb_battery_presence);
}

int32_t lumia_subject_get_battery_charge_enabled(void)
{
    return lv_subject_get_int(sb_battery_charge_enabled);
}

int32_t lumia_subject_get_screen_lock(void)
{
    return lv_subject_get_int(sb_screen_lock);
}

int32_t lumia_subject_get_system_wifi_enabled(void)
{
    return lv_subject_get_int(sb_system_wifi_enabled);
}

int32_t lumia_subject_get_system_espnow_enabled(void)
{
    return lv_subject_get_int(sb_system_espnow_enabled);
}

int32_t lumia_subject_get_sounds_lock(void)
{
    return lv_subject_get_int(sb_sounds_lock);
}

int32_t lumia_subject_get_sounds_keyboard(void)
{
    return lv_subject_get_int(sb_sounds_keyboard);
}

int32_t lumia_subject_get_wake_double_tap(void)
{
    return lv_subject_get_int(sb_wake_double_tap);
}

int32_t lumia_subject_get_screen_timeout(void)
{
    return lv_subject_get_int(sb_screen_timeout);
}

int32_t lumia_subject_get_screen_charger_on(void)
{
    return lv_subject_get_int(sb_screen_charger_on);
}

int32_t lumia_subject_get_system_volume(void)
{
    return lv_subject_get_int(sb_system_volume);
}

int32_t lumia_subject_get_system_time_offset(void)
{
    return lv_subject_get_int(sb_system_time_offset);
}

int32_t lumia_subject_get_system_airplane(void)
{
    return lv_subject_get_int(sb_system_airplane);
}

int32_t lumia_subject_get_system_bluetooth(void)
{
    return lv_subject_get_int(sb_system_bluetooth);
}

int32_t lumia_subject_get_media_volume(void)
{
    return lv_subject_get_int(sb_media_volume);
}

int32_t lumia_subject_get_media_state(void)
{
    return lv_subject_get_int(sb_media_state);
}

int32_t lumia_subject_get_notification_count(void)
{
    return lv_subject_get_int(sb_notification_count);
}

int32_t lumia_subject_get_notification_sounds(void)
{
    return lv_subject_get_int(sb_notification_sounds);
}

int32_t lumia_subject_get_notification_peek(void)
{
    return lv_subject_get_int(sb_notification_peek);
}

/**********************
 * WEAK FUNCTIONS
 **********************/

void __attribute__((weak)) lumia_subject_system_theme_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_system_orientation_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_system_auto_rotate_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_system_brightness_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_system_theme_color_change(lv_color_t value)
{
}

void __attribute__((weak)) lumia_subject_home_tile_opa_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_home_tile_expand_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_system_pad_right_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_system_pad_bottom_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_navbar_opa_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_navbar_theme_color_change(lv_color_t value)
{
}

void __attribute__((weak)) lumia_subject_navbar_follow_theme_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_navbar_visible_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_navbar_hideable_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_status_view_visible_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_lockscreen_visible_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_battery_percent_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_battery_voltage_mv_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_battery_current_ma_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_battery_power_mw_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_battery_charge_state_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_battery_presence_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_battery_charge_enabled_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_screen_lock_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_system_wifi_enabled_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_system_espnow_enabled_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_sounds_lock_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_sounds_keyboard_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_wake_double_tap_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_screen_timeout_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_screen_charger_on_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_system_volume_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_system_time_offset_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_system_airplane_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_system_bluetooth_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_media_volume_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_media_state_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_notification_count_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_notification_sounds_change(int32_t value)
{
}

void __attribute__((weak)) lumia_subject_notification_peek_change(int32_t value)
{
}

/**********************
 * STATIC FUNCTIONS
 **********************/

static void color_subject_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    lv_color_t value = lv_subject_get_color(subject);
    void (*fn)(lv_color_t) = lv_observer_get_user_data(observer);
    if(fn) fn(value);
}

static void int_subject_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    int32_t value = lv_subject_get_int(subject);
    void (*fn)(int32_t) = lv_observer_get_user_data(observer);
    if(fn) fn(value);
}
