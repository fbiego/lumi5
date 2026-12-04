/**
 * @file wp_textarea_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_textarea_gen.h"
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

static void wp_textarea_lv_textarea_0_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_textarea_lv_textarea_0_style_text_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_textarea_lv_textarea_0_style_text_color_binding_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wp_textarea_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_focused;
    static lv_style_t style_cursor;
    static lv_style_t style_placeholder;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_focused);
        lv_style_init(&style_cursor);
        lv_style_init(&style_placeholder);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, 70);
        lv_style_set_bg_color(&style_base, lv_color_hex(0xdedede));
        lv_style_set_border_color(&style_base, lv_color_hex(0x7b7b7b));
        lv_style_set_text_font(&style_base, font_inter_36);
        lv_style_set_text_color(&style_base, lv_color_hex(0x242424));
        lv_style_set_radius(&style_base, 0);
        lv_style_set_border_width(&style_base, 2);
        lv_style_set_border_width(&style_focused, 3);
        lv_style_set_bg_color(&style_focused, lv_color_hex(0xffffff));
        lv_style_set_text_color(&style_cursor, lv_color_hex(0xffffff));
        lv_style_set_text_opa(&style_placeholder, 100);
        lv_style_set_text_color(&style_placeholder, lv_color_hex(0x242424));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_textarea_0 = lv_textarea_create(parent);
        lv_obj_set_name_static(lv_textarea_0, "wp_textarea_#");
        lv_textarea_set_placeholder_text(lv_textarea_0, "Text Area");
        lv_obj_set_scrollable(lv_textarea_0, false);
        lv_subject_add_observer_obj(sb_system_theme_color, wp_textarea_lv_textarea_0_style_border_color_binding_cb, lv_textarea_0, NULL);
        lv_subject_add_observer_obj(sb_system_theme_color, wp_textarea_lv_textarea_0_style_text_color_binding_cb, lv_textarea_0, NULL);
        lv_subject_add_observer_obj(sb_system_theme_color, wp_textarea_lv_textarea_0_style_text_color_binding_cb_2, lv_textarea_0, NULL);

        lv_obj_add_style(lv_textarea_0, &style_base, 0);
        lv_obj_add_style(lv_textarea_0, &style_placeholder, LV_PART_TEXTAREA_PLACEHOLDER);
        lv_obj_add_style(lv_textarea_0, &style_focused, LV_STATE_FOCUSED);
        lv_obj_add_event_cb(lv_textarea_0, wp_textarea_event_cb, LV_EVENT_ALL, NULL);

        the_root = lv_textarea_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wp_textarea_lv_textarea_0_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_border_color(obj, lv_subject_get_color(sb_system_theme_color), LV_STATE_FOCUSED);
}

static void wp_textarea_lv_textarea_0_style_text_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_text_color(obj, lv_subject_get_color(sb_system_theme_color), LV_STATE_FOCUSED);
}

static void wp_textarea_lv_textarea_0_style_text_color_binding_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_text_color(obj, lv_subject_get_color(sb_system_theme_color), LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_FOCUSED);
}

