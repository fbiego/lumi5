/**
 * @file wp_switch_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_switch_gen.h"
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

static lv_style_t * wp_switch_style_text_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * wp_switch_style_text_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * wp_switch_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * wp_switch_style_base_dark_ref; /* set in create(), read by a binding callback */
static void wp_switch_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_switch_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void wp_switch_lv_switch_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_switch_lv_switch_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_switch_lv_switch_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void wp_switch_lv_switch_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void wp_switch_lv_switch_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);
static void wp_switch_lv_switch_0_style_enabled_cb_5(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wp_switch_create(lv_obj_t * parent, const char * text, lv_subject_t * bind_value)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_switch;
    static lv_style_t style_checked;
    static lv_style_t style_knob;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_switch);
        lv_style_init(&style_checked);
        lv_style_init(&style_knob);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_layout(&style_base, LV_LAYOUT_FLEX);
        lv_style_set_pad_column(&style_base, 15);
        lv_style_set_flex_cross_place(&style_base, LV_FLEX_ALIGN_CENTER);
        lv_style_set_text_font(&style_base, font_inter_24);
        lv_style_set_width(&style_switch, 100);
        lv_style_set_height(&style_switch, 50);
        lv_style_set_bg_opa(&style_switch, 0);
        lv_style_set_border_width(&style_switch, 2);
        lv_style_set_border_width(&style_checked, 0);
        lv_style_set_pad_all(&style_knob, -5);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "wp_switch_#");

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_text_light, 0);
        wp_switch_style_text_light_ref = &style_text_light;
        lv_subject_add_observer_obj(sb_system_theme, wp_switch_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_text_dark, 0);
        wp_switch_style_text_dark_ref = &style_text_dark;
        lv_subject_add_observer_obj(sb_system_theme, wp_switch_container_0_style_enabled_cb_2, container_0, NULL);
        lv_obj_t * lv_switch_0 = lv_switch_create(container_0);
        lv_obj_bind_checked(lv_switch_0, bind_value);
        lv_subject_add_observer_obj(sb_system_theme_color, wp_switch_lv_switch_0_style_bg_color_binding_cb, lv_switch_0, NULL);
        lv_obj_add_style(lv_switch_0, &style_switch, 0);
        lv_obj_add_style(lv_switch_0, &style_checked, LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_0, &style_base_light, 0);
        wp_switch_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, wp_switch_lv_switch_0_style_enabled_cb, lv_switch_0, NULL);
        lv_obj_add_style(lv_switch_0, &style_base_dark, 0);
        wp_switch_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, wp_switch_lv_switch_0_style_enabled_cb_2, lv_switch_0, NULL);
        lv_obj_add_style(lv_switch_0, &style_knob, LV_PART_KNOB);
        lv_obj_add_style(lv_switch_0, &style_base_dark, LV_PART_KNOB);
        wp_switch_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, wp_switch_lv_switch_0_style_enabled_cb_3, lv_switch_0, NULL);
        lv_obj_add_style(lv_switch_0, &style_base_light, LV_PART_KNOB | LV_STATE_CHECKED);
        wp_switch_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, wp_switch_lv_switch_0_style_enabled_cb_4, lv_switch_0, NULL);
        lv_obj_add_style(lv_switch_0, &style_base_light, LV_PART_KNOB);
        wp_switch_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, wp_switch_lv_switch_0_style_enabled_cb_5, lv_switch_0, NULL);

        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_label_set_text(lv_label_0, text);
        lv_label_set_translation_tag(lv_label_0, text);
        lv_obj_set_flex_grow(lv_label_0, 1);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wp_switch_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_switch_style_text_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void wp_switch_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_switch_style_text_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void wp_switch_lv_switch_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), LV_PART_INDICATOR | LV_STATE_CHECKED);
}

static void wp_switch_lv_switch_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_switch_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void wp_switch_lv_switch_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_switch_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void wp_switch_lv_switch_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_switch_style_base_dark_ref, LV_PART_KNOB, lv_subject_get_int(sb_system_theme) == 0);
}

static void wp_switch_lv_switch_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_switch_style_base_light_ref, LV_PART_KNOB | LV_STATE_CHECKED, lv_subject_get_int(sb_system_theme) == 0);
}

static void wp_switch_lv_switch_0_style_enabled_cb_5(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_switch_style_base_light_ref, LV_PART_KNOB, lv_subject_get_int(sb_system_theme) == 1);
}

