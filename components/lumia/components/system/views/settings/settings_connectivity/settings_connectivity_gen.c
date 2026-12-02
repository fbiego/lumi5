/**
 * @file settings_connectivity_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_connectivity_gen.h"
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

lv_obj_t * settings_connectivity_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * settings_detail_0 = settings_detail_create(parent);
        lv_obj_set_name_static(settings_detail_0, "settings_connectivity_#");

        lv_obj_t * wp_title_0 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_0, "Wi-Fi");

        wp_switch_create(settings_detail_0, "Enable", &sb_preview_wifi_enabled);

        lv_obj_t * wp_text_0 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_0, "2.4 GHz Wi-Fi 6 through the ESP32-C6 wireless module.");

        lv_obj_t * wp_button_0 = wp_button_create(settings_detail_0, "Scan for networks");
        lv_obj_set_width(wp_button_0, 240);

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_1 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_1, "Add a network");

        lv_obj_t * wp_textarea_0 = wp_textarea_create(settings_detail_0);
        lv_textarea_set_placeholder_text(wp_textarea_0, "Network name (SSID)");
        lv_textarea_set_one_line(wp_textarea_0, true);

        lv_obj_t * wp_textarea_1 = wp_textarea_create(settings_detail_0);
        lv_textarea_set_placeholder_text(wp_textarea_1, "Password");
        lv_textarea_set_one_line(wp_textarea_1, true);
        lv_textarea_set_password_mode(wp_textarea_1, true);

        lv_obj_t * wp_button_1 = wp_button_create(settings_detail_0, "Connect");
        lv_obj_set_width(wp_button_1, 160);

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_2 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_2, "Antenna");

        wp_switch_create(settings_detail_0, "External Antenna", &sb_preview_external_antenna);

        lv_obj_t * wp_text_1 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_1, "The Tab5 supports its internal antenna or an external MMCX antenna.");

        the_root = settings_detail_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

