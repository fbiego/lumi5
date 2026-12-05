/**
 * @file image_button_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "image_button_gen.h"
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

lv_obj_t * image_button_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_icon;
    static lv_style_t style_icon_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_icon);
        lv_style_init(&style_icon_pressed);

        lv_style_set_width(&style_icon, 200);
        lv_style_set_height(&style_icon, 70);
        lv_style_set_radius(&style_icon, 5);
        lv_style_set_bg_color(&style_icon_pressed, lv_color_hex(0xffffff));
        lv_style_set_bg_opa(&style_icon_pressed, 0);
        lv_style_set_image_recolor(&style_icon_pressed, lv_color_hex(0xa0a0a0));
        lv_style_set_image_recolor_opa(&style_icon_pressed, 200);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * themed_image_0 = themed_image_create(parent);
        lv_obj_set_name_static(themed_image_0, "image_button_#");
        lv_obj_set_clickable(themed_image_0, true);

        lv_obj_add_style(themed_image_0, &style_icon, 0);
        lv_obj_add_style(themed_image_0, &style_icon_pressed, LV_STATE_PRESSED);

        the_root = themed_image_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

