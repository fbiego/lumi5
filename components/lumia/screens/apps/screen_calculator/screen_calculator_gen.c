/**
 * @file screen_calculator_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_calculator_gen.h"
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

lv_obj_t * screen_calculator_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_calculator_#");
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_page_plain_0 = app_page_plain_create(lv_obj_0);
        lv_obj_t * app_page_plain_0_body = app_page_plain_get_body(app_page_plain_0);
        if (app_page_plain_0_body) {
        lv_obj_t * app_panel_0 = app_panel_create(app_page_plain_0_body);
        lv_obj_t * wp_text_0 = wp_text_create(app_panel_0);
        lv_label_set_translation_tag(wp_text_0, "standard");

        lv_obj_t * wp_title_0 = wp_title_create(app_panel_0);
        lv_label_set_text(wp_title_0, "0");
        lv_obj_set_style_text_align(wp_title_0, LV_TEXT_ALIGN_RIGHT, 0);
        lv_obj_set_style_text_font(wp_title_0, font_inter_120, 0);

        lv_obj_t * app_keypad_0 = app_keypad_create(app_panel_0);
        lv_obj_set_height(app_keypad_0, 290);
        static const char *app_keypad_0_map_0[] = {"%", "CE", "C", "/", "\\n", "7", "8", "9", "*", "\\n", "4", "5", "6", "-", "\\n", "1", "2", "3", "+", "\\n", "+/-", "0", ".", "=", NULL};
        lv_buttonmatrix_set_map(app_keypad_0, app_keypad_0_map_0);

        lv_obj_t * app_panel_1 = app_panel_create(app_page_plain_0_body);
        lv_obj_t * wp_title_1 = wp_title_create(app_panel_1);
        lv_label_set_translation_tag(wp_title_1, "history");

        lv_obj_t * wp_text_1 = wp_text_create(app_panel_1);
        lv_label_set_translation_tag(wp_text_1, "no_calculations");

        lv_obj_t * wp_button_0 = wp_button_create(app_panel_1, "clear_history", "none");
        lv_obj_set_width(wp_button_0, lv_pct(100));
        } else {
        LV_LOG_WARN("`body` slot of `app_page_plain_0` doesn't exist");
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

