
/**
 * @file subjects.h
 * generated from globals.xml. DO NOT EDIT MANUALLY.
 */

#ifndef SUBJECTS_H
#define SUBJECTS_H


#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

                 
/**********************
 * INIT
 **********************/

/**
 * Re-initialize subjects and attach observers.
 */
void lumia_subjects_init(void);


/**********************
 * SET FUNCTIONS
 **********************/

/**
 * System theme light/dark set function.
 * @param value    New value
 */
void lumia_subject_set_system_theme(int32_t value);

/**
 * Screen orientation set function.
 * @param value    New value
 */
void lumia_subject_set_system_orientation(int32_t value);

/**
 * Screen auto rotate set function.
 * @param value    New value
 */
void lumia_subject_set_system_auto_rotate(int32_t value);

/**
 * System brightness set function.
 * @param value    New value
 */
void lumia_subject_set_system_brightness(int32_t value);

/**
 * System time set function.
 * @param value    New value
 */
void lumia_subject_set_system_time(const char * value);

/**
 * System date set function.
 * @param value    New value
 */
void lumia_subject_set_system_date(const char * value);

/**
 * Systemtheme color set function.
 * @param value    New value
 */
void lumia_subject_set_system_theme_color(lv_color_t value);

/**
 * Home Tile Opacity set function.
 * @param value    New value
 */
void lumia_subject_set_home_tile_opa(int32_t value);

/**
 * Expand hometile in landscape set function.
 * @param value    New value
 */
void lumia_subject_set_home_tile_expand(int32_t value);

/**
 * Activate pad right in landscape when navbar is shown set function.
 * @param value    New value
 */
void lumia_subject_set_system_pad_right(int32_t value);

/**
 * Activate pad bottom in portrait when navbar is hidded set function.
 * @param value    New value
 */
void lumia_subject_set_system_pad_bottom(int32_t value);

/**
 * Navbar Opacity set function.
 * @param value    New value
 */
void lumia_subject_set_navbar_opa(int32_t value);

/**
 * Navbar opa set function.
 * @param value    New value
 */
void lumia_subject_set_navbar_theme_color(lv_color_t value);

/**
 * Navbar follow theme set function.
 * @param value    New value
 */
void lumia_subject_set_navbar_follow_theme(int32_t value);

/**
 * Navbar visibility set function.
 * @param value    New value
 */
void lumia_subject_set_navbar_visible(int32_t value);

/**
 * Navbar hideable set function.
 * @param value    New value
 */
void lumia_subject_set_navbar_hideable(int32_t value);

/**
 * Status view visibility set function.
 * @param value    New value
 */
void lumia_subject_set_status_view_visible(int32_t value);

/**
 * Lockscreen visibility set function.
 * @param value    New value
 */
void lumia_subject_set_lockscreen_visible(int32_t value);

/**
 * Homescreen wallpaper set function.
 * @param value    New value
 */
void lumia_subject_set_homescreen_wallpaper(void * value);

/**
 * Lockscreen wallpaper set function.
 * @param value    New value
 */
void lumia_subject_set_lockscreen_wallpaper(void * value);

/**
 * Battery percentage set function.
 * @param value    New value
 */
void lumia_subject_set_battery_percent(int32_t value);

/**
 * Battery voltage millivolts set function.
 * @param value    New value
 */
void lumia_subject_set_battery_voltage_mv(int32_t value);

/**
 * Battery current milliamps set function.
 * @param value    New value
 */
void lumia_subject_set_battery_current_ma(int32_t value);

/**
 * Battery power milliwatts set function.
 * @param value    New value
 */
void lumia_subject_set_battery_power_mw(int32_t value);

/**
 * Battery charge state set function.
 * @param value    New value
 */
void lumia_subject_set_battery_charge_state(int32_t value);

/**
 * Battery presence set function.
 * @param value    New value
 */
void lumia_subject_set_battery_presence(int32_t value);

/**
 * Battery charge enabled set function.
 * @param value    New value
 */
void lumia_subject_set_battery_charge_enabled(int32_t value);

/**
 * Screen lock set function.
 * @param value    New value
 */
void lumia_subject_set_screen_lock(int32_t value);

/**
 * System wifi enabled set function.
 * @param value    New value
 */
void lumia_subject_set_system_wifi_enabled(int32_t value);

/**
 * System ESP NOW enabled set function.
 * @param value    New value
 */
void lumia_subject_set_system_espnow_enabled(int32_t value);

/**
 * Wifi Connected set function.
 * @param value    New value
 */
void lumia_subject_set_wifi_connected(int32_t value);

/**
 * Connected wifi name set function.
 * @param value    New value
 */
void lumia_subject_set_wifi_connected_name(const char * value);

/**
 * Screen lock sounds set function.
 * @param value    New value
 */
void lumia_subject_set_sounds_lock(int32_t value);

/**
 * Keyboard sounds set function.
 * @param value    New value
 */
void lumia_subject_set_sounds_keyboard(int32_t value);

/**
 * Wakeup screen with double tap set function.
 * @param value    New value
 */
void lumia_subject_set_wake_double_tap(int32_t value);

/**
 * Screen timeout set function.
 * @param value    New value
 */
void lumia_subject_set_screen_timeout(int32_t value);

/**
 * Keep screen on if charger is connected set function.
 * @param value    New value
 */
void lumia_subject_set_screen_charger_on(int32_t value);

/**
 * System volume set function.
 * @param value    New value
 */
void lumia_subject_set_system_volume(int32_t value);

/**
 * Time offset set function.
 * @param value    New value
 */
void lumia_subject_set_system_time_offset(int32_t value);

/**
 * System airplane mode set function.
 * @param value    New value
 */
void lumia_subject_set_system_airplane(int32_t value);

/**
 * System bluetooth set function.
 * @param value    New value
 */
void lumia_subject_set_system_bluetooth(int32_t value);

/**
 * Media volume set function.
 * @param value    New value
 */
void lumia_subject_set_media_volume(int32_t value);

/**
 * Media artist set function.
 * @param value    New value
 */
void lumia_subject_set_media_artist(const char * value);

/**
 * Media track name set function.
 * @param value    New value
 */
void lumia_subject_set_media_track(const char * value);

/**
 * App playing media set function.
 * @param value    New value
 */
void lumia_subject_set_media_app(const char * value);

/**
 * Media state 0 stopped, 1 paused, 2 playing set function.
 * @param value    New value
 */
void lumia_subject_set_media_state(int32_t value);

/**
 * Number of active notifications set function.
 * @param value    New value
 */
void lumia_subject_set_notification_count(int32_t value);

/**
 * Notifications peek set function.
 * @param value    New value
 */
void lumia_subject_set_notification_sounds(int32_t value);

/**
 * Notifications peek set function.
 * @param value    New value
 */
void lumia_subject_set_notification_peek(int32_t value);


/**********************
 * GET FUNCTIONS
 **********************/

/**
 * System theme light/dark get function.
 * @return         Current value
 */
int32_t lumia_subject_get_system_theme(void);

/**
 * Screen orientation get function.
 * @return         Current value
 */
int32_t lumia_subject_get_system_orientation(void);

/**
 * Screen auto rotate get function.
 * @return         Current value
 */
int32_t lumia_subject_get_system_auto_rotate(void);

/**
 * System brightness get function.
 * @return         Current value
 */
int32_t lumia_subject_get_system_brightness(void);

/**
 * Systemtheme color get function.
 * @return         Current value
 */
lv_color_t lumia_subject_get_system_theme_color(void);

/**
 * Home Tile Opacity get function.
 * @return         Current value
 */
int32_t lumia_subject_get_home_tile_opa(void);

/**
 * Expand hometile in landscape get function.
 * @return         Current value
 */
int32_t lumia_subject_get_home_tile_expand(void);

/**
 * Activate pad right in landscape when navbar is shown get function.
 * @return         Current value
 */
int32_t lumia_subject_get_system_pad_right(void);

/**
 * Activate pad bottom in portrait when navbar is hidded get function.
 * @return         Current value
 */
int32_t lumia_subject_get_system_pad_bottom(void);

/**
 * Navbar Opacity get function.
 * @return         Current value
 */
int32_t lumia_subject_get_navbar_opa(void);

/**
 * Navbar opa get function.
 * @return         Current value
 */
lv_color_t lumia_subject_get_navbar_theme_color(void);

/**
 * Navbar follow theme get function.
 * @return         Current value
 */
int32_t lumia_subject_get_navbar_follow_theme(void);

/**
 * Navbar visibility get function.
 * @return         Current value
 */
int32_t lumia_subject_get_navbar_visible(void);

/**
 * Navbar hideable get function.
 * @return         Current value
 */
int32_t lumia_subject_get_navbar_hideable(void);

/**
 * Status view visibility get function.
 * @return         Current value
 */
int32_t lumia_subject_get_status_view_visible(void);

/**
 * Lockscreen visibility get function.
 * @return         Current value
 */
int32_t lumia_subject_get_lockscreen_visible(void);

/**
 * Battery percentage get function.
 * @return         Current value
 */
int32_t lumia_subject_get_battery_percent(void);

/**
 * Battery voltage millivolts get function.
 * @return         Current value
 */
int32_t lumia_subject_get_battery_voltage_mv(void);

/**
 * Battery current milliamps get function.
 * @return         Current value
 */
int32_t lumia_subject_get_battery_current_ma(void);

/**
 * Battery power milliwatts get function.
 * @return         Current value
 */
int32_t lumia_subject_get_battery_power_mw(void);

/**
 * Battery charge state get function.
 * @return         Current value
 */
int32_t lumia_subject_get_battery_charge_state(void);

/**
 * Battery presence get function.
 * @return         Current value
 */
int32_t lumia_subject_get_battery_presence(void);

/**
 * Battery charge enabled get function.
 * @return         Current value
 */
int32_t lumia_subject_get_battery_charge_enabled(void);

/**
 * Screen lock get function.
 * @return         Current value
 */
int32_t lumia_subject_get_screen_lock(void);

/**
 * System wifi enabled get function.
 * @return         Current value
 */
int32_t lumia_subject_get_system_wifi_enabled(void);

/**
 * System ESP NOW enabled get function.
 * @return         Current value
 */
int32_t lumia_subject_get_system_espnow_enabled(void);

/**
 * Screen lock sounds get function.
 * @return         Current value
 */
int32_t lumia_subject_get_sounds_lock(void);

/**
 * Keyboard sounds get function.
 * @return         Current value
 */
int32_t lumia_subject_get_sounds_keyboard(void);

/**
 * Wakeup screen with double tap get function.
 * @return         Current value
 */
int32_t lumia_subject_get_wake_double_tap(void);

/**
 * Screen timeout get function.
 * @return         Current value
 */
int32_t lumia_subject_get_screen_timeout(void);

/**
 * Keep screen on if charger is connected get function.
 * @return         Current value
 */
int32_t lumia_subject_get_screen_charger_on(void);

/**
 * System volume get function.
 * @return         Current value
 */
int32_t lumia_subject_get_system_volume(void);

/**
 * Time offset get function.
 * @return         Current value
 */
int32_t lumia_subject_get_system_time_offset(void);

/**
 * System airplane mode get function.
 * @return         Current value
 */
int32_t lumia_subject_get_system_airplane(void);

/**
 * System bluetooth get function.
 * @return         Current value
 */
int32_t lumia_subject_get_system_bluetooth(void);

/**
 * Media volume get function.
 * @return         Current value
 */
int32_t lumia_subject_get_media_volume(void);

/**
 * Media state 0 stopped, 1 paused, 2 playing get function.
 * @return         Current value
 */
int32_t lumia_subject_get_media_state(void);

/**
 * Number of active notifications get function.
 * @return         Current value
 */
int32_t lumia_subject_get_notification_count(void);

/**
 * Notifications peek get function.
 * @return         Current value
 */
int32_t lumia_subject_get_notification_sounds(void);

/**
 * Notifications peek get function.
 * @return         Current value
 */
int32_t lumia_subject_get_notification_peek(void);


/**********************
 * CHANGE FUNCTIONS
 **********************/

/**
 * System theme light/dark change callback.
 * @param value    Updated value
 */
void lumia_subject_system_theme_change(int32_t value);

/**
 * Screen orientation change callback.
 * @param value    Updated value
 */
void lumia_subject_system_orientation_change(int32_t value);

/**
 * Screen auto rotate change callback.
 * @param value    Updated value
 */
void lumia_subject_system_auto_rotate_change(int32_t value);

/**
 * System brightness change callback.
 * @param value    Updated value
 */
void lumia_subject_system_brightness_change(int32_t value);

/**
 * Systemtheme color change callback.
 * @param value    Updated value
 */
void lumia_subject_system_theme_color_change(lv_color_t value);

/**
 * Home Tile Opacity change callback.
 * @param value    Updated value
 */
void lumia_subject_home_tile_opa_change(int32_t value);

/**
 * Expand hometile in landscape change callback.
 * @param value    Updated value
 */
void lumia_subject_home_tile_expand_change(int32_t value);

/**
 * Activate pad right in landscape when navbar is shown change callback.
 * @param value    Updated value
 */
void lumia_subject_system_pad_right_change(int32_t value);

/**
 * Activate pad bottom in portrait when navbar is hidded change callback.
 * @param value    Updated value
 */
void lumia_subject_system_pad_bottom_change(int32_t value);

/**
 * Navbar Opacity change callback.
 * @param value    Updated value
 */
void lumia_subject_navbar_opa_change(int32_t value);

/**
 * Navbar opa change callback.
 * @param value    Updated value
 */
void lumia_subject_navbar_theme_color_change(lv_color_t value);

/**
 * Navbar follow theme change callback.
 * @param value    Updated value
 */
void lumia_subject_navbar_follow_theme_change(int32_t value);

/**
 * Navbar visibility change callback.
 * @param value    Updated value
 */
void lumia_subject_navbar_visible_change(int32_t value);

/**
 * Navbar hideable change callback.
 * @param value    Updated value
 */
void lumia_subject_navbar_hideable_change(int32_t value);

/**
 * Status view visibility change callback.
 * @param value    Updated value
 */
void lumia_subject_status_view_visible_change(int32_t value);

/**
 * Lockscreen visibility change callback.
 * @param value    Updated value
 */
void lumia_subject_lockscreen_visible_change(int32_t value);

/**
 * Battery percentage change callback.
 * @param value    Updated value
 */
void lumia_subject_battery_percent_change(int32_t value);

/**
 * Battery voltage millivolts change callback.
 * @param value    Updated value
 */
void lumia_subject_battery_voltage_mv_change(int32_t value);

/**
 * Battery current milliamps change callback.
 * @param value    Updated value
 */
void lumia_subject_battery_current_ma_change(int32_t value);

/**
 * Battery power milliwatts change callback.
 * @param value    Updated value
 */
void lumia_subject_battery_power_mw_change(int32_t value);

/**
 * Battery charge state change callback.
 * @param value    Updated value
 */
void lumia_subject_battery_charge_state_change(int32_t value);

/**
 * Battery presence change callback.
 * @param value    Updated value
 */
void lumia_subject_battery_presence_change(int32_t value);

/**
 * Battery charge enabled change callback.
 * @param value    Updated value
 */
void lumia_subject_battery_charge_enabled_change(int32_t value);

/**
 * Screen lock change callback.
 * @param value    Updated value
 */
void lumia_subject_screen_lock_change(int32_t value);

/**
 * System wifi enabled change callback.
 * @param value    Updated value
 */
void lumia_subject_system_wifi_enabled_change(int32_t value);

/**
 * System ESP NOW enabled change callback.
 * @param value    Updated value
 */
void lumia_subject_system_espnow_enabled_change(int32_t value);

/**
 * Screen lock sounds change callback.
 * @param value    Updated value
 */
void lumia_subject_sounds_lock_change(int32_t value);

/**
 * Keyboard sounds change callback.
 * @param value    Updated value
 */
void lumia_subject_sounds_keyboard_change(int32_t value);

/**
 * Wakeup screen with double tap change callback.
 * @param value    Updated value
 */
void lumia_subject_wake_double_tap_change(int32_t value);

/**
 * Screen timeout change callback.
 * @param value    Updated value
 */
void lumia_subject_screen_timeout_change(int32_t value);

/**
 * Keep screen on if charger is connected change callback.
 * @param value    Updated value
 */
void lumia_subject_screen_charger_on_change(int32_t value);

/**
 * System volume change callback.
 * @param value    Updated value
 */
void lumia_subject_system_volume_change(int32_t value);

/**
 * Time offset change callback.
 * @param value    Updated value
 */
void lumia_subject_system_time_offset_change(int32_t value);

/**
 * System airplane mode change callback.
 * @param value    Updated value
 */
void lumia_subject_system_airplane_change(int32_t value);

/**
 * System bluetooth change callback.
 * @param value    Updated value
 */
void lumia_subject_system_bluetooth_change(int32_t value);

/**
 * Media volume change callback.
 * @param value    Updated value
 */
void lumia_subject_media_volume_change(int32_t value);

/**
 * Media state 0 stopped, 1 paused, 2 playing change callback.
 * @param value    Updated value
 */
void lumia_subject_media_state_change(int32_t value);

/**
 * Number of active notifications change callback.
 * @param value    Updated value
 */
void lumia_subject_notification_count_change(int32_t value);

/**
 * Notifications peek change callback.
 * @param value    Updated value
 */
void lumia_subject_notification_sounds_change(int32_t value);

/**
 * Notifications peek change callback.
 * @param value    Updated value
 */
void lumia_subject_notification_peek_change(int32_t value);


#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*SUBJECTS_H*/
