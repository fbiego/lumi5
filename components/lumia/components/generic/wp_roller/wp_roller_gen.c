/**
 * @file wp_roller_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_roller_gen.h"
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

lv_obj_t * wp_roller_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_height(&style_base, 200);
        lv_style_set_bg_opa(&style_base, 0);
        lv_style_set_radius(&style_base, 2);
        lv_style_set_text_color(&style_base, lv_color_hex(0xdedede));
        lv_style_set_text_font(&style_base, font_inter_36);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_roller_0 = lv_roller_create(parent);
        lv_obj_set_name_static(lv_roller_0, "wp_roller_#");

        lv_obj_add_style(lv_roller_0, &style_base, 0);
        lv_obj_bind_style_prop(lv_roller_0, LV_STYLE_BG_COLOR, LV_PART_SELECTED, &sb_system_theme_color);

        the_root = lv_roller_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

