/**
 * @file screen_store_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_store_gen.h"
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

static void screen_store_container_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_store_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_store_#");
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_page_0 = app_page_create(lv_obj_0, icon_app_store, "Store");
        lv_obj_t * app_page_0_body = app_page_get_body(app_page_0);
        if (app_page_0_body) {
        lv_obj_t * app_panel_0 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_0 = wp_title_create(app_panel_0);
        lv_label_set_text(wp_title_0, "Featured");

        lv_obj_t * container_0 = container_create(app_panel_0);
        lv_obj_set_width(container_0, lv_pct(100));
        lv_obj_set_height(container_0, 160);
        lv_obj_set_scrollable(container_0, false);
        lv_obj_set_style_bg_opa(container_0, 255, 0);
        lv_obj_set_style_pad_all(container_0, 20, 0);
        lv_obj_set_style_text_color(container_0, lv_color_hex(0xffffff), 0);
        lv_obj_set_style_text_font(container_0, font_inter_42, 0);
        lv_subject_add_observer_obj(sb_system_theme_color, screen_store_container_0_style_bg_color_binding_cb, container_0, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_label_set_text(lv_label_0, "Workbench tools");
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_LEFT);

        lv_obj_t * a1_image_0 = a1_image_create(container_0);
        lv_image_set_src(a1_image_0, icon_app_store);
        lv_obj_set_align(a1_image_0, LV_ALIGN_TOP_RIGHT);

        lv_obj_t * wp_text_0 = wp_text_create(app_panel_0);
        lv_label_set_text(wp_text_0, "Browse lightweight utilities for your tablet.");

        lv_obj_t * wp_textarea_0 = wp_textarea_create(app_panel_0);
        lv_textarea_set_one_line(wp_textarea_0, true);
        lv_textarea_set_placeholder_text(wp_textarea_0, "Search the catalog");

        lv_obj_t * app_panel_1 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_1 = wp_title_create(app_panel_1);
        lv_label_set_text(wp_title_1, "Sample catalog");

        app_preview_row_create(app_panel_1, "Unit converter", "Length, mass, and temperature");

        app_preview_row_create(app_panel_1, "Serial monitor", "Inspect RS-485 traffic");

        lv_obj_t * wp_button_0 = wp_button_create(app_panel_1, "Browse packages on microSD", "none");
        lv_obj_set_width(wp_button_0, lv_pct(100));
        } else {
        LV_LOG_WARN("`body` slot of `app_page_0` doesn't exist");
        }

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_store_container_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

