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
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_page_0 = app_page_create(lv_obj_0, icon_app_radio, "internet_radio");
        lv_obj_t * app_page_0_body = app_page_get_body(app_page_0);
        if (app_page_0_body) {
        lv_obj_t * app_panel_0 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_0 = wp_title_create(app_panel_0);
        lv_label_set_text(wp_title_0, "Kiss FM");

        lv_obj_t * wp_text_0 = wp_text_create(app_panel_0);
        lv_label_set_translation_tag(wp_text_0, "volume");

        wp_slider_create(app_panel_0, 0, 100, sb_media_volume);

        lv_obj_t * row_0 = row_create(app_panel_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_t * wp_button_0 = wp_button_create(row_0, "play", "none");
        lv_obj_set_style_flex_grow(wp_button_0, 1, 0);

        lv_obj_t * wp_button_1 = wp_button_create(row_0, "stop", "none");
        lv_obj_set_style_flex_grow(wp_button_1, 1, 0);

        lv_obj_t * app_panel_1 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_1 = wp_title_create(app_panel_1);
        lv_label_set_translation_tag(wp_title_1, "saved_stations");

        app_preview_row_create(app_panel_1, "Classic 105", "https://classic105-atunwadigital.streamguys1.com/classic105");

        app_preview_row_create(app_panel_1, "Kiss FM", "https://atunwadigital.streamguys1.com/kiss100fm");

        app_preview_row_create(app_panel_1, "NRG Radio", "https://uksouth.streaming.broadcast.radio/nrg");

        lv_obj_t * wp_button_2 = wp_button_create(app_panel_1, "add_stream_link", "none");
        lv_obj_set_width(wp_button_2, lv_pct(100));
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

