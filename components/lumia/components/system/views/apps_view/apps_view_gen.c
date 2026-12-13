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
        app_list_item_create(container_0, icon_app_alarms, "alarms", "screen_alarms");

        app_list_item_create(container_0, icon_app_calculator, "calculator", "screen_calculator");

        app_list_item_create(container_0, icon_app_calendar, "calendar", "screen_calendar");

        app_list_item_create(container_0, icon_camera, "camera", "screen_camera");

        app_list_item_create(container_0, icon_settings_time, "clock", "screen_clock");

        app_list_item_create(container_0, icon_app_contacts, "contacts", "screen_contacts");

        app_list_item_create(container_0, icon_app_store, "espverse_stats", "screen_espverse");

        app_list_item_create(container_0, icon_app_files, "files", "screen_files");

        app_list_item_create(container_0, icon_app_radio, "internet_radio", "screen_radio");

        app_list_item_create(container_0, icon_app_level, "level", "screen_level");

        app_list_item_create(container_0, icon_app_message, "messages", "screen_messages");

        app_list_item_create(container_0, icon_app_music, "music", "screen_music");

        app_list_item_create(container_0, icon_app_phone, "phone", "screen_phone");

        app_list_item_create(container_0, icon_app_photos, "photos", "screen_photos");

        app_list_item_create(container_0, icon_app_recorder, "recorder", "screen_recorder");

        app_list_item_create(container_0, icon_app_settings, "settings", "screen_settings");

        app_list_item_create(container_0, icon_app_stopwatch, "stopwatch", "screen_stopwatch");

        app_list_item_create(container_0, icon_app_store, "store", "screen_store");

        app_list_item_create(container_0, icon_app_sound, "sound_meter", "screen_sound_meter");

        app_list_item_create(container_0, icon_app_timer, "timers", "screen_timers");

        app_list_item_create(container_0, icon_app_weather, "weather", "screen_weather");

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

