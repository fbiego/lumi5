/**
 * @file screen_recorder_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_recorder_gen.h"
#include "../../../lumia.h"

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

lv_obj_t * screen_recorder_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_recorder_#");
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_page_0 = app_page_create(lv_obj_0, icon_app_recorder, "recorder");
        lv_obj_t * app_page_0_body = app_page_get_body(app_page_0);
        if (app_page_0_body) {
        lv_obj_t * app_panel_0 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_0 = wp_title_create(app_panel_0);
        lv_label_set_translation_tag(wp_title_0, "record_audio");

        lv_obj_t * wp_title_1 = wp_title_create(app_panel_0);
        lv_label_set_text(wp_title_1, "00:00");
        lv_obj_set_style_text_font(wp_title_1, font_inter_120, 0);

        lv_obj_t * wp_text_0 = wp_text_create(app_panel_0);
        lv_label_set_translation_tag(wp_text_0, "microphone_input");

        lv_obj_t * wp_bar_0 = wp_bar_create(app_panel_0);
        lv_bar_set_value(wp_bar_0, 0, false);

        lv_obj_t * row_0 = row_create(app_panel_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_t * wp_button_0 = wp_button_create(row_0, "record", "none");
        lv_obj_set_style_flex_grow(wp_button_0, 2, 0);

        lv_obj_t * wp_button_1 = wp_button_create(row_0, "pause", "none");
        lv_obj_set_style_flex_grow(wp_button_1, 1, 0);

        lv_obj_t * wp_button_2 = wp_button_create(row_0, "stop", "none");
        lv_obj_set_style_flex_grow(wp_button_2, 1, 0);

        lv_obj_t * app_panel_1 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_2 = wp_title_create(app_panel_1);
        lv_label_set_translation_tag(wp_title_2, "recordings");

        lv_obj_t * wp_text_1 = wp_text_create(app_panel_1);
        lv_label_set_translation_tag(wp_text_1, "no_recordings");

        lv_obj_t * wp_dropdown_0 = wp_dropdown_create(app_panel_1);
        lv_dropdown_set_options_translation_tag(wp_dropdown_0, "record_locations");

        lv_obj_t * wp_dropdown_1 = wp_dropdown_create(app_panel_1);
        lv_dropdown_set_options_translation_tag(wp_dropdown_1, "record_formats");
        } else {
        LV_LOG_WARN("`body` slot of `app_page_0` doesn't exist");
        }

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

