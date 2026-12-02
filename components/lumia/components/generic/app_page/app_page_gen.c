/**
 * @file app_page_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "app_page_gen.h"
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

lv_obj_t * app_page_create(lv_obj_t * parent, const void * icon, const char * text)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_page;
    static lv_style_t style_body;
    static lv_style_t style_portrait_nav;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_page);
        lv_style_init(&style_body);
        lv_style_init(&style_portrait_nav);

        lv_style_set_width(&style_page, lv_pct(100));
        lv_style_set_height(&style_page, lv_pct(100));
        lv_style_set_bg_opa(&style_page, 255);
        lv_style_set_layout(&style_page, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_page, LV_FLEX_FLOW_COLUMN);
        lv_style_set_width(&style_body, lv_pct(100));
        lv_style_set_flex_grow(&style_body, 1);
        lv_style_set_layout(&style_body, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_body, LV_FLEX_FLOW_ROW_WRAP);
        lv_style_set_flex_main_place(&style_body, LV_FLEX_ALIGN_CENTER);
        lv_style_set_pad_all(&style_body, 28);
        lv_style_set_pad_row(&style_body, 24);
        lv_style_set_pad_column(&style_body, 24);
        lv_style_set_pad_bottom(&style_portrait_nav, 112);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "app_page_#");
        lv_obj_set_flag(container_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(container_0, &style_page, 0);
        lv_obj_bind_style(container_0, &style_base_light, 0, &sb_system_theme, 0);
        lv_obj_bind_style(container_0, &style_base_dark, 0, &sb_system_theme, 1);
        lv_obj_bind_style(container_0, &style_landscape_right_pad, 0, &sb_system_pad_right, 1);
        lv_obj_t * app_title_0 = app_title_create(container_0, icon, text);
        lv_obj_set_flag(app_title_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_t * body = container_create(container_0);
        lv_obj_set_name(body, "body");
        lv_obj_set_scrollbar_mode(body, LV_SCROLLBAR_MODE_AUTO);
        lv_obj_add_style(body, &style_body, 0);
        lv_obj_bind_style(body, &style_portrait_nav, 0, &sb_system_orientation, 0);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

lv_obj_t * app_page_get_body(lv_obj_t *parent)
{
    return lv_obj_find_by_name(parent, "body");
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

