/**
 * @file lumia_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "lumia.h"

#if defined(LV_USE_XML) && LV_USE_XML
#include "widgets/wd_keyboard/wd_keyboard_private_gen.h"
#endif /* LV_USE_XML */

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void check_font(lv_font_t ** font, const char * name);

/**********************
 *  STATIC VARIABLES
 **********************/

static uint32_t lumia_target = LUMIA_COMPILE_TARGET;

/*----------------
 * Translations
 *----------------*/

#ifndef LV_EDITOR_PREVIEW
    static const char * translation_languages[] = {"en", "de", NULL};
    static const char * translation_tags[] = {"dog", "cat", "house", NULL};
    static const char * translation_texts[] = {
        "This is a dog", "Das ist ein Hund", /* dog */
        "A curious little cat", "Eine neugierige kleine Katze", /* cat */
        "The house is cozy and warm", "Das Haus ist gemütlich und warm", /* house */
    };
#endif

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

/*----------------
 * Fonts
 *----------------*/

lv_font_t * font_inter_24;
extern lv_font_t font_inter_24_data;
lv_font_t * font_inter_36;
extern lv_font_t font_inter_36_data;
lv_font_t * font_inter_42;
extern lv_font_t font_inter_42_data;
lv_font_t * font_inter_96;
extern lv_font_t font_inter_96_data;
lv_font_t * font_inter_120;
extern lv_font_t font_inter_120_data;

/*----------------
 * Images
 *----------------*/

/* Targets: any */
const void * icon_camera = NULL;
extern const void * icon_camera_data;
const void * icon_alarm = NULL;
extern const void * icon_alarm_data;
const void * icon_battery = NULL;
extern const void * icon_battery_data;
const void * icon_dark_mode = NULL;
extern const void * icon_dark_mode_data;
const void * icon_window = NULL;
extern const void * icon_window_data;
const void * icon_back = NULL;
extern const void * icon_back_data;
const void * icon_screen_off = NULL;
extern const void * icon_screen_off_data;
const void * icon_airplane = NULL;
extern const void * icon_airplane_data;
const void * icon_rotation = NULL;
extern const void * icon_rotation_data;
const void * icon_wifi = NULL;
extern const void * icon_wifi_data;
const void * icon_settings = NULL;
extern const void * icon_settings_data;
const void * icon_brightness = NULL;
extern const void * icon_brightness_data;
const void * icon_app_settings = NULL;
extern const void * icon_app_settings_data;
const void * icon_app_alarms = NULL;
extern const void * icon_app_alarms_data;
const void * icon_app_calculator = NULL;
extern const void * icon_app_calculator_data;
const void * icon_app_calendar = NULL;
extern const void * icon_app_calendar_data;
const void * icon_app_clock = NULL;
extern const void * icon_app_clock_data;
const void * icon_app_contacts = NULL;
extern const void * icon_app_contacts_data;
const void * icon_app_files = NULL;
extern const void * icon_app_files_data;
const void * icon_app_message = NULL;
extern const void * icon_app_message_data;
const void * icon_app_music = NULL;
extern const void * icon_app_music_data;
const void * icon_app_phone = NULL;
extern const void * icon_app_phone_data;
const void * icon_app_photos = NULL;
extern const void * icon_app_photos_data;
const void * icon_app_radio = NULL;
extern const void * icon_app_radio_data;
const void * icon_app_recorder = NULL;
extern const void * icon_app_recorder_data;
const void * icon_app_stopwatch = NULL;
extern const void * icon_app_stopwatch_data;
const void * icon_app_store = NULL;
extern const void * icon_app_store_data;
const void * icon_app_timer = NULL;
extern const void * icon_app_timer_data;
const void * icon_app_weather = NULL;
extern const void * icon_app_weather_data;
const void * icon_app_sound = NULL;
extern const void * icon_app_sound_data;
const void * icon_app_level = NULL;
extern const void * icon_app_level_data;
const void * icon_settings_time = NULL;
extern const void * icon_settings_time_data;
const void * icon_settings_apps = NULL;
extern const void * icon_settings_apps_data;
const void * icon_settings_accounts = NULL;
extern const void * icon_settings_accounts_data;
const void * icon_settings_updates = NULL;
extern const void * icon_settings_updates_data;
const void * icon_settings_about = NULL;
extern const void * icon_settings_about_data;
const void * icon_settings_connectivity = NULL;
extern const void * icon_settings_connectivity_data;
const void * icon_settings_devices = NULL;
extern const void * icon_settings_devices_data;
const void * icon_settings_system = NULL;
extern const void * icon_settings_system_data;
const void * icon_settings_personalization = NULL;
extern const void * icon_settings_personalization_data;
const void * img_backpack_landscape = NULL;
extern const void * img_backpack_landscape_data;
const void * img_backpack_portrait = NULL;
extern const void * img_backpack_portrait_data;
const void * img_backpack_preview = NULL;
extern const void * img_backpack_preview_data;
const void * img_islands_landscape = NULL;
extern const void * img_islands_landscape_data;
const void * img_islands_portrait = NULL;
extern const void * img_islands_portrait_data;
const void * img_islands_preview = NULL;
extern const void * img_islands_preview_data;
const void * img_night_camp_landscape = NULL;
extern const void * img_night_camp_landscape_data;
const void * img_night_camp_portrait = NULL;
extern const void * img_night_camp_portrait_data;
const void * img_night_camp_preview = NULL;
extern const void * img_night_camp_preview_data;
const void * img_windows_10_dark_landscape = NULL;
extern const void * img_windows_10_dark_landscape_data;
const void * img_windows_10_dark_portrait = NULL;
extern const void * img_windows_10_dark_portrait_data;
const void * img_windows_10_dark_preview = NULL;
extern const void * img_windows_10_dark_preview_data;
const void * icon_lvgl = NULL;
extern const void * icon_lvgl_data;
const void * icon_bluetooth = NULL;
extern const void * icon_bluetooth_data;
const void * img_lvgl_preview = NULL;
extern const void * img_lvgl_preview_data;
const void * icon_arrow_left = NULL;
extern const void * icon_arrow_left_data;
const void * icon_arrow_right = NULL;
extern const void * icon_arrow_right_data;
const void * icon_minus_sign = NULL;
extern const void * icon_minus_sign_data;
const void * icon_plus_sign = NULL;
extern const void * icon_plus_sign_data;
const void * img_lvgl_landscape = NULL;
extern const void * img_lvgl_landscape_data;
const void * img_lvgl_portrait = NULL;
extern const void * img_lvgl_portrait_data;
const void * img_lvgl_logo_white = NULL;
extern const void * img_lvgl_logo_white_data;
const void * icon_lock = NULL;
extern const void * icon_lock_data;
const void * icon_backspace = NULL;
extern const void * icon_backspace_data;
const void * icon_charge = NULL;
extern const void * icon_charge_data;
const void * img_m5stack_128 = NULL;
extern const void * img_m5stack_128_data;
const void * icon_music_next = NULL;
extern const void * icon_music_next_data;
const void * icon_music_pause = NULL;
extern const void * icon_music_pause_data;
const void * icon_music_play = NULL;
extern const void * icon_music_play_data;
const void * icon_music_previous = NULL;
extern const void * icon_music_previous_data;
const void * icon_piano = NULL;
extern const void * icon_piano_data;
const void * icon_brainstorm = NULL;
extern const void * icon_brainstorm_data;
const void * icon_microchip = NULL;
extern const void * icon_microchip_data;
const void * icon_send = NULL;
extern const void * icon_send_data;
const void * img_m5stack_64 = NULL;
extern const void * img_m5stack_64_data;
const void * icon_notification = NULL;
extern const void * icon_notification_data;
const void * img_notification = NULL;
extern const void * img_notification_data;
const void * icon_espnow = NULL;
extern const void * icon_espnow_data;

/*----------------
 * Global styles
 *----------------*/

lv_style_t style_base_light;
lv_style_t style_base_grey;
lv_style_t style_base_dark;
lv_style_t style_text_light;
lv_style_t style_text_grey;
lv_style_t style_text_dark;
lv_style_t style_image_light;
lv_style_t style_image_grey;
lv_style_t style_image_dark;
lv_style_t style_landscape_right_pad;
lv_style_t style_portrait_bottom_pad;
lv_style_t style_top_pad;
lv_style_t style_obj_pressed;
lv_style_t style_icon_pressed;

/*----------------
 * Subjects
 *----------------*/

lv_subject_t * sb_placeholder_int;
lv_subject_t * sb_system_theme;
lv_subject_t * sb_system_orientation;
lv_subject_t * sb_system_auto_rotate;
lv_subject_t * sb_system_brightness;
lv_subject_t * sb_system_time;
lv_subject_t * sb_system_date;
lv_subject_t * sb_system_theme_color;
lv_subject_t * sb_home_tile_opa;
lv_subject_t * sb_home_tile_expand;
lv_subject_t * sb_system_pad_right;
lv_subject_t * sb_system_pad_bottom;
lv_subject_t * sb_navbar_opa;
lv_subject_t * sb_navbar_theme_color;
lv_subject_t * sb_navbar_follow_theme;
lv_subject_t * sb_navbar_visible;
lv_subject_t * sb_navbar_hideable;
lv_subject_t * sb_status_view_visible;
lv_subject_t * sb_lockscreen_visible;
lv_subject_t * sb_homescreen_wallpaper;
lv_subject_t * sb_lockscreen_wallpaper;
lv_subject_t * sb_battery_percent;
lv_subject_t * sb_battery_voltage_mv;
lv_subject_t * sb_battery_current_ma;
lv_subject_t * sb_battery_power_mw;
lv_subject_t * sb_battery_charge_state;
lv_subject_t * sb_battery_presence;
lv_subject_t * sb_battery_charge_enabled;
lv_subject_t * sb_screen_lock;
lv_subject_t * sb_preview_usb_host_power;
lv_subject_t * sb_system_wifi_enabled;
lv_subject_t * sb_system_espnow_enabled;
lv_subject_t * sb_wifi_connected;
lv_subject_t * sb_wifi_connected_name;
lv_subject_t * sb_preview_external_antenna;
lv_subject_t * sb_preview_show_system_apps;
lv_subject_t * sb_preview_automatic_time;
lv_subject_t * sb_preview_use_24_hour_time;
lv_subject_t * sb_preview_automatic_sync;
lv_subject_t * sb_preview_automatic_update_checks;
lv_subject_t * sb_sounds_lock;
lv_subject_t * sb_sounds_keyboard;
lv_subject_t * sb_wake_double_tap;
lv_subject_t * sb_screen_timeout;
lv_subject_t * sb_screen_charger_on;
lv_subject_t * sb_system_volume;
lv_subject_t * sb_system_time_offset;
lv_subject_t * sb_system_airplane;
lv_subject_t * sb_system_bluetooth;
lv_subject_t * sb_media_volume;
lv_subject_t * sb_media_artist;
lv_subject_t * sb_media_track;
lv_subject_t * sb_media_app;
lv_subject_t * sb_media_state;
lv_subject_t * sb_split_selection;
lv_subject_t * sb_notification_count;
lv_subject_t * sb_notification_sounds;
lv_subject_t * sb_notification_peek;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lumia_init_gen(const char * asset_path)
{

    /*----------------
     * Fonts
     *----------------*/

    /* Targets: any */

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        if (!font_inter_24) {
            /* font_inter_24 */
            /* get font 'font_inter_24' from a C array */
            font_inter_24 = &font_inter_24_data;

        }
        if (!font_inter_36) {
            /* font_inter_36 */
            /* get font 'font_inter_36' from a C array */
            font_inter_36 = &font_inter_36_data;

        }
        if (!font_inter_42) {
            /* font_inter_42 */
            /* get font 'font_inter_42' from a C array */
            font_inter_42 = &font_inter_42_data;

        }
        if (!font_inter_96) {
            /* font_inter_96 */
            /* get font 'font_inter_96' from a C array */
            font_inter_96 = &font_inter_96_data;

        }
        if (!font_inter_120) {
            /* font_inter_120 */
            /* get font 'font_inter_120' from a C array */
            font_inter_120 = &font_inter_120_data;

        }
    }
    #endif

    /*----------------
     * Images
     *----------------*/

    /* Targets: any */
    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        /* icon_camera */
        if (!icon_camera) {
            icon_camera = &icon_camera_data;
        }
        /* icon_alarm */
        if (!icon_alarm) {
            icon_alarm = &icon_alarm_data;
        }
        /* icon_battery */
        if (!icon_battery) {
            icon_battery = &icon_battery_data;
        }
        /* icon_dark_mode */
        if (!icon_dark_mode) {
            icon_dark_mode = &icon_dark_mode_data;
        }
        /* icon_window */
        if (!icon_window) {
            icon_window = &icon_window_data;
        }
        /* icon_back */
        if (!icon_back) {
            icon_back = &icon_back_data;
        }
        /* icon_screen_off */
        if (!icon_screen_off) {
            icon_screen_off = &icon_screen_off_data;
        }
        /* icon_airplane */
        if (!icon_airplane) {
            icon_airplane = &icon_airplane_data;
        }
        /* icon_rotation */
        if (!icon_rotation) {
            icon_rotation = &icon_rotation_data;
        }
        /* icon_wifi */
        if (!icon_wifi) {
            icon_wifi = &icon_wifi_data;
        }
        /* icon_settings */
        if (!icon_settings) {
            icon_settings = &icon_settings_data;
        }
        /* icon_brightness */
        if (!icon_brightness) {
            icon_brightness = &icon_brightness_data;
        }
        /* icon_app_settings */
        if (!icon_app_settings) {
            icon_app_settings = &icon_app_settings_data;
        }
        /* icon_app_alarms */
        if (!icon_app_alarms) {
            icon_app_alarms = &icon_app_alarms_data;
        }
        /* icon_app_calculator */
        if (!icon_app_calculator) {
            icon_app_calculator = &icon_app_calculator_data;
        }
        /* icon_app_calendar */
        if (!icon_app_calendar) {
            icon_app_calendar = &icon_app_calendar_data;
        }
        /* icon_app_clock */
        if (!icon_app_clock) {
            icon_app_clock = &icon_app_clock_data;
        }
        /* icon_app_contacts */
        if (!icon_app_contacts) {
            icon_app_contacts = &icon_app_contacts_data;
        }
        /* icon_app_files */
        if (!icon_app_files) {
            icon_app_files = &icon_app_files_data;
        }
        /* icon_app_message */
        if (!icon_app_message) {
            icon_app_message = &icon_app_message_data;
        }
        /* icon_app_music */
        if (!icon_app_music) {
            icon_app_music = &icon_app_music_data;
        }
        /* icon_app_phone */
        if (!icon_app_phone) {
            icon_app_phone = &icon_app_phone_data;
        }
        /* icon_app_photos */
        if (!icon_app_photos) {
            icon_app_photos = &icon_app_photos_data;
        }
        /* icon_app_radio */
        if (!icon_app_radio) {
            icon_app_radio = &icon_app_radio_data;
        }
        /* icon_app_recorder */
        if (!icon_app_recorder) {
            icon_app_recorder = &icon_app_recorder_data;
        }
        /* icon_app_stopwatch */
        if (!icon_app_stopwatch) {
            icon_app_stopwatch = &icon_app_stopwatch_data;
        }
        /* icon_app_store */
        if (!icon_app_store) {
            icon_app_store = &icon_app_store_data;
        }
        /* icon_app_timer */
        if (!icon_app_timer) {
            icon_app_timer = &icon_app_timer_data;
        }
        /* icon_app_weather */
        if (!icon_app_weather) {
            icon_app_weather = &icon_app_weather_data;
        }
        /* icon_app_sound */
        if (!icon_app_sound) {
            icon_app_sound = &icon_app_sound_data;
        }
        /* icon_app_level */
        if (!icon_app_level) {
            icon_app_level = &icon_app_level_data;
        }
        /* icon_settings_time */
        if (!icon_settings_time) {
            icon_settings_time = &icon_settings_time_data;
        }
        /* icon_settings_apps */
        if (!icon_settings_apps) {
            icon_settings_apps = &icon_settings_apps_data;
        }
        /* icon_settings_accounts */
        if (!icon_settings_accounts) {
            icon_settings_accounts = &icon_settings_accounts_data;
        }
        /* icon_settings_updates */
        if (!icon_settings_updates) {
            icon_settings_updates = &icon_settings_updates_data;
        }
        /* icon_settings_about */
        if (!icon_settings_about) {
            icon_settings_about = &icon_settings_about_data;
        }
        /* icon_settings_connectivity */
        if (!icon_settings_connectivity) {
            icon_settings_connectivity = &icon_settings_connectivity_data;
        }
        /* icon_settings_devices */
        if (!icon_settings_devices) {
            icon_settings_devices = &icon_settings_devices_data;
        }
        /* icon_settings_system */
        if (!icon_settings_system) {
            icon_settings_system = &icon_settings_system_data;
        }
        /* icon_settings_personalization */
        if (!icon_settings_personalization) {
            icon_settings_personalization = &icon_settings_personalization_data;
        }
        /* img_backpack_landscape */
        if (!img_backpack_landscape) {
            img_backpack_landscape = &img_backpack_landscape_data;
        }
        /* img_backpack_portrait */
        if (!img_backpack_portrait) {
            img_backpack_portrait = &img_backpack_portrait_data;
        }
        /* img_backpack_preview */
        if (!img_backpack_preview) {
            img_backpack_preview = &img_backpack_preview_data;
        }
        /* img_islands_landscape */
        if (!img_islands_landscape) {
            img_islands_landscape = &img_islands_landscape_data;
        }
        /* img_islands_portrait */
        if (!img_islands_portrait) {
            img_islands_portrait = &img_islands_portrait_data;
        }
        /* img_islands_preview */
        if (!img_islands_preview) {
            img_islands_preview = &img_islands_preview_data;
        }
        /* img_night_camp_landscape */
        if (!img_night_camp_landscape) {
            img_night_camp_landscape = &img_night_camp_landscape_data;
        }
        /* img_night_camp_portrait */
        if (!img_night_camp_portrait) {
            img_night_camp_portrait = &img_night_camp_portrait_data;
        }
        /* img_night_camp_preview */
        if (!img_night_camp_preview) {
            img_night_camp_preview = &img_night_camp_preview_data;
        }
        /* img_windows_10_dark_landscape */
        if (!img_windows_10_dark_landscape) {
            img_windows_10_dark_landscape = &img_windows_10_dark_landscape_data;
        }
        /* img_windows_10_dark_portrait */
        if (!img_windows_10_dark_portrait) {
            img_windows_10_dark_portrait = &img_windows_10_dark_portrait_data;
        }
        /* img_windows_10_dark_preview */
        if (!img_windows_10_dark_preview) {
            img_windows_10_dark_preview = &img_windows_10_dark_preview_data;
        }
        /* icon_lvgl */
        if (!icon_lvgl) {
            icon_lvgl = &icon_lvgl_data;
        }
        /* icon_bluetooth */
        if (!icon_bluetooth) {
            icon_bluetooth = &icon_bluetooth_data;
        }
        /* img_lvgl_preview */
        if (!img_lvgl_preview) {
            img_lvgl_preview = &img_lvgl_preview_data;
        }
        /* icon_arrow_left */
        if (!icon_arrow_left) {
            icon_arrow_left = &icon_arrow_left_data;
        }
        /* icon_arrow_right */
        if (!icon_arrow_right) {
            icon_arrow_right = &icon_arrow_right_data;
        }
        /* icon_minus_sign */
        if (!icon_minus_sign) {
            icon_minus_sign = &icon_minus_sign_data;
        }
        /* icon_plus_sign */
        if (!icon_plus_sign) {
            icon_plus_sign = &icon_plus_sign_data;
        }
        /* img_lvgl_landscape */
        if (!img_lvgl_landscape) {
            img_lvgl_landscape = &img_lvgl_landscape_data;
        }
        /* img_lvgl_portrait */
        if (!img_lvgl_portrait) {
            img_lvgl_portrait = &img_lvgl_portrait_data;
        }
        /* img_lvgl_logo_white */
        if (!img_lvgl_logo_white) {
            img_lvgl_logo_white = &img_lvgl_logo_white_data;
        }
        /* icon_lock */
        if (!icon_lock) {
            icon_lock = &icon_lock_data;
        }
        /* icon_backspace */
        if (!icon_backspace) {
            icon_backspace = &icon_backspace_data;
        }
        /* icon_charge */
        if (!icon_charge) {
            icon_charge = &icon_charge_data;
        }
        /* img_m5stack_128 */
        if (!img_m5stack_128) {
            img_m5stack_128 = &img_m5stack_128_data;
        }
        /* icon_music_next */
        if (!icon_music_next) {
            icon_music_next = &icon_music_next_data;
        }
        /* icon_music_pause */
        if (!icon_music_pause) {
            icon_music_pause = &icon_music_pause_data;
        }
        /* icon_music_play */
        if (!icon_music_play) {
            icon_music_play = &icon_music_play_data;
        }
        /* icon_music_previous */
        if (!icon_music_previous) {
            icon_music_previous = &icon_music_previous_data;
        }
        /* icon_piano */
        if (!icon_piano) {
            icon_piano = &icon_piano_data;
        }
        /* icon_brainstorm */
        if (!icon_brainstorm) {
            icon_brainstorm = &icon_brainstorm_data;
        }
        /* icon_microchip */
        if (!icon_microchip) {
            icon_microchip = &icon_microchip_data;
        }
        /* icon_send */
        if (!icon_send) {
            icon_send = &icon_send_data;
        }
        /* img_m5stack_64 */
        if (!img_m5stack_64) {
            img_m5stack_64 = &img_m5stack_64_data;
        }
        /* icon_notification */
        if (!icon_notification) {
            icon_notification = &icon_notification_data;
        }
        /* img_notification */
        if (!img_notification) {
            img_notification = &img_notification_data;
        }
        /* icon_espnow */
        if (!icon_espnow) {
            icon_espnow = &icon_espnow_data;
        }
    }
    #endif

    /*----------------
     * Global styles
     *----------------*/

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base_light);
        lv_style_init(&style_base_grey);
        lv_style_init(&style_base_dark);
        lv_style_init(&style_text_light);
        lv_style_init(&style_text_grey);
        lv_style_init(&style_text_dark);
        lv_style_init(&style_image_light);
        lv_style_init(&style_image_grey);
        lv_style_init(&style_image_dark);
        lv_style_init(&style_landscape_right_pad);
        lv_style_init(&style_portrait_bottom_pad);
        lv_style_init(&style_top_pad);
        lv_style_init(&style_obj_pressed);
        lv_style_init(&style_icon_pressed);

        lv_style_set_bg_color(&style_base_light, lv_color_hex(0xffffff));
        lv_style_set_text_color(&style_base_light, lv_color_hex(0x000000));
        lv_style_set_border_color(&style_base_light, lv_color_hex(0x000000));
        lv_style_set_bg_color(&style_base_grey, lv_color_hex(0xa9a9a9));
        lv_style_set_text_color(&style_base_grey, lv_color_hex(0x000000));
        lv_style_set_border_color(&style_base_grey, lv_color_hex(0x808080));
        lv_style_set_bg_color(&style_base_dark, lv_color_hex(0x000000));
        lv_style_set_text_color(&style_base_dark, lv_color_hex(0xffffff));
        lv_style_set_border_color(&style_base_dark, lv_color_hex(0xffffff));
        lv_style_set_text_color(&style_text_light, lv_color_hex(0x000000));
        lv_style_set_text_color(&style_text_grey, lv_color_hex(0x727272));
        lv_style_set_text_color(&style_text_dark, lv_color_hex(0xffffff));
        lv_style_set_image_recolor(&style_image_light, lv_color_hex(0x000000));
        lv_style_set_image_recolor_opa(&style_image_light, 255);
        lv_style_set_image_recolor(&style_image_grey, lv_color_hex(0x727272));
        lv_style_set_image_recolor_opa(&style_image_grey, 255);
        lv_style_set_image_recolor(&style_image_dark, lv_color_hex(0xffffff));
        lv_style_set_image_recolor_opa(&style_image_dark, 255);
        lv_style_set_pad_right(&style_landscape_right_pad, 100);
        lv_style_set_pad_bottom(&style_portrait_bottom_pad, 100);
        lv_style_set_pad_top(&style_top_pad, 100);
        lv_style_set_bg_opa(&style_obj_pressed, 150);
        lv_style_set_bg_color(&style_icon_pressed, lv_color_hex(0xffffff));
        lv_style_set_bg_opa(&style_icon_pressed, 0);
        lv_style_set_image_recolor(&style_icon_pressed, lv_color_hex(0xa0a0a0));
        lv_style_set_image_recolor_opa(&style_icon_pressed, 200);

        style_inited = true;
    }

    /*----------------
     * Subjects
     *----------------*/
    sb_placeholder_int = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_placeholder_int, 0);
    sb_system_theme = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_theme, 0);
    lv_subject_set_max_value_int(sb_system_theme, 1);
    lv_subject_set_int(sb_system_theme, 1);
    sb_system_orientation = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_orientation, 0);
    lv_subject_set_max_value_int(sb_system_orientation, 1);
    lv_subject_set_int(sb_system_orientation, 0);
    sb_system_auto_rotate = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_auto_rotate, 0);
    lv_subject_set_max_value_int(sb_system_auto_rotate, 1);
    lv_subject_set_int(sb_system_auto_rotate, 0);
    sb_system_brightness = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_brightness, 1);
    lv_subject_set_max_value_int(sb_system_brightness, 100);
    lv_subject_set_int(sb_system_brightness, 70);
    static char sb_system_time_buf[UI_SUBJECT_STRING_LENGTH];
    static char sb_system_time_prev_buf[UI_SUBJECT_STRING_LENGTH];
    sb_system_time = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(sb_system_time, sb_system_time_buf, sb_system_time_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(sb_system_time, "14:36");
    static char sb_system_date_buf[UI_SUBJECT_STRING_LENGTH];
    static char sb_system_date_prev_buf[UI_SUBJECT_STRING_LENGTH];
    sb_system_date = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(sb_system_date, sb_system_date_buf, sb_system_date_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(sb_system_date, "Sunday, November 29");
    sb_system_theme_color = lv_subject_create(LV_SUBJECT_TYPE_COLOR);
    lv_subject_set_color(sb_system_theme_color, lv_color_hex(0x0050ef));
    sb_home_tile_opa = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_home_tile_opa, 0);
    lv_subject_set_max_value_int(sb_home_tile_opa, 255);
    lv_subject_set_int(sb_home_tile_opa, 255);
    sb_home_tile_expand = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_home_tile_expand, 0);
    lv_subject_set_max_value_int(sb_home_tile_expand, 1);
    lv_subject_set_int(sb_home_tile_expand, 0);
    sb_system_pad_right = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_pad_right, 0);
    lv_subject_set_max_value_int(sb_system_pad_right, 1);
    lv_subject_set_int(sb_system_pad_right, 0);
    sb_system_pad_bottom = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_pad_bottom, 0);
    lv_subject_set_max_value_int(sb_system_pad_bottom, 1);
    lv_subject_set_int(sb_system_pad_bottom, 1);
    sb_navbar_opa = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_navbar_opa, 20);
    lv_subject_set_max_value_int(sb_navbar_opa, 255);
    lv_subject_set_int(sb_navbar_opa, 255);
    sb_navbar_theme_color = lv_subject_create(LV_SUBJECT_TYPE_COLOR);
    lv_subject_set_color(sb_navbar_theme_color, lv_color_hex(0x000000));
    sb_navbar_follow_theme = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_navbar_follow_theme, 0);
    sb_navbar_visible = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_navbar_visible, 0);
    lv_subject_set_max_value_int(sb_navbar_visible, 1);
    lv_subject_set_int(sb_navbar_visible, 0);
    sb_navbar_hideable = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_navbar_hideable, 0);
    lv_subject_set_max_value_int(sb_navbar_hideable, 1);
    lv_subject_set_int(sb_navbar_hideable, 1);
    sb_status_view_visible = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_status_view_visible, 0);
    lv_subject_set_max_value_int(sb_status_view_visible, 1);
    lv_subject_set_int(sb_status_view_visible, 0);
    sb_lockscreen_visible = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_lockscreen_visible, 0);
    lv_subject_set_max_value_int(sb_lockscreen_visible, 1);
    lv_subject_set_int(sb_lockscreen_visible, 1);
    sb_homescreen_wallpaper = lv_subject_create(LV_SUBJECT_TYPE_POINTER);
    lv_subject_set_pointer(sb_homescreen_wallpaper, (void *)img_lvgl_portrait);
    sb_lockscreen_wallpaper = lv_subject_create(LV_SUBJECT_TYPE_POINTER);
    lv_subject_set_pointer(sb_lockscreen_wallpaper, (void *)img_lvgl_portrait);
    sb_battery_percent = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_battery_percent, 0);
    lv_subject_set_max_value_int(sb_battery_percent, 100);
    lv_subject_set_int(sb_battery_percent, 0);
    sb_battery_voltage_mv = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_battery_voltage_mv, 0);
    sb_battery_current_ma = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_battery_current_ma, 0);
    sb_battery_power_mw = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_battery_power_mw, 0);
    sb_battery_charge_state = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_battery_charge_state, 0);
    sb_battery_presence = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_battery_presence, 0);
    sb_battery_charge_enabled = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_battery_charge_enabled, 0);
    sb_screen_lock = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_screen_lock, 0);
    sb_preview_usb_host_power = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_usb_host_power, 0);
    lv_subject_set_max_value_int(sb_preview_usb_host_power, 1);
    lv_subject_set_int(sb_preview_usb_host_power, 1);
    sb_system_wifi_enabled = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_wifi_enabled, 0);
    lv_subject_set_max_value_int(sb_system_wifi_enabled, 1);
    lv_subject_set_int(sb_system_wifi_enabled, 0);
    sb_system_espnow_enabled = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_espnow_enabled, 0);
    lv_subject_set_max_value_int(sb_system_espnow_enabled, 1);
    lv_subject_set_int(sb_system_espnow_enabled, 0);
    sb_wifi_connected = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_wifi_connected, 0);
    lv_subject_set_max_value_int(sb_wifi_connected, 1);
    lv_subject_set_int(sb_wifi_connected, 0);
    static char sb_wifi_connected_name_buf[UI_SUBJECT_STRING_LENGTH];
    static char sb_wifi_connected_name_prev_buf[UI_SUBJECT_STRING_LENGTH];
    sb_wifi_connected_name = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(sb_wifi_connected_name, sb_wifi_connected_name_buf, sb_wifi_connected_name_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(sb_wifi_connected_name, "GitHub-2.4G");
    sb_preview_external_antenna = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_external_antenna, 0);
    lv_subject_set_max_value_int(sb_preview_external_antenna, 1);
    lv_subject_set_int(sb_preview_external_antenna, 0);
    sb_preview_show_system_apps = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_show_system_apps, 0);
    lv_subject_set_max_value_int(sb_preview_show_system_apps, 1);
    lv_subject_set_int(sb_preview_show_system_apps, 1);
    sb_preview_automatic_time = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_automatic_time, 0);
    lv_subject_set_max_value_int(sb_preview_automatic_time, 1);
    lv_subject_set_int(sb_preview_automatic_time, 0);
    sb_preview_use_24_hour_time = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_use_24_hour_time, 0);
    lv_subject_set_max_value_int(sb_preview_use_24_hour_time, 1);
    lv_subject_set_int(sb_preview_use_24_hour_time, 1);
    sb_preview_automatic_sync = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_automatic_sync, 0);
    lv_subject_set_max_value_int(sb_preview_automatic_sync, 1);
    lv_subject_set_int(sb_preview_automatic_sync, 0);
    sb_preview_automatic_update_checks = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_automatic_update_checks, 0);
    lv_subject_set_max_value_int(sb_preview_automatic_update_checks, 1);
    lv_subject_set_int(sb_preview_automatic_update_checks, 0);
    sb_sounds_lock = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_sounds_lock, 0);
    lv_subject_set_max_value_int(sb_sounds_lock, 1);
    lv_subject_set_int(sb_sounds_lock, 0);
    sb_sounds_keyboard = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_sounds_keyboard, 0);
    lv_subject_set_max_value_int(sb_sounds_keyboard, 1);
    lv_subject_set_int(sb_sounds_keyboard, 0);
    sb_wake_double_tap = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_wake_double_tap, 0);
    lv_subject_set_max_value_int(sb_wake_double_tap, 1);
    lv_subject_set_int(sb_wake_double_tap, 0);
    sb_screen_timeout = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_screen_timeout, 0);
    lv_subject_set_max_value_int(sb_screen_timeout, 3);
    lv_subject_set_int(sb_screen_timeout, 0);
    sb_screen_charger_on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_screen_charger_on, 0);
    lv_subject_set_max_value_int(sb_screen_charger_on, 1);
    lv_subject_set_int(sb_screen_charger_on, 0);
    sb_system_volume = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_volume, 0);
    lv_subject_set_max_value_int(sb_system_volume, 1);
    lv_subject_set_int(sb_system_volume, 0);
    sb_system_time_offset = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_system_time_offset, 0);
    sb_system_airplane = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_airplane, 0);
    lv_subject_set_max_value_int(sb_system_airplane, 1);
    lv_subject_set_int(sb_system_airplane, 0);
    sb_system_bluetooth = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_bluetooth, 0);
    lv_subject_set_max_value_int(sb_system_bluetooth, 1);
    lv_subject_set_int(sb_system_bluetooth, 1);
    sb_media_volume = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_media_volume, 0);
    lv_subject_set_max_value_int(sb_media_volume, 100);
    lv_subject_set_int(sb_media_volume, 50);
    static char sb_media_artist_buf[UI_SUBJECT_STRING_LENGTH];
    static char sb_media_artist_prev_buf[UI_SUBJECT_STRING_LENGTH];
    sb_media_artist = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(sb_media_artist, sb_media_artist_buf, sb_media_artist_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(sb_media_artist, "Taylor Swift");
    static char sb_media_track_buf[UI_SUBJECT_STRING_LENGTH];
    static char sb_media_track_prev_buf[UI_SUBJECT_STRING_LENGTH];
    sb_media_track = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(sb_media_track, sb_media_track_buf, sb_media_track_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(sb_media_track, "marjorie");
    static char sb_media_app_buf[UI_SUBJECT_STRING_LENGTH];
    static char sb_media_app_prev_buf[UI_SUBJECT_STRING_LENGTH];
    sb_media_app = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(sb_media_app, sb_media_app_buf, sb_media_app_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(sb_media_app, "Music");
    sb_media_state = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_media_state, 0);
    lv_subject_set_max_value_int(sb_media_state, 2);
    lv_subject_set_int(sb_media_state, 1);
    sb_split_selection = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_split_selection, 0);
    sb_notification_count = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_notification_count, 0);
    sb_notification_sounds = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_notification_sounds, 0);
    lv_subject_set_max_value_int(sb_notification_sounds, 1);
    lv_subject_set_int(sb_notification_sounds, 0);
    sb_notification_peek = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_notification_peek, 0);
    lv_subject_set_max_value_int(sb_notification_peek, 1);
    lv_subject_set_int(sb_notification_peek, 0);

    /*----------------
     * Translations
     *----------------*/

    #ifndef LV_EDITOR_PREVIEW
        lv_translation_add_static(translation_languages, translation_tags, translation_texts);
        lv_translation_set_language(translation_languages[0]);
    #endif

#if defined(LV_USE_XML) && LV_USE_XML
    /* Register widgets */
    wd_keyboard_register();

    /* Check all fonts / default if needed. This prevents fonts that are used in one target but
       defined in another from causing assertion failures during rendering of the Preview. */
    check_font(&font_inter_24, "font_inter_24");
    check_font(&font_inter_36, "font_inter_36");
    check_font(&font_inter_42, "font_inter_42");
    check_font(&font_inter_96, "font_inter_96");
    check_font(&font_inter_120, "font_inter_120");

    /* Register fonts */
    lv_xml_register_font(NULL, "font_inter_24", font_inter_24);
    lv_xml_register_font(NULL, "font_inter_36", font_inter_36);
    lv_xml_register_font(NULL, "font_inter_42", font_inter_42);
    lv_xml_register_font(NULL, "font_inter_96", font_inter_96);
    lv_xml_register_font(NULL, "font_inter_120", font_inter_120);

    /* Register subjects */
    lv_xml_register_subject(NULL, "sb_placeholder_int", sb_placeholder_int);
    lv_xml_register_subject(NULL, "sb_system_theme", sb_system_theme);
    lv_xml_register_subject(NULL, "sb_system_orientation", sb_system_orientation);
    lv_xml_register_subject(NULL, "sb_system_auto_rotate", sb_system_auto_rotate);
    lv_xml_register_subject(NULL, "sb_system_brightness", sb_system_brightness);
    lv_xml_register_subject(NULL, "sb_system_time", sb_system_time);
    lv_xml_register_subject(NULL, "sb_system_date", sb_system_date);
    lv_xml_register_subject(NULL, "sb_system_theme_color", sb_system_theme_color);
    lv_xml_register_subject(NULL, "sb_home_tile_opa", sb_home_tile_opa);
    lv_xml_register_subject(NULL, "sb_home_tile_expand", sb_home_tile_expand);
    lv_xml_register_subject(NULL, "sb_system_pad_right", sb_system_pad_right);
    lv_xml_register_subject(NULL, "sb_system_pad_bottom", sb_system_pad_bottom);
    lv_xml_register_subject(NULL, "sb_navbar_opa", sb_navbar_opa);
    lv_xml_register_subject(NULL, "sb_navbar_theme_color", sb_navbar_theme_color);
    lv_xml_register_subject(NULL, "sb_navbar_follow_theme", sb_navbar_follow_theme);
    lv_xml_register_subject(NULL, "sb_navbar_visible", sb_navbar_visible);
    lv_xml_register_subject(NULL, "sb_navbar_hideable", sb_navbar_hideable);
    lv_xml_register_subject(NULL, "sb_status_view_visible", sb_status_view_visible);
    lv_xml_register_subject(NULL, "sb_lockscreen_visible", sb_lockscreen_visible);
    lv_xml_register_subject(NULL, "sb_homescreen_wallpaper", sb_homescreen_wallpaper);
    lv_xml_register_subject(NULL, "sb_lockscreen_wallpaper", sb_lockscreen_wallpaper);
    lv_xml_register_subject(NULL, "sb_battery_percent", sb_battery_percent);
    lv_xml_register_subject(NULL, "sb_battery_voltage_mv", sb_battery_voltage_mv);
    lv_xml_register_subject(NULL, "sb_battery_current_ma", sb_battery_current_ma);
    lv_xml_register_subject(NULL, "sb_battery_power_mw", sb_battery_power_mw);
    lv_xml_register_subject(NULL, "sb_battery_charge_state", sb_battery_charge_state);
    lv_xml_register_subject(NULL, "sb_battery_presence", sb_battery_presence);
    lv_xml_register_subject(NULL, "sb_battery_charge_enabled", sb_battery_charge_enabled);
    lv_xml_register_subject(NULL, "sb_screen_lock", sb_screen_lock);
    lv_xml_register_subject(NULL, "sb_preview_usb_host_power", sb_preview_usb_host_power);
    lv_xml_register_subject(NULL, "sb_system_wifi_enabled", sb_system_wifi_enabled);
    lv_xml_register_subject(NULL, "sb_system_espnow_enabled", sb_system_espnow_enabled);
    lv_xml_register_subject(NULL, "sb_wifi_connected", sb_wifi_connected);
    lv_xml_register_subject(NULL, "sb_wifi_connected_name", sb_wifi_connected_name);
    lv_xml_register_subject(NULL, "sb_preview_external_antenna", sb_preview_external_antenna);
    lv_xml_register_subject(NULL, "sb_preview_show_system_apps", sb_preview_show_system_apps);
    lv_xml_register_subject(NULL, "sb_preview_automatic_time", sb_preview_automatic_time);
    lv_xml_register_subject(NULL, "sb_preview_use_24_hour_time", sb_preview_use_24_hour_time);
    lv_xml_register_subject(NULL, "sb_preview_automatic_sync", sb_preview_automatic_sync);
    lv_xml_register_subject(NULL, "sb_preview_automatic_update_checks", sb_preview_automatic_update_checks);
    lv_xml_register_subject(NULL, "sb_sounds_lock", sb_sounds_lock);
    lv_xml_register_subject(NULL, "sb_sounds_keyboard", sb_sounds_keyboard);
    lv_xml_register_subject(NULL, "sb_wake_double_tap", sb_wake_double_tap);
    lv_xml_register_subject(NULL, "sb_screen_timeout", sb_screen_timeout);
    lv_xml_register_subject(NULL, "sb_screen_charger_on", sb_screen_charger_on);
    lv_xml_register_subject(NULL, "sb_system_volume", sb_system_volume);
    lv_xml_register_subject(NULL, "sb_system_time_offset", sb_system_time_offset);
    lv_xml_register_subject(NULL, "sb_system_airplane", sb_system_airplane);
    lv_xml_register_subject(NULL, "sb_system_bluetooth", sb_system_bluetooth);
    lv_xml_register_subject(NULL, "sb_media_volume", sb_media_volume);
    lv_xml_register_subject(NULL, "sb_media_artist", sb_media_artist);
    lv_xml_register_subject(NULL, "sb_media_track", sb_media_track);
    lv_xml_register_subject(NULL, "sb_media_app", sb_media_app);
    lv_xml_register_subject(NULL, "sb_media_state", sb_media_state);
    lv_xml_register_subject(NULL, "sb_split_selection", sb_split_selection);
    lv_xml_register_subject(NULL, "sb_notification_count", sb_notification_count);
    lv_xml_register_subject(NULL, "sb_notification_sounds", sb_notification_sounds);
    lv_xml_register_subject(NULL, "sb_notification_peek", sb_notification_peek);

    /* Register callbacks */
    lv_xml_register_event_cb(NULL, "theme_color_event_cb", theme_color_event_cb);
    lv_xml_register_event_cb(NULL, "wp_button_events_cb", wp_button_events_cb);
    lv_xml_register_event_cb(NULL, "wp_textarea_event_cb", wp_textarea_event_cb);
    lv_xml_register_event_cb(NULL, "app_launch_event_cb", app_launch_event_cb);
    lv_xml_register_event_cb(NULL, "settings_view_event_cb", settings_view_event_cb);
    lv_xml_register_event_cb(NULL, "action_settings_event_cb", action_settings_event_cb);
    lv_xml_register_event_cb(NULL, "on_home_screen_cb", on_home_screen_cb);

    /* Register easing callbacks */

    /* Register images */
    lv_xml_register_image(NULL, "icon_camera", icon_camera);
    lv_xml_register_image(NULL, "icon_alarm", icon_alarm);
    lv_xml_register_image(NULL, "icon_battery", icon_battery);
    lv_xml_register_image(NULL, "icon_dark_mode", icon_dark_mode);
    lv_xml_register_image(NULL, "icon_window", icon_window);
    lv_xml_register_image(NULL, "icon_back", icon_back);
    lv_xml_register_image(NULL, "icon_screen_off", icon_screen_off);
    lv_xml_register_image(NULL, "icon_airplane", icon_airplane);
    lv_xml_register_image(NULL, "icon_rotation", icon_rotation);
    lv_xml_register_image(NULL, "icon_wifi", icon_wifi);
    lv_xml_register_image(NULL, "icon_settings", icon_settings);
    lv_xml_register_image(NULL, "icon_brightness", icon_brightness);
    lv_xml_register_image(NULL, "icon_app_settings", icon_app_settings);
    lv_xml_register_image(NULL, "icon_app_alarms", icon_app_alarms);
    lv_xml_register_image(NULL, "icon_app_calculator", icon_app_calculator);
    lv_xml_register_image(NULL, "icon_app_calendar", icon_app_calendar);
    lv_xml_register_image(NULL, "icon_app_clock", icon_app_clock);
    lv_xml_register_image(NULL, "icon_app_contacts", icon_app_contacts);
    lv_xml_register_image(NULL, "icon_app_files", icon_app_files);
    lv_xml_register_image(NULL, "icon_app_message", icon_app_message);
    lv_xml_register_image(NULL, "icon_app_music", icon_app_music);
    lv_xml_register_image(NULL, "icon_app_phone", icon_app_phone);
    lv_xml_register_image(NULL, "icon_app_photos", icon_app_photos);
    lv_xml_register_image(NULL, "icon_app_radio", icon_app_radio);
    lv_xml_register_image(NULL, "icon_app_recorder", icon_app_recorder);
    lv_xml_register_image(NULL, "icon_app_stopwatch", icon_app_stopwatch);
    lv_xml_register_image(NULL, "icon_app_store", icon_app_store);
    lv_xml_register_image(NULL, "icon_app_timer", icon_app_timer);
    lv_xml_register_image(NULL, "icon_app_weather", icon_app_weather);
    lv_xml_register_image(NULL, "icon_app_sound", icon_app_sound);
    lv_xml_register_image(NULL, "icon_app_level", icon_app_level);
    lv_xml_register_image(NULL, "icon_settings_time", icon_settings_time);
    lv_xml_register_image(NULL, "icon_settings_apps", icon_settings_apps);
    lv_xml_register_image(NULL, "icon_settings_accounts", icon_settings_accounts);
    lv_xml_register_image(NULL, "icon_settings_updates", icon_settings_updates);
    lv_xml_register_image(NULL, "icon_settings_about", icon_settings_about);
    lv_xml_register_image(NULL, "icon_settings_connectivity", icon_settings_connectivity);
    lv_xml_register_image(NULL, "icon_settings_devices", icon_settings_devices);
    lv_xml_register_image(NULL, "icon_settings_system", icon_settings_system);
    lv_xml_register_image(NULL, "icon_settings_personalization", icon_settings_personalization);
    lv_xml_register_image(NULL, "img_backpack_landscape", img_backpack_landscape);
    lv_xml_register_image(NULL, "img_backpack_portrait", img_backpack_portrait);
    lv_xml_register_image(NULL, "img_backpack_preview", img_backpack_preview);
    lv_xml_register_image(NULL, "img_islands_landscape", img_islands_landscape);
    lv_xml_register_image(NULL, "img_islands_portrait", img_islands_portrait);
    lv_xml_register_image(NULL, "img_islands_preview", img_islands_preview);
    lv_xml_register_image(NULL, "img_night_camp_landscape", img_night_camp_landscape);
    lv_xml_register_image(NULL, "img_night_camp_portrait", img_night_camp_portrait);
    lv_xml_register_image(NULL, "img_night_camp_preview", img_night_camp_preview);
    lv_xml_register_image(NULL, "img_windows_10_dark_landscape", img_windows_10_dark_landscape);
    lv_xml_register_image(NULL, "img_windows_10_dark_portrait", img_windows_10_dark_portrait);
    lv_xml_register_image(NULL, "img_windows_10_dark_preview", img_windows_10_dark_preview);
    lv_xml_register_image(NULL, "icon_lvgl", icon_lvgl);
    lv_xml_register_image(NULL, "icon_bluetooth", icon_bluetooth);
    lv_xml_register_image(NULL, "img_lvgl_preview", img_lvgl_preview);
    lv_xml_register_image(NULL, "icon_arrow_left", icon_arrow_left);
    lv_xml_register_image(NULL, "icon_arrow_right", icon_arrow_right);
    lv_xml_register_image(NULL, "icon_minus_sign", icon_minus_sign);
    lv_xml_register_image(NULL, "icon_plus_sign", icon_plus_sign);
    lv_xml_register_image(NULL, "img_lvgl_landscape", img_lvgl_landscape);
    lv_xml_register_image(NULL, "img_lvgl_portrait", img_lvgl_portrait);
    lv_xml_register_image(NULL, "img_lvgl_logo_white", img_lvgl_logo_white);
    lv_xml_register_image(NULL, "icon_lock", icon_lock);
    lv_xml_register_image(NULL, "icon_backspace", icon_backspace);
    lv_xml_register_image(NULL, "icon_charge", icon_charge);
    lv_xml_register_image(NULL, "img_m5stack_128", img_m5stack_128);
    lv_xml_register_image(NULL, "icon_music_next", icon_music_next);
    lv_xml_register_image(NULL, "icon_music_pause", icon_music_pause);
    lv_xml_register_image(NULL, "icon_music_play", icon_music_play);
    lv_xml_register_image(NULL, "icon_music_previous", icon_music_previous);
    lv_xml_register_image(NULL, "icon_piano", icon_piano);
    lv_xml_register_image(NULL, "icon_brainstorm", icon_brainstorm);
    lv_xml_register_image(NULL, "icon_microchip", icon_microchip);
    lv_xml_register_image(NULL, "icon_send", icon_send);
    lv_xml_register_image(NULL, "img_m5stack_64", img_m5stack_64);
    lv_xml_register_image(NULL, "icon_notification", icon_notification);
    lv_xml_register_image(NULL, "img_notification", img_notification);
    lv_xml_register_image(NULL, "icon_espnow", icon_espnow);
#endif

#if !defined(LV_USE_XML) || LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manually from XML using lv_xml_create() */
#endif
}

void lumia_set_target(uint32_t target)
{
    lumia_target = target;
}

uint32_t lumia_get_target(void)
{
    return lumia_target;
}

bool lumia_check_target(uint32_t target)
{
    return (lumia_target & target) ? true : false;
}

/* Callbacks */
#if defined(LV_EDITOR_PREVIEW)
void __attribute__((weak)) theme_color_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("theme_color_event_cb was called\n");
}
void __attribute__((weak)) wp_button_events_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("wp_button_events_cb was called\n");
}
void __attribute__((weak)) wp_textarea_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("wp_textarea_event_cb was called\n");
}
void __attribute__((weak)) app_launch_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("app_launch_event_cb was called\n");
}
void __attribute__((weak)) settings_view_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("settings_view_event_cb was called\n");
}
void __attribute__((weak)) action_settings_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("action_settings_event_cb was called\n");
}
void __attribute__((weak)) on_home_screen_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("on_home_screen_cb was called\n");
}
#endif

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void check_font(lv_font_t ** font, const char * name)
{
    if (!(*font)) {
        *font = (lv_font_t *)LV_FONT_DEFAULT;
        LV_LOG_WARN("font `%s` was not set. Using `LV_FONT_DEFAULT` instead", name);
    }
}