/**
 * @file app_preview_row_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "app_preview_row_gen.h"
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

lv_obj_t * app_preview_row_create(lv_obj_t * parent, const char * title, const char * detail)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_row;
    static lv_style_t style_row_light;
    static lv_style_t style_row_dark;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_row);
        lv_style_init(&style_row_light);
        lv_style_init(&style_row_dark);

        lv_style_set_width(&style_row, lv_pct(100));
        lv_style_set_height(&style_row, LV_SIZE_CONTENT);
        lv_style_set_layout(&style_row, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_row, LV_FLEX_FLOW_COLUMN);
        lv_style_set_pad_all(&style_row, 16);
        lv_style_set_pad_row(&style_row, 6);
        lv_style_set_bg_opa(&style_row, 255);
        lv_style_set_bg_color(&style_row_light, lv_color_hex(0xeeeeee));
        lv_style_set_bg_color(&style_row_dark, lv_color_hex(0x242424));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "app_preview_row_#");
        lv_obj_set_flag(container_0, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(container_0, LV_OBJ_FLAG_CLICKABLE, false);

        lv_obj_add_style(container_0, &style_row, 0);
        lv_obj_bind_style(container_0, &style_row_light, 0, &sb_system_theme, 0);
        lv_obj_bind_style(container_0, &style_row_dark, 0, &sb_system_theme, 1);
        lv_obj_t * wp_title_0 = wp_title_create(container_0);
        lv_label_set_text(wp_title_0, title);

        lv_obj_t * wp_text_0 = wp_text_create(container_0);
        lv_label_set_text(wp_text_0, detail);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

