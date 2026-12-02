/**
 * @file wp_checkbox_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_checkbox_gen.h"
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

lv_obj_t * wp_checkbox_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_text_font(&style_base, font_inter_24);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_checkbox_0 = lv_checkbox_create(parent);
        lv_obj_set_name_static(lv_checkbox_0, "wp_checkbox_#");

        lv_obj_add_style(lv_checkbox_0, &style_base, 0);
        lv_obj_bind_style(lv_checkbox_0, &style_base_light, 0, &sb_system_theme, 0);
        lv_obj_bind_style(lv_checkbox_0, &style_base_dark, 0, &sb_system_theme, 1);
        lv_obj_bind_style_prop(lv_checkbox_0, LV_STYLE_BORDER_COLOR, LV_PART_INDICATOR, &sb_system_theme_color);
        lv_obj_bind_style_prop(lv_checkbox_0, LV_STYLE_BG_COLOR, LV_PART_INDICATOR | LV_STATE_CHECKED, &sb_system_theme_color);

        the_root = lv_checkbox_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

