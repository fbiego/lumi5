/**
 * @file settings_detail_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_detail_gen.h"
#include "../../../../../lumia.h"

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

lv_obj_t * settings_detail_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_detail;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_detail);

        lv_style_set_width(&style_detail, lv_pct(100));
        lv_style_set_height(&style_detail, lv_pct(100));
        lv_style_set_layout(&style_detail, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_detail, LV_FLEX_FLOW_COLUMN);
        lv_style_set_flex_grow(&style_detail, 1);
        lv_style_set_pad_hor(&style_detail, 36);
        lv_style_set_pad_top(&style_detail, 100);
        lv_style_set_pad_bottom(&style_detail, 124);
        lv_style_set_pad_row(&style_detail, 24);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "settings_detail_#");

        lv_obj_add_style(container_0, &style_detail, 0);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

