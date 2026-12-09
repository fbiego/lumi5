/**
 * @file apps_view_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "apps_view_gen.h"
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

lv_obj_t * apps_view_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_list;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_list);

        lv_style_set_width(&style_list, lv_pct(100));
        lv_style_set_height(&style_list, lv_pct(100));
        lv_style_set_layout(&style_list, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_list, LV_FLEX_FLOW_COLUMN);
        lv_style_set_pad_all(&style_list, 50);
        lv_style_set_pad_ver(&style_list, 100);
        lv_style_set_pad_row(&style_list, 30);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "apps_view_#");

        lv_obj_add_style(container_0, &style_list, 0);
        app_list_item_create(container_0, icon_app_alarms, "Alarms", "screen_alarms");

        app_list_item_create(container_0, icon_app_calculator, "Calculator", "screen_calculator");

        app_list_item_create(container_0, icon_app_calendar, "Calendar", "screen_calendar");

        app_list_item_create(container_0, icon_camera, "Camera", "screen_camera");

        app_list_item_create(container_0, icon_settings_time, "Clock", "screen_clock");

        app_list_item_create(container_0, icon_app_contacts, "Contacts", "screen_contacts");

        app_list_item_create(container_0, icon_app_files, "Files", "screen_files");

        app_list_item_create(container_0, icon_app_radio, "Internet Radio", "screen_radio");

        app_list_item_create(container_0, icon_app_level, "Level", "screen_level");

        app_list_item_create(container_0, icon_app_message, "Messages", "screen_messages");

        app_list_item_create(container_0, img_m5stack_64, "M5Burner Stats", "screen_m5burner");

        app_list_item_create(container_0, icon_app_music, "Music", "screen_music");

        app_list_item_create(container_0, icon_app_phone, "Phone", "screen_phone");

        app_list_item_create(container_0, icon_app_photos, "Photos", "screen_photos");

        app_list_item_create(container_0, icon_app_recorder, "Recorder", "screen_recorder");

        app_list_item_create(container_0, icon_app_settings, "Settings", "screen_settings");

        app_list_item_create(container_0, icon_app_stopwatch, "Stopwatch", "screen_stopwatch");

        app_list_item_create(container_0, icon_app_store, "Store", "screen_store");

        app_list_item_create(container_0, icon_app_sound, "Sound Meter", "screen_sound_meter");

        app_list_item_create(container_0, icon_app_timer, "Timers", "screen_timers");

        app_list_item_create(container_0, icon_app_weather, "Weather", "screen_weather");

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

