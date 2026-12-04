/**
 * @file wp_dialog_clock_city_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_dialog_clock_city_gen.h"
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

lv_obj_t * wp_dialog_clock_city_create(lv_obj_t * parent, const char * title, const char * text, const char * confirm_text, const char * cancel_text)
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
        lv_obj_set_name_static(column_0, "wp_dialog_clock_city_#");
        lv_obj_set_align(column_0, LV_ALIGN_CENTER);

        lv_obj_bind_style(column_0, &style_base_grey, 0, sb_system_theme, 0);
        lv_obj_bind_style(column_0, &style_base_dark, 0, sb_system_theme, 1);
        lv_obj_add_style(column_0, &style_base, 0);
        lv_obj_bind_style_prop(column_0, LV_STYLE_BORDER_COLOR, 0, sb_system_theme_color);
        lv_obj_t * wp_title_0 = wp_title_create(column_0);
        lv_obj_set_width(wp_title_0, lv_pct(100));
        lv_obj_set_style_text_align(wp_title_0, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_text(wp_title_0, title);

        lv_obj_t * wp_text_0 = wp_text_create(column_0);
        lv_label_set_text(wp_text_0, text);

        lv_obj_t * wp_textarea_0 = wp_textarea_create(column_0);
        lv_textarea_set_placeholder_text(wp_textarea_0, "City Name");

        lv_obj_t * wp_text_1 = wp_text_create(column_0);
        lv_label_set_text(wp_text_1, "Time Offset");

        lv_obj_t * wp_dropdown_0 = wp_dropdown_create(column_0);
        lv_obj_set_width(wp_dropdown_0, lv_pct(100));
        lv_dropdown_set_options(wp_dropdown_0, "UTC-12:00\nUTC-11:00\nUTC-10:00\nUTC-09:30\nUTC-09:00\nUTC-08:00\nUTC-07:00\nUTC-06:00\nUTC-05:00\nUTC-04:00\nUTC-03:30\nUTC-03:00\nUTC-02:00\nUTC-01:00\nUTC+00:00\nUTC+01:00\nUTC+02:00\nUTC+03:00\nUTC+03:30\nUTC+04:00\nUTC+04:30\nUTC+05:00\nUTC+05:30\nUTC+05:45\nUTC+06:00\nUTC+06:30\nUTC+07:00\nUTC+08:00\nUTC+08:45\nUTC+09:00\nUTC+09:30\nUTC+10:00\nUTC+10:30\nUTC+11:00\nUTC+12:00\nUTC+12:45\nUTC+13:00\nUTC+14:00");

        wp_space_create(column_0);

        lv_obj_t * row_0 = row_create(column_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_t * cancel_button = wp_button_create(row_0, cancel_text, "none");
        lv_obj_set_name(cancel_button, "cancel_button");
        lv_obj_set_flex_grow(cancel_button, 1);
        lv_obj_set_hidden(cancel_button, false);

        lv_obj_t * save_button = wp_button_create(row_0, confirm_text, "none");
        lv_obj_set_name(save_button, "save_button");
        lv_obj_set_width(save_button, lv_pct(50));
        lv_obj_set_checked(save_button, true);

        the_root = column_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

