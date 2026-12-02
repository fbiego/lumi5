/**
 * @file screen_settings_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_settings_gen.h"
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

lv_obj_t * screen_settings_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_home_cont;
    static lv_style_t style_home_cont_land;
    static lv_style_t style_sub_cont;
    static lv_style_t style_sub_cont_land;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_home_cont);
        lv_style_init(&style_home_cont_land);
        lv_style_init(&style_sub_cont);
        lv_style_init(&style_sub_cont_land);

        lv_style_set_width(&style_home_cont, lv_pct(100));
        lv_style_set_height(&style_home_cont, lv_pct(100));
        lv_style_set_layout(&style_home_cont, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_home_cont, LV_FLEX_FLOW_COLUMN);
        lv_style_set_width(&style_home_cont_land, 560);
        lv_style_set_bg_color(&style_home_cont_land, lv_color_hex(0x3b3b3b));
        lv_style_set_bg_opa(&style_home_cont_land, 150);
        lv_style_set_bg_opa(&style_sub_cont, 255);
        lv_style_set_width(&style_sub_cont, lv_pct(100));
        lv_style_set_height(&style_sub_cont, lv_pct(100));
        lv_style_set_layout(&style_sub_cont, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_sub_cont, LV_FLEX_FLOW_COLUMN);
        lv_style_set_width(&style_sub_cont_land, 720);
        lv_style_set_pad_top(&style_sub_cont_land, 0);
        lv_style_set_align(&style_sub_cont_land, LV_ALIGN_TOP_RIGHT);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_settings_#");

        lv_obj_bind_style(lv_obj_0, &style_base_light, 0, &sb_system_theme, 0);
        lv_obj_bind_style(lv_obj_0, &style_base_dark, 0, &sb_system_theme, 1);
        lv_obj_t * main_view = container_create(lv_obj_0);
        lv_obj_set_name(main_view, "main_view");
        lv_obj_add_style(main_view, &style_home_cont, 0);
        lv_obj_bind_style(main_view, &style_home_cont_land, 0, &sb_system_orientation, 1);
        app_title_create(main_view, icon_app_settings, "Settings");

        settings_home_create(main_view);

        lv_obj_t * panel_view = container_create(lv_obj_0);
        lv_obj_set_name(panel_view, "panel_view");
        lv_obj_bind_style(panel_view, &style_base_light, 0, &sb_system_theme, 0);
        lv_obj_bind_style(panel_view, &style_base_dark, 0, &sb_system_theme, 1);
        lv_obj_add_style(panel_view, &style_sub_cont, 0);
        lv_obj_bind_style(panel_view, &style_sub_cont_land, 0, &sb_system_orientation, 1);
        lv_obj_bind_style(panel_view, &style_landscape_right_pad, 0, &sb_system_pad_right, 1);
        settings_title_create(panel_view, icon_app_settings, "Settings");

        settings_system_create(panel_view);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

