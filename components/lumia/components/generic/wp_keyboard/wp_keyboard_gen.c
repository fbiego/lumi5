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

static lv_style_t * wp_keyboard_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * wp_keyboard_style_base_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * wp_keyboard_style_portrait_bottom_pad_ref; /* set in create(), read by a binding callback */
static lv_style_t * wp_keyboard_style_landscape_right_pad_ref; /* set in create(), read by a binding callback */
static void wp_keyboard_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_keyboard_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void wp_keyboard_container_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void wp_keyboard_container_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);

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
        lv_style_set_bg_opa(&style_base, 255);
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
        lv_obj_set_clickable(container_0, false);

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_base_light, 0);
        wp_keyboard_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, wp_keyboard_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_base_dark, 0);
        wp_keyboard_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, wp_keyboard_container_0_style_enabled_cb_2, container_0, NULL);
        lv_obj_add_style(container_0, &style_portrait_bottom_pad, 0);
        wp_keyboard_style_portrait_bottom_pad_ref = &style_portrait_bottom_pad;
        lv_subject_add_observer_obj(sb_system_pad_bottom, wp_keyboard_container_0_style_enabled_cb_3, container_0, NULL);
        lv_obj_add_style(container_0, &style_landscape_right_pad, 0);
        wp_keyboard_style_landscape_right_pad_ref = &style_landscape_right_pad;
        lv_subject_add_observer_obj(sb_system_pad_right, wp_keyboard_container_0_style_enabled_cb_4, container_0, NULL);
        wd_keyboard_create(container_0);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wp_keyboard_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_keyboard_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void wp_keyboard_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_keyboard_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void wp_keyboard_container_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_keyboard_style_portrait_bottom_pad_ref, 0, lv_subject_get_int(sb_system_pad_bottom) == 1);
}

static void wp_keyboard_container_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_keyboard_style_landscape_right_pad_ref, 0, lv_subject_get_int(sb_system_pad_right) == 1);
}

