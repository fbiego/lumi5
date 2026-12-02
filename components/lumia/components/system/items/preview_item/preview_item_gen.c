/**
 * @file preview_item_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "preview_item_gen.h"
#include "../../../../lumia.h"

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

lv_obj_t * preview_item_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_image_border;
    static lv_style_t style_image_clicked;
    static lv_style_t style_checked;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_image_border);
        lv_style_init(&style_image_clicked);
        lv_style_init(&style_checked);

        lv_style_set_border_color(&style_image_border, lv_color_hex3(0x555));
        lv_style_set_border_width(&style_image_border, 2);
        lv_style_set_border_opa(&style_image_border, 255);
        lv_style_set_bg_opa(&style_image_border, 255);
        lv_style_set_bg_color(&style_image_clicked, lv_color_hex(0xffffff));
        lv_style_set_bg_opa(&style_image_clicked, 150);
        lv_style_set_image_recolor(&style_image_clicked, lv_color_hex(0xffffff));
        lv_style_set_image_recolor_opa(&style_image_clicked, 100);
        lv_style_set_bg_color(&style_checked, lv_color_hex(0xffffff));
        lv_style_set_bg_opa(&style_checked, 200);
        lv_style_set_image_recolor(&style_checked, lv_color_hex(0xffffff));
        lv_style_set_image_recolor_opa(&style_checked, 50);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_image_0 = lv_image_create(parent);
        lv_obj_set_name_static(lv_image_0, "preview_item_#");
        lv_obj_set_flag(lv_image_0, LV_OBJ_FLAG_CLICKABLE, true);

        lv_obj_add_style(lv_image_0, &style_image_border, 0);
        lv_obj_add_style(lv_image_0, &style_image_clicked, LV_STATE_PRESSED);
        lv_obj_bind_style_prop(lv_image_0, LV_STYLE_BORDER_COLOR, LV_STATE_CHECKED, &sb_system_theme_color);

        the_root = lv_image_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

