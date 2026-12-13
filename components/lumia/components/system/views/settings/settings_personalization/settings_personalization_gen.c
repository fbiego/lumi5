/**
 * @file settings_personalization_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_personalization_gen.h"
#include "../../../../../lumia.h"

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

static lv_style_t * settings_personalization_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * settings_personalization_style_base_dark_ref; /* set in create(), read by a binding callback */
static void settings_personalization_preview_item_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_personalization_preview_item_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void settings_personalization_preview_item_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_personalization_preview_item_6_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * settings_personalization_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_accent_cont;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_accent_cont);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, lv_pct(100));
        lv_style_set_layout(&style_base, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_base, LV_FLEX_FLOW_COLUMN);
        lv_style_set_pad_all(&style_base, 36);
        lv_style_set_pad_row(&style_base, 24);
        lv_style_set_pad_ver(&style_base, 100);
        lv_style_set_flex_grow(&style_base, 1);
        lv_style_set_width(&style_accent_cont, lv_pct(100));
        lv_style_set_pad_row(&style_accent_cont, 10);
        lv_style_set_pad_column(&style_accent_cont, 10);
        lv_style_set_layout(&style_accent_cont, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_accent_cont, LV_FLEX_FLOW_ROW_WRAP);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "settings_personalization_#");

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_t * wp_title_0 = wp_title_create(container_0);
        lv_label_set_translation_tag(wp_title_0, "home_screen");

        lv_obj_t * homescreen_bg_selector = container_create(container_0);
        lv_obj_set_name(homescreen_bg_selector, "homescreen_bg_selector");
        lv_obj_add_style(homescreen_bg_selector, &style_accent_cont, 0);
        lv_obj_t * preview_item_0 = preview_item_create(homescreen_bg_selector);
        lv_obj_set_width(preview_item_0, 204);
        lv_obj_set_height(preview_item_0, 204);
        lv_obj_set_style_bg_opa(preview_item_0, 255, 0);
        lv_obj_set_style_border_opa(preview_item_0, 100, 0);
        lv_obj_add_style(preview_item_0, &style_base_light, 0);
        settings_personalization_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, settings_personalization_preview_item_0_style_enabled_cb, preview_item_0, NULL);
        lv_obj_add_style(preview_item_0, &style_base_dark, 0);
        settings_personalization_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, settings_personalization_preview_item_0_style_enabled_cb_2, preview_item_0, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(preview_item_0);
        lv_label_set_translation_tag(lv_label_0, "none");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_style_text_font(lv_label_0, font_inter_36, 0);

        lv_obj_t * preview_item_1 = preview_item_create(homescreen_bg_selector);
        lv_image_set_src(preview_item_1, img_lvgl_preview);
        lv_obj_set_checked(preview_item_1, true);

        lv_obj_t * preview_item_2 = preview_item_create(homescreen_bg_selector);
        lv_image_set_src(preview_item_2, img_windows_10_dark_preview);

        lv_obj_t * preview_item_3 = preview_item_create(homescreen_bg_selector);
        lv_image_set_src(preview_item_3, img_night_camp_preview);

        lv_obj_t * preview_item_4 = preview_item_create(homescreen_bg_selector);
        lv_image_set_src(preview_item_4, img_backpack_preview);

        lv_obj_t * preview_item_5 = preview_item_create(homescreen_bg_selector);
        lv_image_set_src(preview_item_5, img_islands_preview);

        wp_space_create(container_0);

        lv_obj_t * wp_title_1 = wp_title_create(container_0);
        lv_label_set_translation_tag(wp_title_1, "lock_screen");

        lv_obj_t * lockscreen_bg_selector = container_create(container_0);
        lv_obj_set_name(lockscreen_bg_selector, "lockscreen_bg_selector");
        lv_obj_add_style(lockscreen_bg_selector, &style_accent_cont, 0);
        lv_obj_t * preview_item_6 = preview_item_create(lockscreen_bg_selector);
        lv_obj_set_width(preview_item_6, 204);
        lv_obj_set_height(preview_item_6, 204);
        lv_obj_set_style_bg_opa(preview_item_6, 255, 0);
        lv_obj_set_style_border_opa(preview_item_6, 100, 0);
        lv_obj_add_style(preview_item_6, &style_base_light, 0);
        settings_personalization_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, settings_personalization_preview_item_6_style_enabled_cb, preview_item_6, NULL);
        lv_obj_add_style(preview_item_6, &style_base_dark, 0);
        settings_personalization_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, settings_personalization_preview_item_6_style_enabled_cb_2, preview_item_6, NULL);
        lv_obj_t * lv_label_1 = lv_label_create(preview_item_6);
        lv_label_set_translation_tag(lv_label_1, "none");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_style_text_font(lv_label_1, font_inter_36, 0);

        lv_obj_t * preview_item_7 = preview_item_create(lockscreen_bg_selector);
        lv_image_set_src(preview_item_7, img_lvgl_preview);
        lv_obj_set_checked(preview_item_7, true);

        lv_obj_t * preview_item_8 = preview_item_create(lockscreen_bg_selector);
        lv_image_set_src(preview_item_8, img_windows_10_dark_preview);

        lv_obj_t * preview_item_9 = preview_item_create(lockscreen_bg_selector);
        lv_image_set_src(preview_item_9, img_night_camp_preview);

        lv_obj_t * preview_item_10 = preview_item_create(lockscreen_bg_selector);
        lv_image_set_src(preview_item_10, img_backpack_preview);

        lv_obj_t * preview_item_11 = preview_item_create(lockscreen_bg_selector);
        lv_image_set_src(preview_item_11, img_islands_preview);

        wp_space_create(container_0);

        lv_obj_t * wp_title_2 = wp_title_create(container_0);
        lv_label_set_translation_tag(wp_title_2, "theme");

        wp_switch_create(container_0, "dark_mode", sb_system_theme);

        lv_obj_t * wp_space_2 = wp_space_create(container_0);
        lv_obj_set_height(wp_space_2, 8);

        lv_obj_t * wp_text_0 = wp_text_create(container_0);
        lv_label_set_translation_tag(wp_text_0, "accent_color");

        lv_obj_t * container_1 = container_create(container_0);
        lv_obj_add_style(container_1, &style_accent_cont, 0);
        wp_accent_create(container_1, lv_color_hex(0xA4C400), "lime");

        wp_accent_create(container_1, lv_color_hex(0x60A917), "green");

        wp_accent_create(container_1, lv_color_hex(0x00BA00), "emerald");

        wp_accent_create(container_1, lv_color_hex(0x00ABA9), "teal");

        wp_accent_create(container_1, lv_color_hex(0x1BA1E2), "cyan");

        wp_accent_create(container_1, lv_color_hex(0x0050EF), "cobalt");

        wp_accent_create(container_1, lv_color_hex(0x6A00FF), "indigo");

        wp_accent_create(container_1, lv_color_hex(0xAA00FF), "violet");

        wp_accent_create(container_1, lv_color_hex(0xF472D0), "pink");

        wp_accent_create(container_1, lv_color_hex(0xD80073), "magenta");

        wp_accent_create(container_1, lv_color_hex(0xA20025), "crimson");

        wp_accent_create(container_1, lv_color_hex(0xE51400), "red");

        wp_accent_create(container_1, lv_color_hex(0xFA6800), "orange");

        wp_accent_create(container_1, lv_color_hex(0xF0A30A), "amber");

        wp_accent_create(container_1, lv_color_hex(0xE3C800), "yellow");

        wp_accent_create(container_1, lv_color_hex(0x825A2C), "brown");

        wp_accent_create(container_1, lv_color_hex(0x6D8764), "olive");

        wp_accent_create(container_1, lv_color_hex(0x647687), "steel");

        wp_accent_create(container_1, lv_color_hex(0x76608A), "mauve");

        wp_accent_create(container_1, lv_color_hex(0x87794E), "taupe");

        lv_obj_t * wp_space_3 = wp_space_create(container_0);
        lv_obj_set_height(wp_space_3, 8);

        lv_obj_t * wp_text_1 = wp_text_create(container_0);
        lv_label_set_translation_tag(wp_text_1, "home_tiles_opacity");

        wp_slider_create(container_0, 0, 255, sb_home_tile_opa);

        wp_space_create(container_0);

        lv_obj_t * wp_title_3 = wp_title_create(container_0);
        lv_label_set_translation_tag(wp_title_3, "navigation_bar");

        lv_obj_t * wp_text_2 = wp_text_create(container_0);
        lv_label_set_translation_tag(wp_text_2, "opacity");

        wp_slider_create(container_0, 20, 255, sb_navbar_opa);

        lv_obj_t * wp_space_5 = wp_space_create(container_0);
        lv_obj_set_height(wp_space_5, 8);

        wp_switch_create(container_0, "nav_theme_color", sb_navbar_follow_theme);

        wp_space_create(container_0);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void settings_personalization_preview_item_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, settings_personalization_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void settings_personalization_preview_item_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, settings_personalization_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void settings_personalization_preview_item_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, settings_personalization_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void settings_personalization_preview_item_6_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, settings_personalization_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

