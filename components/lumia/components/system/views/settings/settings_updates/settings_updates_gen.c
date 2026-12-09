/**
 * @file settings_updates_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_updates_gen.h"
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

lv_obj_t * settings_updates_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * settings_detail_0 = settings_detail_create(parent);
        lv_obj_set_name_static(settings_detail_0, "settings_updates_#");

        lv_obj_t * wp_title_0 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_0, "Over-the-air updates");

        wp_switch_create(settings_detail_0, "Check automatically", sb_preview_automatic_update_checks);

        lv_obj_t * wp_button_0 = wp_button_create(settings_detail_0, "Check for updates", "check_system_update");
        lv_obj_set_width(wp_button_0, 240);

        lv_obj_t * wp_text_0 = wp_text_create(settings_detail_0);
        lv_obj_set_hidden(wp_text_0, true);
        lv_label_set_text(wp_text_0, "Update available.\nv1.2\nAdded system updates");

        lv_obj_t * wp_button_1 = wp_button_create(settings_detail_0, "Update Now", "system_run_update");
        lv_obj_set_hidden(wp_button_1, true);
        lv_obj_set_width(wp_button_1, 240);

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_1 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_1, "System Recovery");

        lv_obj_t * wp_text_1 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_1, "Install a firmware update from MicroSD card using the System recovery. Reboot to recovery then select the update.");

        lv_obj_t * wp_button_2 = wp_button_create(settings_detail_0, "Reboot to recovery", "system_recovery");
        lv_obj_set_width(wp_button_2, 300);

        the_root = settings_detail_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

