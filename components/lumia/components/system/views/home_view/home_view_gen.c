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
        home_tile_wide_create(container_0, icon_app_phone, "Phone", "screen_phone");

        home_tile_create(container_0, icon_app_message, "Messages", "screen_messages");

        home_tile_wide_create(container_0, icon_app_contacts, "Contacts", "screen_contacts");

        home_tile_create(container_0, icon_settings_time, "Clock", "screen_clock");

        home_tile_create(container_0, icon_app_calculator, "Calculator", "screen_calculator");

        home_tile_wide_create(container_0, icon_app_store, "Store", "screen_store");

        home_tile_create(container_0, icon_app_files, "Files", "screen_files");

        home_tile_wide_create(container_0, icon_app_calendar, "Calendar", "screen_calendar");

        home_tile_wide_create(container_0, icon_app_photos, "Photos", "screen_photos");

        home_tile_create(container_0, img_m5stack_64, "M5Burner Stats", "screen_m5burner");

        home_tile_create(container_0, icon_app_settings, "Settings", "screen_settings");

        home_tile_wide_create(container_0, icon_camera, "Camera", "screen_camera");

        home_tile_wide_create(container_0, icon_app_radio, "Internet Radio", "screen_radio");

        home_tile_create(container_0, icon_app_timer, "Timers", "screen_timers");

        home_tile_wide_create(container_0, icon_app_music, "Music", "screen_music");

        home_tile_create(container_0, icon_app_level, "Level", "screen_level");

        home_tile_create(container_0, icon_app_alarms, "Alarms", "screen_alarms");

        home_tile_wide_create(container_0, icon_app_weather, "Weather", "screen_weather");

        home_tile_create(container_0, icon_app_sound, "Sound Meter", "screen_sound_meter");

        home_tile_create(container_0, icon_app_recorder, "Recorder", "screen_recorder");

        home_tile_create(container_0, icon_app_stopwatch, "Stopwatch", "screen_stopwatch");

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

