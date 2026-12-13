/**
 * @file settings_apps_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_apps_gen.h"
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

static void settings_apps_wp_text_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * settings_apps_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * settings_detail_0 = settings_detail_create(parent);
        lv_obj_set_name_static(settings_detail_0, "settings_apps_#");

        lv_obj_t * wp_title_0 = wp_title_create(settings_detail_0);
        lv_label_set_translation_tag(wp_title_0, "built_in_apps");

        lv_obj_t * wp_textarea_0 = wp_textarea_create(settings_detail_0);
        lv_textarea_set_placeholder_text(wp_textarea_0, "Search apps");
        lv_textarea_set_one_line(wp_textarea_0, true);

        wp_switch_create(settings_detail_0, "show_system_apps", sb_preview_show_system_apps);

        lv_obj_t * wp_text_0 = wp_text_create(settings_detail_0);
        lv_label_set_translation_tag(wp_text_0, "settings");
        lv_subject_add_observer_obj(sb_preview_show_system_apps, settings_apps_wp_text_0_hidden_binding_cb, wp_text_0, NULL);

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_1 = wp_title_create(settings_detail_0);
        lv_label_set_translation_tag(wp_title_1, "app_management");

        lv_obj_t * wp_dropdown_0 = wp_dropdown_create(settings_detail_0);
        lv_obj_set_width(wp_dropdown_0, 320);
        lv_dropdown_set_options_translation_tag(wp_dropdown_0, "app_choices");

        lv_obj_t * row_0 = row_create(settings_detail_0);
        lv_obj_t * wp_button_0 = wp_button_create(row_0, "app_details", "none");
        lv_obj_set_width(wp_button_0, 180);

        lv_obj_t * wp_button_1 = wp_button_create(row_0, "permissions", "none");
        lv_obj_set_width(wp_button_1, 200);

        the_root = settings_detail_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void settings_apps_wp_text_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_preview_show_system_apps) == 0);
}

