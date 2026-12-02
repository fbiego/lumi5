/**
 * @file screen_radio_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_radio_gen.h"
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

lv_obj_t * screen_radio_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_radio_#");
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_page_0 = app_page_create(lv_obj_0, icon_app_radio, "Radio");
        lv_obj_t * app_page_0_body = app_page_get_body(app_page_0);
        if (app_page_0_body) {
        lv_obj_t * app_panel_0 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_0 = wp_title_create(app_panel_0);
        lv_label_set_text(wp_title_0, "FM tuner");

        lv_obj_t * row_0 = row_create(app_panel_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_set_style_flex_cross_place(row_0, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_style_pad_column(row_0, 4, 0);
        lv_obj_t * wp_title_1 = wp_title_create(row_0);
        lv_obj_set_width(wp_title_1, LV_SIZE_CONTENT);
        lv_label_set_text(wp_title_1, "101");
        lv_obj_set_style_text_font(wp_title_1, font_inter_120, 0);

        lv_obj_t * wp_title_2 = wp_title_create(row_0);
        lv_obj_set_width(wp_title_2, LV_SIZE_CONTENT);
        lv_label_set_text(wp_title_2, ".1");

        lv_obj_t * wp_text_0 = wp_text_create(app_panel_0);
        lv_label_set_text(wp_text_0, "MHz  /  Example frequency");

        lv_obj_t * lv_slider_0 = lv_slider_create(app_panel_0);
        lv_slider_set_min_value(lv_slider_0, 875);
        lv_slider_set_max_value(lv_slider_0, 1080);
        lv_slider_set_value(lv_slider_0, 1011, false);
        lv_obj_set_width(lv_slider_0, lv_pct(100));
        lv_obj_set_height(lv_slider_0, 16);

        lv_obj_t * row_1 = row_create(app_panel_0);
        lv_obj_set_width(row_1, lv_pct(100));
        lv_obj_t * wp_button_0 = wp_button_create(row_1, "Seek down", "none");
        lv_obj_set_style_flex_grow(wp_button_0, 1, 0);

        lv_obj_t * wp_button_1 = wp_button_create(row_1, "Seek up", "none");
        lv_obj_set_style_flex_grow(wp_button_1, 1, 0);

        lv_obj_t * app_panel_1 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_3 = wp_title_create(app_panel_1);
        lv_label_set_text(wp_title_3, "Presets");

        app_preview_row_create(app_panel_1, "88.5 MHz", "Preset 1");

        app_preview_row_create(app_panel_1, "101.1 MHz", "Preset 2");

        lv_obj_t * wp_button_2 = wp_button_create(app_panel_1, "Save preset", "none");
        lv_obj_set_width(wp_button_2, lv_pct(100));

        lv_obj_t * wp_text_1 = wp_text_create(app_panel_1);
        lv_label_set_text(wp_text_1, "FM tuning requires an external receiver.");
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

