/**
 * @file wp_bar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_bar_gen.h"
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

lv_obj_t * wp_bar_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_indicator;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_indicator);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, 24);
        lv_style_set_bg_color(&style_base, lv_color_hex(0x818181));
        lv_style_set_radius(&style_base, 2);
        lv_style_set_radius(&style_indicator, 2);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_bar_0 = lv_bar_create(parent);
        lv_obj_set_name_static(lv_bar_0, "wp_bar_#");
        lv_bar_set_value(lv_bar_0, 50, false);

        lv_obj_add_style(lv_bar_0, &style_base, 0);
        lv_obj_add_style(lv_bar_0, &style_indicator, LV_PART_INDICATOR);
        lv_obj_bind_style_prop(lv_bar_0, LV_STYLE_BG_COLOR, LV_PART_INDICATOR, &sb_system_theme_color);

        the_root = lv_bar_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

