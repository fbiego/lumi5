/**
 * @file app_keypad_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "app_keypad_gen.h"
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

lv_obj_t * app_keypad_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_keypad;
    static lv_style_t style_key;
    static lv_style_t style_key_light;
    static lv_style_t style_key_dark;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_keypad);
        lv_style_init(&style_key);
        lv_style_init(&style_key_light);
        lv_style_init(&style_key_dark);

        lv_style_set_width(&style_keypad, lv_pct(100));
        lv_style_set_height(&style_keypad, 260);
        lv_style_set_bg_opa(&style_keypad, 0);
        lv_style_set_border_width(&style_keypad, 0);
        lv_style_set_pad_all(&style_keypad, 0);
        lv_style_set_pad_row(&style_keypad, 6);
        lv_style_set_pad_column(&style_keypad, 6);
        lv_style_set_text_font(&style_keypad, font_inter_36);
        lv_style_set_radius(&style_key, 0);
        lv_style_set_border_width(&style_key, 0);
        lv_style_set_bg_opa(&style_key, 255);
        lv_style_set_bg_color(&style_key_light, lv_color_hex(0xe3e3e3));
        lv_style_set_text_color(&style_key_light, lv_color_hex(0x000000));
        lv_style_set_bg_color(&style_key_dark, lv_color_hex(0x303030));
        lv_style_set_text_color(&style_key_dark, lv_color_hex(0xffffff));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_buttonmatrix_0 = lv_buttonmatrix_create(parent);
        lv_obj_set_name_static(lv_buttonmatrix_0, "app_keypad_#");
        static const char *lv_buttonmatrix_0_map_0[] = {"1", "2", "3", "\\n", "4", "5", "6", NULL};
        lv_buttonmatrix_set_map(lv_buttonmatrix_0, lv_buttonmatrix_0_map_0);

        lv_obj_add_style(lv_buttonmatrix_0, &style_keypad, 0);
        lv_obj_add_style(lv_buttonmatrix_0, &style_key, LV_PART_ITEMS);
        lv_obj_bind_style(lv_buttonmatrix_0, &style_key_light, LV_PART_ITEMS, &sb_system_theme, 0);
        lv_obj_bind_style(lv_buttonmatrix_0, &style_key_dark, LV_PART_ITEMS, &sb_system_theme, 1);
        lv_obj_bind_style_prop(lv_buttonmatrix_0, LV_STYLE_BG_COLOR, LV_PART_ITEMS | LV_STATE_PRESSED, &sb_system_theme_color);

        the_root = lv_buttonmatrix_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

