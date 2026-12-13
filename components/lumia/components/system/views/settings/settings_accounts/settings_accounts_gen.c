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
        lv_label_set_translation_tag(wp_title_0, "device_profile");

        lv_obj_t * wp_textarea_0 = wp_textarea_create(settings_detail_0);
        lv_textarea_set_placeholder_text(wp_textarea_0, "Device name");
        lv_textarea_set_text(wp_textarea_0, "Tab5");
        lv_textarea_set_one_line(wp_textarea_0, true);

        lv_obj_t * wp_button_0 = wp_button_create(settings_detail_0, "save_name", "none");
        lv_obj_set_width(wp_button_0, 160);

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_1 = wp_title_create(settings_detail_0);
        lv_label_set_translation_tag(wp_title_1, "sign_in");

        lv_obj_t * wp_text_0 = wp_text_create(settings_detail_0);
        lv_label_set_translation_tag(wp_text_0, "device_lock");

        lv_obj_t * screen_lock_toggle = wp_switch_create(settings_detail_0, "enable_screen_lock", sb_placeholder_int);
        lv_obj_set_name(screen_lock_toggle, "screen_lock_toggle");

        the_root = settings_detail_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

