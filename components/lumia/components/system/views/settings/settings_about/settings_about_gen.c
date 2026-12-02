/**
 * @file settings_about_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_about_gen.h"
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

lv_obj_t * settings_about_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * settings_detail_0 = settings_detail_create(parent);
        lv_obj_set_name_static(settings_detail_0, "settings_about_#");

        lv_obj_t * wp_title_0 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_0, "Device");

        lv_obj_t * wp_text_0 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_0, "M5Stack Tab5");

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_1 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_1, "Processor");

        lv_obj_t * wp_text_1 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_1, "ESP32-P4 main processor and ESP32-C6 wireless module");

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_2 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_2, "Memory");

        lv_obj_t * wp_text_2 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_2, "16 MB flash and 32 MB PSRAM");

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_3 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_3, "Display");

        lv_obj_t * wp_text_3 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_3, "5-inch IPS touchscreen, 1280 x 720");

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_4 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_4, "Software");

        lv_obj_t * wp_text_4 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_4, "Lumia UI on LVGL and ESP-IDF");

        wp_space_create(settings_detail_0);

        lv_obj_t * row_0 = row_create(settings_detail_0);
        lv_obj_t * wp_button_0 = wp_button_create(row_0, "Restart");
        lv_obj_set_width(wp_button_0, 200);

        lv_obj_t * wp_button_1 = wp_button_create(row_0, "Shutdown");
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

