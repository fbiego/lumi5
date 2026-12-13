/**
 * @file screen_stopwatch_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_stopwatch_gen.h"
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

lv_obj_t * screen_stopwatch_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_stopwatch_#");
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_page_0 = app_page_create(lv_obj_0, icon_app_stopwatch, "stopwatch");
        lv_obj_t * app_page_0_body = app_page_get_body(app_page_0);
        if (app_page_0_body) {
        lv_obj_t * app_panel_0 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_0 = wp_title_create(app_panel_0);
        lv_label_set_translation_tag(wp_title_0, "elapsed_time");

        lv_obj_t * row_0 = row_create(app_panel_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_set_style_flex_cross_place(row_0, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_style_pad_column(row_0, 4, 0);
        lv_obj_t * wp_title_1 = wp_title_create(row_0);
        lv_obj_set_width(wp_title_1, LV_SIZE_CONTENT);
        lv_label_set_text(wp_title_1, "00:00");
        lv_obj_set_style_text_font(wp_title_1, font_inter_120, 0);

        lv_obj_t * wp_title_2 = wp_title_create(row_0);
        lv_obj_set_width(wp_title_2, LV_SIZE_CONTENT);
        lv_label_set_text(wp_title_2, ".00");

        lv_obj_t * row_1 = row_create(app_panel_0);
        lv_obj_set_width(row_1, lv_pct(100));
        lv_obj_t * wp_button_0 = wp_button_create(row_1, "start", "none");
        lv_obj_set_style_flex_grow(wp_button_0, 2, 0);

        lv_obj_t * wp_button_1 = wp_button_create(row_1, "lap", "none");
        lv_obj_set_style_flex_grow(wp_button_1, 1, 0);

        lv_obj_t * wp_button_2 = wp_button_create(row_1, "reset", "none");
        lv_obj_set_style_flex_grow(wp_button_2, 1, 0);

        lv_obj_t * app_panel_1 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_3 = wp_title_create(app_panel_1);
        lv_label_set_translation_tag(wp_title_3, "laps");

        lv_obj_t * row_2 = row_create(app_panel_1);
        lv_obj_set_width(row_2, lv_pct(100));
        lv_obj_t * wp_text_0 = wp_text_create(row_2);
        lv_label_set_translation_tag(wp_text_0, "lap");
        lv_obj_set_style_flex_grow(wp_text_0, 1, 0);

        lv_obj_t * wp_text_1 = wp_text_create(row_2);
        lv_label_set_translation_tag(wp_text_1, "split");
        lv_obj_set_style_flex_grow(wp_text_1, 1, 0);

        lv_obj_t * wp_text_2 = wp_text_create(row_2);
        lv_label_set_translation_tag(wp_text_2, "total");
        lv_obj_set_style_flex_grow(wp_text_2, 1, 0);

        lv_obj_t * wp_text_3 = wp_text_create(app_panel_1);
        lv_label_set_translation_tag(wp_text_3, "no_laps");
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

