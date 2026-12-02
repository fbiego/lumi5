/**
 * @file wp_dropdown_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_dropdown_gen.h"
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

lv_obj_t * wp_dropdown_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_radius(&style_base, 2);
        lv_style_set_text_font(&style_base, font_inter_24);
        lv_style_set_bg_opa(&style_base, 0);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_dropdown_0 = lv_dropdown_create(parent);
        lv_obj_set_name_static(lv_dropdown_0, "wp_dropdown_#");

        lv_obj_add_style(lv_dropdown_0, &style_base, 0);
        lv_obj_bind_style(lv_dropdown_0, &style_base_light, 0, &sb_system_theme, 0);
        lv_obj_bind_style(lv_dropdown_0, &style_base_dark, 0, &sb_system_theme, 1);
        lv_obj_t * lv_dropdown_list_0 = lv_dropdown_get_list(lv_dropdown_0);
        lv_obj_set_style_bg_opa(lv_dropdown_list_0, 255, 0);
        lv_obj_set_style_bg_color(lv_dropdown_list_0, lv_color_hex(0x656565), 0);
        lv_obj_add_style(lv_dropdown_list_0, &style_base, 0);
        lv_obj_bind_style(lv_dropdown_list_0, &style_base_light, 0, &sb_system_theme, 0);
        lv_obj_bind_style(lv_dropdown_list_0, &style_base_dark, 0, &sb_system_theme, 1);
        lv_obj_bind_style(lv_dropdown_list_0, &style_text_dark, LV_PART_SELECTED | LV_STATE_PRESSED, &sb_system_theme, 1);
        lv_obj_bind_style_prop(lv_dropdown_list_0, LV_STYLE_BG_COLOR, LV_PART_SELECTED, &sb_system_theme_color);
        lv_obj_bind_style_prop(lv_dropdown_list_0, LV_STYLE_BG_COLOR, LV_PART_SELECTED | LV_STATE_CHECKED, &sb_system_theme_color);

        the_root = lv_dropdown_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

