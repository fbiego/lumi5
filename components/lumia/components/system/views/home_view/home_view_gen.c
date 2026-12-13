/**
 * @file home_view_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "home_view_gen.h"
#include "../../../../lumia.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * home_view_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_flex;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_flex);

        lv_style_set_width(&style_flex, lv_pct(100));
        lv_style_set_height(&style_flex, lv_pct(100));
        lv_style_set_pad_all(&style_flex, 14);
        lv_style_set_pad_top(&style_flex, 80);
        lv_style_set_pad_bottom(&style_flex, 100);
        lv_style_set_pad_column(&style_flex, 15);
        lv_style_set_pad_row(&style_flex, 15);
        lv_style_set_layout(&style_flex, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_flex, LV_FLEX_FLOW_ROW_WRAP);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "home_view_#");

        lv_obj_add_style(container_0, &style_flex, 0);
        home_tile_wide_create(container_0, icon_app_phone, "phone", "screen_phone");

        home_tile_create(container_0, icon_app_message, "messages", "screen_messages");

        home_tile_wide_create(container_0, icon_app_contacts, "contacts", "screen_contacts");

        home_tile_create(container_0, icon_settings_time, "clock", "screen_clock");

        home_tile_create(container_0, icon_app_calculator, "calculator", "screen_calculator");

        home_tile_wide_create(container_0, icon_app_store, "store", "screen_store");

        home_tile_create(container_0, icon_app_files, "files", "screen_files");

        home_tile_wide_create(container_0, icon_app_calendar, "calendar", "screen_calendar");

        home_tile_wide_create(container_0, icon_app_photos, "photos", "screen_photos");

        home_tile_create(container_0, icon_app_store, "espverse_stats", "screen_espverse");

        home_tile_create(container_0, icon_app_settings, "settings", "screen_settings");

        home_tile_wide_create(container_0, icon_camera, "camera", "screen_camera");

        home_tile_wide_create(container_0, icon_app_radio, "internet_radio", "screen_radio");

        home_tile_create(container_0, icon_app_timer, "timers", "screen_timers");

        home_tile_wide_create(container_0, icon_app_music, "music", "screen_music");

        home_tile_create(container_0, icon_app_level, "level", "screen_level");

        home_tile_create(container_0, icon_app_alarms, "alarms", "screen_alarms");

        home_tile_wide_create(container_0, icon_app_weather, "weather", "screen_weather");

        home_tile_create(container_0, icon_app_sound, "sound_meter", "screen_sound_meter");

        home_tile_create(container_0, icon_app_recorder, "recorder", "screen_recorder");

        home_tile_create(container_0, icon_app_stopwatch, "stopwatch", "screen_stopwatch");

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

