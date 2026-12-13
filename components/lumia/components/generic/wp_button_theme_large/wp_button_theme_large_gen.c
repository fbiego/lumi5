/**
 * @file wp_button_theme_large_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_button_theme_large_gen.h"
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

static void wp_button_theme_large_row_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wp_button_theme_large_create(lv_obj_t * parent, const char * text)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_bg_opa(&style_base, 255);
        lv_style_set_pad_all(&style_base, 16);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * row_0 = row_create(parent);
        lv_obj_set_name_static(row_0, "wp_button_theme_large_#");
        lv_subject_add_observer_obj(sb_system_theme_color, wp_button_theme_large_row_0_style_bg_color_binding_cb, row_0, NULL);

        lv_obj_add_style(row_0, &style_base, 0);
        lv_obj_add_style(row_0, &style_obj_pressed, LV_STATE_PRESSED);
        lv_obj_t * wp_title_0 = wp_title_create(row_0);
        lv_label_set_text(wp_title_0, text);
        lv_label_set_translation_tag(wp_title_0, text);

        the_root = row_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wp_button_theme_large_row_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

