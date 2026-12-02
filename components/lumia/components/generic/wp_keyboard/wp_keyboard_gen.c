/**
 * @file wp_keyboard_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_keyboard_gen.h"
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

lv_obj_t * wp_keyboard_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_keyboard;
    static lv_style_t style_keys_light;
    static lv_style_t style_keys_light_checked;
    static lv_style_t style_keys_dark;
    static lv_style_t style_keys_dark_checked;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_keyboard);
        lv_style_init(&style_keys_light);
        lv_style_init(&style_keys_light_checked);
        lv_style_init(&style_keys_dark);
        lv_style_init(&style_keys_dark_checked);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, LV_SIZE_CONTENT);
        lv_style_set_align(&style_base, LV_ALIGN_BOTTOM_MID);
        lv_style_set_height(&style_keyboard, 360);
        lv_style_set_bg_color(&style_keys_light, lv_color_hex(0xcfcfcf));
        lv_style_set_radius(&style_keys_light, 0);
        lv_style_set_text_color(&style_keys_light, lv_color_hex(0x000000));
        lv_style_set_text_font(&style_keys_light, font_inter_36);
        lv_style_set_bg_color(&style_keys_light_checked, lv_color_hex(0xa0a0a0));
        lv_style_set_text_color(&style_keys_light_checked, lv_color_hex(0x000000));
        lv_style_set_bg_color(&style_keys_dark, lv_color_hex(0x464646));
        lv_style_set_radius(&style_keys_dark, 0);
        lv_style_set_text_color(&style_keys_dark, lv_color_hex(0xffffff));
        lv_style_set_text_font(&style_keys_dark, font_inter_36);
        lv_style_set_bg_color(&style_keys_dark_checked, lv_color_hex(0x2a2a2a));
        lv_style_set_text_color(&style_keys_dark_checked, lv_color_hex(0xffffff));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "wp_keyboard_#");
        lv_obj_set_flag(container_0, LV_OBJ_FLAG_CLICKABLE, false);

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_bind_style(container_0, &style_portrait_bottom_pad, 0, &sb_system_pad_bottom, 1);
        lv_obj_bind_style(container_0, &style_landscape_right_pad, 0, &sb_system_pad_right, 1);
        lv_obj_t * lv_keyboard_0 = lv_keyboard_create(container_0);
        lv_obj_add_style(lv_keyboard_0, &style_keyboard, 0);
        lv_obj_bind_style(lv_keyboard_0, &style_base_light, 0, &sb_system_theme, 0);
        lv_obj_bind_style(lv_keyboard_0, &style_base_dark, 0, &sb_system_theme, 1);
        lv_obj_add_style(lv_keyboard_0, &style_keys_light, LV_PART_ITEMS);
        lv_obj_add_style(lv_keyboard_0, &style_keys_light_checked, LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_bind_style(lv_keyboard_0, &style_keys_dark, LV_PART_ITEMS, &sb_system_theme, 1);
        lv_obj_bind_style(lv_keyboard_0, &style_keys_dark_checked, LV_PART_ITEMS | LV_STATE_CHECKED, &sb_system_theme, 1);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

