/**
 * @file wp_slider_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_slider_gen.h"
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

static void wp_slider_lv_slider_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_slider_lv_slider_0_style_bg_color_binding_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wp_slider_create(lv_obj_t * parent, int32_t min_value, int32_t max_value, lv_subject_t * bind_value)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_slider;
    static lv_style_t style_indicator;
    static lv_style_t style_knob;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_slider);
        lv_style_init(&style_indicator);
        lv_style_init(&style_knob);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, 64);
        lv_style_set_pad_hor(&style_base, 32);
        lv_style_set_width(&style_slider, lv_pct(100));
        lv_style_set_height(&style_slider, 10);
        lv_style_set_bg_opa(&style_slider, 150);
        lv_style_set_bg_color(&style_slider, lv_color_hex(0x878787));
        lv_style_set_pad_left(&style_indicator, 60);
        lv_style_set_pad_all(&style_knob, 24);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "wp_slider_#");

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_t * lv_slider_0 = lv_slider_create(container_0);
        lv_obj_set_align(lv_slider_0, LV_ALIGN_CENTER);
        lv_obj_set_ext_click_area(lv_slider_0, 32);
        lv_slider_set_min_value(lv_slider_0, min_value);
        lv_slider_set_max_value(lv_slider_0, max_value);
        lv_slider_bind_value(lv_slider_0, bind_value);
        lv_subject_add_observer_obj(sb_system_theme_color, wp_slider_lv_slider_0_style_bg_color_binding_cb, lv_slider_0, NULL);
        lv_subject_add_observer_obj(sb_system_theme_color, wp_slider_lv_slider_0_style_bg_color_binding_cb_2, lv_slider_0, NULL);
        lv_obj_add_style(lv_slider_0, &style_slider, 0);
        lv_obj_add_style(lv_slider_0, &style_indicator, LV_PART_KNOB);
        lv_obj_add_style(lv_slider_0, &style_knob, LV_PART_KNOB);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wp_slider_lv_slider_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), LV_PART_INDICATOR);
}

static void wp_slider_lv_slider_0_style_bg_color_binding_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), LV_PART_KNOB);
}

