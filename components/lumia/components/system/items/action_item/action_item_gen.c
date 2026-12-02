/**
 * @file action_item_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "action_item_gen.h"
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

lv_obj_t * action_item_create(lv_obj_t * parent, const void * icon, const char * text)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_landscape;
    static lv_style_t style_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_landscape);
        lv_style_init(&style_pressed);

        lv_style_set_width(&style_base, 160);
        lv_style_set_height(&style_base, 100);
        lv_style_set_bg_opa(&style_base, 255);
        lv_style_set_bg_color(&style_base, lv_color_hex(0x727272));
        lv_style_set_text_color(&style_base, lv_color_hex(0xffffff));
        lv_style_set_text_font(&style_base, font_inter_24);
        lv_style_set_pad_all(&style_base, 10);
        lv_style_set_width(&style_landscape, 142);
        lv_style_set_height(&style_landscape, 90);
        lv_style_set_pad_all(&style_landscape, 8);
        lv_style_set_bg_color(&style_pressed, lv_color_hex(0xb0b0b0));
        lv_style_set_bg_opa(&style_pressed, 150);
        lv_style_set_translate_x(&style_pressed, 1);
        lv_style_set_translate_y(&style_pressed, 1);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "action_item_#");
        lv_obj_set_flag(container_0, LV_OBJ_FLAG_CHECKABLE, true);

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_bind_style(container_0, &style_landscape, 0, &sb_system_orientation, 1);
        lv_obj_bind_style_prop(container_0, LV_STYLE_BG_COLOR, LV_STATE_CHECKED, &sb_system_theme_color);
        lv_obj_t * a1_image_0 = a1_image_create(container_0);
        lv_image_set_src(a1_image_0, icon);

        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_label_set_text(lv_label_0, text);
        lv_obj_set_width(lv_label_0, lv_pct(100));
        lv_label_set_long_mode(lv_label_0, LV_LABEL_LONG_MODE_CLIP);
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_LEFT);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

