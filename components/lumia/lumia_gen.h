/**
 * @file lumia_gen.h
 */

#ifndef LVGL_PRO_LUMIA_GEN_H
#define LVGL_PRO_LUMIA_GEN_H

#ifndef UI_SUBJECT_STRING_LENGTH
#define UI_SUBJECT_STRING_LENGTH 256
#endif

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

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif



/* Prototypes for target functions, needed by responsive const definitions */

void lumia_set_target(uint32_t target);
uint32_t lumia_get_target(void);
bool lumia_check_target(uint32_t target);

/*********************
 *      DEFINES
 *********************/

#define LUMIA_TARGET_UNDEFINED  (0 << 1)
#define LUMIA_TARGET_PORTRAIT   (1 << 1)
#define LUMIA_TARGET_LANDSCAPE  (1 << 2)
#define LUMIA_TARGET_ALL        0x0FFFFFFF

/* By default compile for all targets, allowing to switch to any targets at runtime */
#ifndef LUMIA_COMPILE_TARGET
#define LUMIA_COMPILE_TARGET LUMIA_TARGET_ALL
#endif

#define LUMIA_CHECK_COMPILE_TARGET(target) (LUMIA_COMPILE_TARGET & (target) ? 1 : 0)

#ifndef LV_XML_EVAL_STRING_BUF_SIZE
    #define LV_XML_EVAL_STRING_BUF_SIZE 256
#endif

/**
 * Animation path of a style transition with a `bezier(…)` easing. The control
 * points come from the transition descriptor's `user_data`, as a transition
 * descriptor cannot store animation parameters itself.
 */
static inline int32_t lumia_style_transition_bezier_path_helper(const lv_anim_t * a)
{
    const lv_anim_bezier3_para_t * para = (const lv_anim_bezier3_para_t *)lv_anim_get_user_data(a);
    if(para == NULL) return lv_anim_path_linear(a);

    lv_anim_t a_tmp = *a;
    lv_anim_set_bezier3_param(&a_tmp, para->x1, para->y1, para->x2, para->y2);
    return lv_anim_path_custom_bezier3(&a_tmp);
}

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/*-------------------
 * Permanent screens
 *------------------*/

/*----------------
 * Global styles
 *----------------*/

extern lv_style_t style_base_light;
extern lv_style_t style_base_grey;
extern lv_style_t style_base_dark;
extern lv_style_t style_text_light;
extern lv_style_t style_text_grey;
extern lv_style_t style_text_dark;
extern lv_style_t style_image_light;
extern lv_style_t style_image_grey;
extern lv_style_t style_image_dark;
extern lv_style_t style_landscape_right_pad;
extern lv_style_t style_portrait_bottom_pad;
extern lv_style_t style_top_pad;
extern lv_style_t style_obj_pressed;
extern lv_style_t style_icon_pressed;

/*----------------
 * Fonts
 *----------------*/

/* Targets: any */
extern lv_font_t * font_inter_24;
extern lv_font_t * font_inter_36;
extern lv_font_t * font_inter_42;
extern lv_font_t * font_inter_96;
extern lv_font_t * font_inter_120;


/*----------------
 * Images
 *----------------*/

/* Targets: any */
extern const void * icon_camera;
extern const void * icon_alarm;
extern const void * icon_battery;
extern const void * icon_dark_mode;
extern const void * icon_window;
extern const void * icon_back;
extern const void * icon_screen_off;
extern const void * icon_airplane;
extern const void * icon_rotation;
extern const void * icon_wifi;
extern const void * icon_settings;
extern const void * icon_brightness;
extern const void * icon_app_settings;
extern const void * icon_app_alarms;
extern const void * icon_app_calculator;
extern const void * icon_app_calendar;
extern const void * icon_app_clock;
extern const void * icon_app_contacts;
extern const void * icon_app_files;
extern const void * icon_app_message;
extern const void * icon_app_music;
extern const void * icon_app_phone;
extern const void * icon_app_photos;
extern const void * icon_app_radio;
extern const void * icon_app_recorder;
extern const void * icon_app_stopwatch;
extern const void * icon_app_store;
extern const void * icon_app_timer;
extern const void * icon_app_weather;
extern const void * icon_app_sound;
extern const void * icon_app_level;
extern const void * icon_settings_time;
extern const void * icon_settings_apps;
extern const void * icon_settings_accounts;
extern const void * icon_settings_updates;
extern const void * icon_settings_about;
extern const void * icon_settings_connectivity;
extern const void * icon_settings_devices;
extern const void * icon_settings_system;
extern const void * icon_settings_personalization;
extern const void * img_backpack_landscape;
extern const void * img_backpack_portrait;
extern const void * img_backpack_preview;
extern const void * img_islands_landscape;
extern const void * img_islands_portrait;
extern const void * img_islands_preview;
extern const void * img_night_camp_landscape;
extern const void * img_night_camp_portrait;
extern const void * img_night_camp_preview;
extern const void * img_windows_10_dark_landscape;
extern const void * img_windows_10_dark_portrait;
extern const void * img_windows_10_dark_preview;
extern const void * icon_lvgl;
extern const void * icon_bluetooth;
extern const void * img_lvgl_preview;
extern const void * icon_arrow_left;
extern const void * icon_arrow_right;
extern const void * icon_minus_sign;
extern const void * icon_plus_sign;
extern const void * img_lvgl_landscape;
extern const void * img_lvgl_portrait;
extern const void * img_lvgl_logo_white;
extern const void * icon_lock;
extern const void * icon_backspace;
extern const void * icon_charge;
extern const void * img_m5stack_128;
extern const void * icon_music_next;
extern const void * icon_music_pause;
extern const void * icon_music_play;
extern const void * icon_music_previous;
extern const void * icon_piano;
extern const void * icon_brainstorm;
extern const void * icon_microchip;
extern const void * icon_send;
extern const void * img_m5stack_64;
extern const void * icon_notification;
extern const void * img_notification;
extern const void * icon_espnow;

/*----------------
 * Subjects
 *----------------*/

extern lv_subject_t * sb_placeholder_int;
extern lv_subject_t * sb_system_theme;
extern lv_subject_t * sb_system_orientation;
extern lv_subject_t * sb_system_auto_rotate;
extern lv_subject_t * sb_system_brightness;
extern lv_subject_t * sb_system_time;
extern lv_subject_t * sb_system_date;
extern lv_subject_t * sb_system_theme_color;
extern lv_subject_t * sb_home_tile_opa;
extern lv_subject_t * sb_home_tile_expand;
extern lv_subject_t * sb_system_pad_right;
extern lv_subject_t * sb_system_pad_bottom;
extern lv_subject_t * sb_navbar_opa;
extern lv_subject_t * sb_navbar_theme_color;
extern lv_subject_t * sb_navbar_follow_theme;
extern lv_subject_t * sb_navbar_visible;
extern lv_subject_t * sb_navbar_hideable;
extern lv_subject_t * sb_status_view_visible;
extern lv_subject_t * sb_lockscreen_visible;
extern lv_subject_t * sb_homescreen_wallpaper;
extern lv_subject_t * sb_lockscreen_wallpaper;
extern lv_subject_t * sb_battery_percent;
extern lv_subject_t * sb_battery_voltage_mv;
extern lv_subject_t * sb_battery_current_ma;
extern lv_subject_t * sb_battery_power_mw;
extern lv_subject_t * sb_battery_charge_state;
extern lv_subject_t * sb_battery_presence;
extern lv_subject_t * sb_battery_charge_enabled;
extern lv_subject_t * sb_screen_lock;
extern lv_subject_t * sb_preview_usb_host_power;
extern lv_subject_t * sb_system_wifi_enabled;
extern lv_subject_t * sb_system_espnow_enabled;
extern lv_subject_t * sb_wifi_connected;
extern lv_subject_t * sb_wifi_connected_name;
extern lv_subject_t * sb_preview_external_antenna;
extern lv_subject_t * sb_preview_show_system_apps;
extern lv_subject_t * sb_preview_automatic_time;
extern lv_subject_t * sb_preview_use_24_hour_time;
extern lv_subject_t * sb_preview_automatic_sync;
extern lv_subject_t * sb_preview_automatic_update_checks;
extern lv_subject_t * sb_sounds_lock;
extern lv_subject_t * sb_sounds_keyboard;
extern lv_subject_t * sb_wake_double_tap;
extern lv_subject_t * sb_screen_timeout;
extern lv_subject_t * sb_screen_charger_on;
extern lv_subject_t * sb_system_volume;
extern lv_subject_t * sb_system_time_offset;
extern lv_subject_t * sb_system_airplane;
extern lv_subject_t * sb_system_bluetooth;
extern lv_subject_t * sb_media_volume;
extern lv_subject_t * sb_media_artist;
extern lv_subject_t * sb_media_track;
extern lv_subject_t * sb_media_app;
extern lv_subject_t * sb_media_state;
extern lv_subject_t * sb_split_selection;
extern lv_subject_t * sb_notification_count;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/*----------------
 * Event Callbacks
 *----------------*/

void theme_color_event_cb(lv_event_t * e);
void wp_button_events_cb(lv_event_t * e);
void wp_textarea_event_cb(lv_event_t * e);
void app_launch_event_cb(lv_event_t * e);
void settings_view_event_cb(lv_event_t * e);
void action_settings_event_cb(lv_event_t * e);
void on_home_screen_cb(lv_event_t * e);

/*----------------
 * Easing Callbacks
 *----------------*/

/**
 * Initialize the component library
 */

void lumia_init_gen(const char * asset_path);

/**********************
 *      MACROS
 **********************/

/**********************
 *   POST INCLUDES
 **********************/

/*Include all the widgets, components and screens of this library*/
#include "components/dialogs/wp_dialog_clock_city/wp_dialog_clock_city_gen.h"
#include "components/dialogs/wp_dialog_hhmm/wp_dialog_hhmm_gen.h"
#include "components/dialogs/wp_dialog_text_input/wp_dialog_text_input_gen.h"
#include "components/dialogs/wp_dialog_text/wp_dialog_text_gen.h"
#include "components/generic/a1_image/a1_image_gen.h"
#include "components/generic/app_keypad/app_keypad_gen.h"
#include "components/generic/app_main_list/app_main_list_gen.h"
#include "components/generic/app_page_plain/app_page_plain_gen.h"
#include "components/generic/app_page/app_page_gen.h"
#include "components/generic/app_panel/app_panel_gen.h"
#include "components/generic/app_preview_row/app_preview_row_gen.h"
#include "components/generic/app_secondary_list/app_secondary_list_gen.h"
#include "components/generic/app_split_view/app_split_view_gen.h"
#include "components/generic/app_title/app_title_gen.h"
#include "components/generic/column/column_gen.h"
#include "components/generic/container/container_gen.h"
#include "components/generic/key_button/key_button_gen.h"
#include "components/generic/lock_keypad/lock_keypad_gen.h"
#include "components/generic/notification_panel/notification_panel_gen.h"
#include "components/generic/row/row_gen.h"
#include "components/generic/settings_title/settings_title_gen.h"
#include "components/generic/textarea_plain/textarea_plain_gen.h"
#include "components/generic/themed_dark_image/themed_dark_image_gen.h"
#include "components/generic/themed_image/themed_image_gen.h"
#include "components/generic/wp_accent/wp_accent_gen.h"
#include "components/generic/wp_bar/wp_bar_gen.h"
#include "components/generic/wp_button/wp_button_gen.h"
#include "components/generic/wp_checkbox/wp_checkbox_gen.h"
#include "components/generic/wp_dropdown/wp_dropdown_gen.h"
#include "components/generic/wp_keyboard/wp_keyboard_gen.h"
#include "components/generic/wp_roller/wp_roller_gen.h"
#include "components/generic/wp_slider/wp_slider_gen.h"
#include "components/generic/wp_space/wp_space_gen.h"
#include "components/generic/wp_spinbox/wp_spinbox_gen.h"
#include "components/generic/wp_spinner/wp_spinner_gen.h"
#include "components/generic/wp_switch/wp_switch_gen.h"
#include "components/generic/wp_text/wp_text_gen.h"
#include "components/generic/wp_textarea/wp_textarea_gen.h"
#include "components/generic/wp_title/wp_title_gen.h"
#include "components/system/items/action_bar/action_bar_gen.h"
#include "components/system/items/action_button/action_button_gen.h"
#include "components/system/items/action_item/action_item_gen.h"
#include "components/system/items/app_list_item/app_list_item_gen.h"
#include "components/system/items/battery_bar/battery_bar_gen.h"
#include "components/system/items/calendar_item/calendar_item_gen.h"
#include "components/system/items/clock_item/clock_item_gen.h"
#include "components/system/items/home_tile_wide/home_tile_wide_gen.h"
#include "components/system/items/home_tile/home_tile_gen.h"
#include "components/system/items/image_button/image_button_gen.h"
#include "components/system/items/m5_dev_item/m5_dev_item_gen.h"
#include "components/system/items/m5_project_item/m5_project_item_gen.h"
#include "components/system/items/m5_trending_item/m5_trending_item_gen.h"
#include "components/system/items/media_card/media_card_gen.h"
#include "components/system/items/message_list_item/message_list_item_gen.h"
#include "components/system/items/message_text_item/message_text_item_gen.h"
#include "components/system/items/message_title/message_title_gen.h"
#include "components/system/items/nav_button/nav_button_gen.h"
#include "components/system/items/navigation_bar/navigation_bar_gen.h"
#include "components/system/items/notification_item/notification_item_gen.h"
#include "components/system/items/preview_item/preview_item_gen.h"
#include "components/system/items/settings_list_item/settings_list_item_gen.h"
#include "components/system/items/wifi_tem/wifi_tem_gen.h"
#include "components/system/status_bar/status_bar_gen.h"
#include "components/system/views/apps_view/apps_view_gen.h"
#include "components/system/views/home_view/home_view_gen.h"
#include "components/system/views/lockscreen_view/lockscreen_view_gen.h"
#include "components/system/views/settings/settings_about/settings_about_gen.h"
#include "components/system/views/settings/settings_accounts/settings_accounts_gen.h"
#include "components/system/views/settings/settings_apps/settings_apps_gen.h"
#include "components/system/views/settings/settings_connectivity/settings_connectivity_gen.h"
#include "components/system/views/settings/settings_detail/settings_detail_gen.h"
#include "components/system/views/settings/settings_devices/settings_devices_gen.h"
#include "components/system/views/settings/settings_home/settings_home_gen.h"
#include "components/system/views/settings/settings_notifications/settings_notifications_gen.h"
#include "components/system/views/settings/settings_personalization/settings_personalization_gen.h"
#include "components/system/views/settings/settings_system/settings_system_gen.h"
#include "components/system/views/settings/settings_time/settings_time_gen.h"
#include "components/system/views/settings/settings_updates/settings_updates_gen.h"
#include "components/system/views/status_view/status_view_gen.h"
#include "screens/apps/screen_alarms/screen_alarms_gen.h"
#include "screens/apps/screen_calculator/screen_calculator_gen.h"
#include "screens/apps/screen_camera/screen_camera_gen.h"
#include "screens/apps/screen_clock/screen_clock_gen.h"
#include "screens/apps/screen_contacts/screen_contacts_gen.h"
#include "screens/apps/screen_files/screen_files_gen.h"
#include "screens/apps/screen_level/screen_level_gen.h"
#include "screens/apps/screen_m5burner/screen_m5burner_gen.h"
#include "screens/apps/screen_messages/screen_messages_gen.h"
#include "screens/apps/screen_music/screen_music_gen.h"
#include "screens/apps/screen_phone/screen_phone_gen.h"
#include "screens/apps/screen_photos/screen_photos_gen.h"
#include "screens/apps/screen_radio/screen_radio_gen.h"
#include "screens/apps/screen_recorder/screen_recorder_gen.h"
#include "screens/apps/screen_sample/screen_sample_gen.h"
#include "screens/apps/screen_sound_meter/screen_sound_meter_gen.h"
#include "screens/apps/screen_split_view_example/screen_split_view_example_gen.h"
#include "screens/apps/screen_stopwatch/screen_stopwatch_gen.h"
#include "screens/apps/screen_store/screen_store_gen.h"
#include "screens/apps/screen_timers/screen_timers_gen.h"
#include "screens/apps/screen_weather/screen_weather_gen.h"
#include "screens/core/screen_boot/screen_boot_gen.h"
#include "screens/core/screen_calendar/screen_calendar_gen.h"
#include "screens/core/screen_home/screen_home_gen.h"
#include "screens/core/screen_settings/screen_settings_gen.h"
#include "widgets/wd_keyboard/wd_keyboard_gen.h"

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_LUMIA_GEN_H*/