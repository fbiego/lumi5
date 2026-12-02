/**
 * @file settings_devices_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_devices_gen.h"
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

lv_obj_t * settings_devices_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * settings_detail_0 = settings_detail_create(parent);
        lv_obj_set_name_static(settings_detail_0, "settings_devices_#");

        lv_obj_t * wp_title_0 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_0, "USB");

        wp_switch_create(settings_detail_0, "USB host power", &sb_preview_usb_host_power);

        lv_obj_t * wp_text_0 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_0, "USB-A host for peripherals. USB-C for charging and firmware flashing.");

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_1 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_1, "microSD");

        lv_obj_t * row_0 = row_create(settings_detail_0);
        lv_obj_t * wp_button_0 = wp_button_create(row_0, "Mount card", "none");
        lv_obj_set_width(wp_button_0, 180);

        lv_obj_t * wp_button_1 = wp_button_create(row_0, "Eject card", "none");
        lv_obj_set_width(wp_button_1, 180);

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_2 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_2, "Expansion");

        lv_obj_t * wp_text_1 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_1, "RS-485, Port A, and M5-Bus for supported peripherals.");

        lv_obj_t * wp_text_2 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_2, "RS-485 baud rate");

        lv_obj_t * wp_dropdown_0 = wp_dropdown_create(settings_detail_0);
        lv_obj_set_width(wp_dropdown_0, 320);
        lv_dropdown_set_options(wp_dropdown_0, "9600 baud\n19200 baud\n38400 baud\n115200 baud");

        the_root = settings_detail_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

