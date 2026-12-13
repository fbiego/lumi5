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
        lv_label_set_translation_tag(wp_title_0, "software");

        lv_obj_t * column_0 = column_create(settings_detail_0);
        lv_obj_set_width(column_0, lv_pct(100));
        lv_obj_set_style_pad_row(column_0, 8, 0);
        lv_obj_t * wp_text_0 = wp_text_create(column_0);
        lv_label_set_text(wp_text_0, "Lumi5");

        lv_obj_t * firmware_version = wp_text_create(column_0);
        lv_obj_set_name(firmware_version, "firmware_version");
        lv_label_set_translation_tag(firmware_version, "preview_firmware_version");

        lv_obj_t * build_version = wp_text_create(column_0);
        lv_obj_set_name(build_version, "build_version");
        lv_label_set_translation_tag(build_version, "preview_build_version");

        lv_obj_t * radio_version = wp_text_create(column_0);
        lv_obj_set_name(radio_version, "radio_version");
        lv_label_set_translation_tag(radio_version, "preview_radio_version");

        lv_obj_t * recovery_version = wp_text_create(column_0);
        lv_obj_set_name(recovery_version, "recovery_version");
        lv_label_set_translation_tag(recovery_version, "preview_recovery_version");

        lv_obj_t * wp_text_1 = wp_text_create(column_0);
        lv_label_set_translation_tag(wp_text_1, "preview_lumia_version");

        lv_obj_t * wp_text_2 = wp_text_create(column_0);
        lv_label_set_translation_tag(wp_text_2, "preview_lvgl_version");

        lv_obj_t * lv_image_0 = lv_image_create(settings_detail_0);
        lv_image_set_src(lv_image_0, img_lvgl_logo_white);

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_1 = wp_title_create(settings_detail_0);
        lv_label_set_translation_tag(wp_title_1, "device");

        lv_obj_t * column_1 = column_create(settings_detail_0);
        lv_obj_set_width(column_1, lv_pct(100));
        lv_obj_set_style_pad_row(column_1, 8, 0);
        lv_obj_t * wp_text_3 = wp_text_create(column_1);
        lv_label_set_text(wp_text_3, "M5Stack Tab5");

        lv_obj_t * wp_text_4 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_4, "esp32_p4_specs");

        lv_obj_t * wp_text_5 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_5, "flash_psram_specs");

        lv_obj_t * wp_text_6 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_6, "esp32_c6_specs");

        lv_obj_t * wp_text_7 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_7, "antenna_specs");

        lv_obj_t * wp_text_8 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_8, "display_specs");

        lv_obj_t * wp_text_9 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_9, "camera_specs");

        lv_obj_t * wp_text_10 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_10, "rs485_specs");

        lv_obj_t * wp_text_11 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_11, "audio_codec_specs");

        lv_obj_t * wp_text_12 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_12, "microphone_specs");

        lv_obj_t * wp_text_13 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_13, "speaker_specs");

        lv_obj_t * wp_text_14 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_14, "imu_specs");

        lv_obj_t * wp_text_15 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_15, "rtc_specs");

        lv_obj_t * lv_image_1 = lv_image_create(column_1);
        lv_image_set_src(lv_image_1, img_m5stack_128);

        wp_space_create(settings_detail_0);

        lv_obj_t * row_0 = row_create(settings_detail_0);
        lv_obj_t * wp_button_0 = wp_button_create(row_0, "restart", "system_restart");
        lv_obj_set_width(wp_button_0, 200);

        lv_obj_t * wp_button_1 = wp_button_create(row_0, "shutdown", "system_shutdown");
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

