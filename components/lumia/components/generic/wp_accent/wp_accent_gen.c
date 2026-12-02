/**
 * @file wp_accent_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_accent_gen.h"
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

lv_obj_t * wp_accent_create(lv_obj_t * parent, lv_color_t color, const char * text)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_pressed);

        lv_style_set_width(&style_base, 120);
        lv_style_set_height(&style_base, 120);
        lv_style_set_bg_opa(&style_base, 255);
        lv_style_set_text_color(&style_base, lv_color_hex(0xffffff));
        lv_style_set_text_font(&style_base, font_inter_24);
        lv_style_set_pad_all(&style_base, 8);
        lv_style_set_bg_opa(&style_pressed, 150);
        lv_style_set_transform_scale_x(&style_pressed, 260);
        lv_style_set_transform_scale_y(&style_pressed, 260);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "wp_accent_#");
        lv_obj_set_style_bg_color(container_0, color, 0);

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_obj_set_width(lv_label_0, lv_pct(100));
        lv_label_set_text(lv_label_0, text);
        lv_label_set_long_mode(lv_label_0, LV_LABEL_LONG_MODE_CLIP);
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_LEFT);

        lv_obj_add_event_cb(container_0, theme_color_event_cb, LV_EVENT_CLICKED, NULL);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

