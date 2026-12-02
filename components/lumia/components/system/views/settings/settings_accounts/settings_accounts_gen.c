/**
 * @file settings_accounts_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_accounts_gen.h"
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

lv_obj_t * settings_accounts_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * settings_detail_0 = settings_detail_create(parent);
        lv_obj_set_name_static(settings_detail_0, "settings_accounts_#");

        lv_obj_t * wp_title_0 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_0, "Device profile");

        lv_obj_t * wp_textarea_0 = wp_textarea_create(settings_detail_0);
        lv_textarea_set_placeholder_text(wp_textarea_0, "Device name");
        lv_textarea_set_text(wp_textarea_0, "Tab5");
        lv_textarea_set_one_line(wp_textarea_0, true);

        lv_obj_t * wp_button_0 = wp_button_create(settings_detail_0, "Save name", "none");
        lv_obj_set_width(wp_button_0, 160);

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_1 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_1, "Sign-in and sync");

        lv_obj_t * wp_button_1 = wp_button_create(settings_detail_0, "Add account", "none");
        lv_obj_set_width(wp_button_1, 180);

        wp_switch_create(settings_detail_0, "Sync automatically", &sb_preview_automatic_sync);

        the_root = settings_detail_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

