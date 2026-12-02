/**
 * @file wp_dialog_text_input_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_dialog_text_input_gen.h"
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

lv_obj_t * wp_dialog_text_input_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_width(&style_base, 500);
        lv_style_set_bg_opa(&style_base, 255);
        lv_style_set_pad_all(&style_base, 24);
        lv_style_set_border_width(&style_base, 2);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * column_0 = column_create(parent);
        lv_obj_set_name_static(column_0, "wp_dialog_text_input_#");
        lv_obj_set_align(column_0, LV_ALIGN_CENTER);

        lv_obj_bind_style(column_0, &style_base_grey, 0, &sb_system_theme, 0);
        lv_obj_bind_style(column_0, &style_base_dark, 0, &sb_system_theme, 1);
        lv_obj_add_style(column_0, &style_base, 0);
        lv_obj_bind_style_prop(column_0, LV_STYLE_BORDER_COLOR, 0, &sb_system_theme_color);
        lv_obj_t * wp_title_0 = wp_title_create(column_0);
        lv_obj_set_width(wp_title_0, lv_pct(100));
        lv_obj_set_style_text_align(wp_title_0, LV_TEXT_ALIGN_CENTER, 0);

        wp_text_create(column_0);

        wp_textarea_create(column_0);

        lv_obj_t * row_0 = row_create(column_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_t * wp_button_0 = wp_button_create(row_0, "Cancel");
        lv_obj_set_flex_grow(wp_button_0, 1);

        lv_obj_t * wp_button_1 = wp_button_create(row_0, "Save");
        lv_obj_set_flex_grow(wp_button_1, 1);
        lv_obj_set_state(wp_button_1, LV_STATE_CHECKED, true);

        the_root = column_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

