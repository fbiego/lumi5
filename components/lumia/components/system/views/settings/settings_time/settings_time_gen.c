/**
 * @file settings_time_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_time_gen.h"
#include "../../../../../lumia.h"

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

lv_obj_t * settings_time_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * settings_detail_0 = settings_detail_create(parent);
        lv_obj_set_name_static(settings_detail_0, "settings_time_#");

        lv_obj_t * wp_title_0 = wp_title_create(settings_detail_0);
        lv_label_set_translation_tag(wp_title_0, "current_date_time");

        lv_obj_t * wp_text_0 = wp_text_create(settings_detail_0);
        lv_label_bind_text(wp_text_0, sb_system_time, NULL);

        lv_obj_t * wp_text_1 = wp_text_create(settings_detail_0);
        lv_label_bind_text(wp_text_1, sb_system_date, NULL);

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_1 = wp_title_create(settings_detail_0);
        lv_label_set_translation_tag(wp_title_1, "device_clock");

        wp_switch_create(settings_detail_0, "automatic_time", sb_preview_automatic_time);

        lv_obj_t * row_0 = row_create(settings_detail_0);
        wp_button_create(row_0, "sync_now", "time_sync");

        lv_obj_t * set_time_manual = wp_button_create(row_0, "set_manually", "none");
        lv_obj_set_name(set_time_manual, "set_time_manual");

        lv_obj_t * time_sync_status = wp_text_create(settings_detail_0);
        lv_obj_set_name(time_sync_status, "time_sync_status");
        lv_label_set_translation_tag(time_sync_status, "not_synced");

        wp_switch_create(settings_detail_0, "use_24_hours", sb_preview_use_24_hour_time);

        lv_obj_t * wp_text_2 = wp_text_create(settings_detail_0);
        lv_label_set_translation_tag(wp_text_2, "time_zone");

        lv_obj_t * wp_dropdown_0 = wp_dropdown_create(settings_detail_0);
        lv_obj_set_width(wp_dropdown_0, 320);
        lv_dropdown_bind_value(wp_dropdown_0, sb_system_time_offset);
        lv_dropdown_set_options(wp_dropdown_0, "UTC-12:00\nUTC-11:00\nUTC-10:00\nUTC-09:30\nUTC-09:00\nUTC-08:00\nUTC-07:00\nUTC-06:00\nUTC-05:00\nUTC-04:00\nUTC-03:30\nUTC-03:00\nUTC-02:00\nUTC-01:00\nUTC+00:00\nUTC+01:00\nUTC+02:00\nUTC+03:00\nUTC+03:30\nUTC+04:00\nUTC+04:30\nUTC+05:00\nUTC+05:30\nUTC+05:45\nUTC+06:00\nUTC+06:30\nUTC+07:00\nUTC+08:00\nUTC+08:45\nUTC+09:00\nUTC+09:30\nUTC+10:00\nUTC+10:30\nUTC+11:00\nUTC+12:00\nUTC+12:45\nUTC+13:00\nUTC+14:00");

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_2 = wp_title_create(settings_detail_0);
        lv_label_set_translation_tag(wp_title_2, "language");

        lv_obj_t * ui_language = wp_dropdown_create(settings_detail_0);
        lv_obj_set_name(ui_language, "ui_language");
        lv_dropdown_set_options_translation_tag(ui_language, "language_choices");

        the_root = settings_detail_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

