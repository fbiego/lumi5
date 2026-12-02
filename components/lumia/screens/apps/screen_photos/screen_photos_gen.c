/**
 * @file screen_photos_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_photos_gen.h"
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

lv_obj_t * screen_photos_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_photos_#");
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_page_0 = app_page_create(lv_obj_0, icon_app_photos, "Photos");
        lv_obj_t * app_page_0_body = app_page_get_body(app_page_0);
        if (app_page_0_body) {
        lv_obj_t * app_panel_0 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_0 = wp_title_create(app_panel_0);
        lv_label_set_text(wp_title_0, "Albums");

        lv_obj_t * row_0 = row_create(app_panel_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_set_style_pad_column(row_0, 12, 0);
        lv_obj_set_flag(row_0, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_t * container_0 = container_create(row_0);
        lv_obj_set_height(container_0, 196);
        lv_obj_set_style_flex_grow(container_0, 1, 0);
        lv_obj_set_style_bg_color(container_0, lv_color_hex(0x246a7c), 0);
        lv_obj_set_style_bg_opa(container_0, 255, 0);
        lv_obj_set_style_pad_all(container_0, 16, 0);
        lv_obj_set_style_text_font(container_0, font_inter_24, 0);
        lv_obj_set_style_text_color(container_0, lv_color_hex(0xffffff), 0);
        lv_obj_set_flag(container_0, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_t * a1_image_0 = a1_image_create(container_0);
        lv_image_set_src(a1_image_0, icon_camera);
        lv_obj_set_align(a1_image_0, LV_ALIGN_CENTER);

        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_label_set_text(lv_label_0, "Camera roll");
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_LEFT);

        lv_obj_t * container_1 = container_create(row_0);
        lv_obj_set_height(container_1, 196);
        lv_obj_set_style_flex_grow(container_1, 1, 0);
        lv_obj_set_style_bg_color(container_1, lv_color_hex(0x59428c), 0);
        lv_obj_set_style_bg_opa(container_1, 255, 0);
        lv_obj_set_style_pad_all(container_1, 16, 0);
        lv_obj_set_style_text_font(container_1, font_inter_24, 0);
        lv_obj_set_style_text_color(container_1, lv_color_hex(0xffffff), 0);
        lv_obj_set_flag(container_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_t * a1_image_1 = a1_image_create(container_1);
        lv_image_set_src(a1_image_1, icon_app_photos);
        lv_obj_set_align(a1_image_1, LV_ALIGN_CENTER);

        lv_obj_t * lv_label_1 = lv_label_create(container_1);
        lv_label_set_text(lv_label_1, "Imported");
        lv_obj_set_align(lv_label_1, LV_ALIGN_BOTTOM_LEFT);

        lv_obj_t * app_panel_1 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_1 = wp_title_create(app_panel_1);
        lv_label_set_text(wp_title_1, "Library");

        lv_obj_t * wp_text_0 = wp_text_create(app_panel_1);
        lv_label_set_text(wp_text_0, "No photos in the library.");

        lv_obj_t * wp_button_0 = wp_button_create(app_panel_1, "Import from microSD", "none");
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

