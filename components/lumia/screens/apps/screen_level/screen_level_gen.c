/**
 * @file screen_level_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_level_gen.h"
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

static void screen_level_container_3_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_level_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_level_#");
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_page_0 = app_page_create(lv_obj_0, icon_app_level, "Level");
        lv_obj_t * app_page_0_body = app_page_get_body(app_page_0);
        if (app_page_0_body) {
        lv_obj_t * app_panel_0 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_0 = wp_title_create(app_panel_0);
        lv_label_set_text(wp_title_0, "Bubble level");

        lv_obj_t * container_0 = container_create(app_panel_0);
        lv_obj_set_width(container_0, 228);
        lv_obj_set_height(container_0, 228);
        lv_obj_set_scrollable(container_0, false);
        lv_obj_set_style_radius(container_0, 114, 0);
        lv_obj_set_style_border_color(container_0, lv_color_hex(0x777777), 0);
        lv_obj_set_style_border_width(container_0, 3, 0);
        lv_obj_t * container_1 = container_create(container_0);
        lv_obj_set_width(container_1, lv_pct(100));
        lv_obj_set_height(container_1, 2);
        lv_obj_set_align(container_1, LV_ALIGN_CENTER);
        lv_obj_set_scrollable(container_1, false);
        lv_obj_set_style_bg_opa(container_1, 255, 0);
        lv_obj_set_style_bg_color(container_1, lv_color_hex(0x777777), 0);

        lv_obj_t * container_2 = container_create(container_0);
        lv_obj_set_width(container_2, 2);
        lv_obj_set_height(container_2, lv_pct(100));
        lv_obj_set_align(container_2, LV_ALIGN_CENTER);
        lv_obj_set_scrollable(container_2, false);
        lv_obj_set_style_bg_opa(container_2, 255, 0);
        lv_obj_set_style_bg_color(container_2, lv_color_hex(0x777777), 0);

        lv_obj_t * container_3 = container_create(container_0);
        lv_obj_set_width(container_3, 48);
        lv_obj_set_height(container_3, 48);
        lv_obj_set_align(container_3, LV_ALIGN_CENTER);
        lv_obj_set_scrollable(container_3, false);
        lv_obj_set_style_radius(container_3, 24, 0);
        lv_obj_set_style_bg_opa(container_3, 255, 0);
        lv_subject_add_observer_obj(sb_system_theme_color, screen_level_container_3_style_bg_color_binding_cb, container_3, NULL);

        lv_obj_t * wp_text_0 = wp_text_create(app_panel_0);
        lv_label_set_text(wp_text_0, "The centered bubble is an example.");

        lv_obj_t * app_panel_1 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_1 = wp_title_create(app_panel_1);
        lv_label_set_text(wp_title_1, "Tilt");

        app_preview_row_create(app_panel_1, "Pitch", "Waiting for a sensor reading");

        app_preview_row_create(app_panel_1, "Roll", "Waiting for a sensor reading");

        lv_obj_t * row_0 = row_create(app_panel_1);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_t * wp_button_0 = wp_button_create(row_0, "Set zero", "none");
        lv_obj_set_style_flex_grow(wp_button_0, 1, 0);

        lv_obj_t * wp_button_1 = wp_button_create(row_0, "Reset", "none");
        lv_obj_set_style_flex_grow(wp_button_1, 1, 0);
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

static void screen_level_container_3_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

