/**
 * @file screen_music_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_music_gen.h"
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

lv_obj_t * screen_music_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_music_#");
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_page_0 = app_page_create(lv_obj_0, icon_app_music, "Music");
        lv_obj_t * app_page_0_body = app_page_get_body(app_page_0);
        if (app_page_0_body) {
        lv_obj_t * app_panel_0 = app_panel_create(app_page_0_body);
        lv_obj_t * container_0 = container_create(app_panel_0);
        lv_obj_set_width(container_0, lv_pct(100));
        lv_obj_set_height(container_0, 180);
        lv_obj_set_flag(container_0, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_style_pad_all(container_0, 16, 0);
        lv_obj_set_style_bg_color(container_0, lv_color_hex(0x274765), 0);
        lv_obj_set_style_bg_grad_color(container_0, lv_color_hex(0x523066), 0);
        lv_obj_set_style_bg_grad_dir(container_0, LV_GRAD_DIR_HOR, 0);
        lv_obj_set_style_bg_opa(container_0, 255, 0);
        lv_obj_t * a1_image_0 = a1_image_create(container_0);
        lv_image_set_src(a1_image_0, icon_app_music);
        lv_obj_set_align(a1_image_0, LV_ALIGN_CENTER);

        lv_obj_t * wp_title_0 = wp_title_create(app_panel_0);
        lv_label_set_text(wp_title_0, "No track selected");

        lv_obj_t * wp_bar_0 = wp_bar_create(app_panel_0);
        lv_bar_set_value(wp_bar_0, 0, false);

        lv_obj_t * wp_text_0 = wp_text_create(app_panel_0);
        lv_label_set_text(wp_text_0, "0:00  /  0:00");

        lv_obj_t * row_0 = row_create(app_panel_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_t * wp_button_0 = wp_button_create(row_0, "Previous", "none");
        lv_obj_set_style_flex_grow(wp_button_0, 1, 0);

        lv_obj_t * wp_button_1 = wp_button_create(row_0, "Play", "none");
        lv_obj_set_style_flex_grow(wp_button_1, 1, 0);

        lv_obj_t * wp_button_2 = wp_button_create(row_0, "Next", "none");
        lv_obj_set_style_flex_grow(wp_button_2, 1, 0);

        lv_obj_t * app_panel_1 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_1 = wp_title_create(app_panel_1);
        lv_label_set_text(wp_title_1, "Library");

        lv_obj_t * wp_textarea_0 = wp_textarea_create(app_panel_1);
        lv_textarea_set_one_line(wp_textarea_0, true);
        lv_textarea_set_placeholder_text(wp_textarea_0, "Search tracks");

        lv_obj_t * wp_dropdown_0 = wp_dropdown_create(app_panel_1);
        lv_dropdown_set_options(wp_dropdown_0, "Songs\nAlbums\nArtists");

        lv_obj_t * wp_button_3 = wp_button_create(app_panel_1, "Scan microSD", "none");
        lv_obj_set_width(wp_button_3, lv_pct(100));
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

