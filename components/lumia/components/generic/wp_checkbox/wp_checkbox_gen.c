/**
 * @file wp_checkbox_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_checkbox_gen.h"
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

static lv_style_t * wp_checkbox_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * wp_checkbox_style_base_dark_ref; /* set in create(), read by a binding callback */
static void wp_checkbox_lv_checkbox_0_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_checkbox_lv_checkbox_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_checkbox_lv_checkbox_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_checkbox_lv_checkbox_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wp_checkbox_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_text_font(&style_base, font_inter_24);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_checkbox_0 = lv_checkbox_create(parent);
        lv_obj_set_name_static(lv_checkbox_0, "wp_checkbox_#");
        lv_subject_add_observer_obj(sb_system_theme_color, wp_checkbox_lv_checkbox_0_style_border_color_binding_cb, lv_checkbox_0, NULL);
        lv_subject_add_observer_obj(sb_system_theme_color, wp_checkbox_lv_checkbox_0_style_bg_color_binding_cb, lv_checkbox_0, NULL);

        lv_obj_add_style(lv_checkbox_0, &style_base, 0);
        lv_obj_add_style(lv_checkbox_0, &style_base_light, 0);
        wp_checkbox_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, wp_checkbox_lv_checkbox_0_style_enabled_cb, lv_checkbox_0, NULL);
        lv_obj_add_style(lv_checkbox_0, &style_base_dark, 0);
        wp_checkbox_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, wp_checkbox_lv_checkbox_0_style_enabled_cb_2, lv_checkbox_0, NULL);

        the_root = lv_checkbox_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wp_checkbox_lv_checkbox_0_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_border_color(obj, lv_subject_get_color(sb_system_theme_color), LV_PART_INDICATOR);
}

static void wp_checkbox_lv_checkbox_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), LV_PART_INDICATOR | LV_STATE_CHECKED);
}

static void wp_checkbox_lv_checkbox_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_checkbox_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void wp_checkbox_lv_checkbox_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_checkbox_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

