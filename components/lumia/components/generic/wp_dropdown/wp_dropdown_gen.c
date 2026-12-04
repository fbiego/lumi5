/**
 * @file wp_dropdown_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_dropdown_gen.h"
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

static lv_style_t * wp_dropdown_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * wp_dropdown_style_base_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * wp_dropdown_style_text_dark_ref; /* set in create(), read by a binding callback */
static void wp_dropdown_lv_dropdown_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_dropdown_lv_dropdown_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void wp_dropdown_lv_dropdown_list_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_dropdown_lv_dropdown_list_0_style_bg_color_binding_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void wp_dropdown_lv_dropdown_list_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_dropdown_lv_dropdown_list_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void wp_dropdown_lv_dropdown_list_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wp_dropdown_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_radius(&style_base, 2);
        lv_style_set_text_font(&style_base, font_inter_24);
        lv_style_set_bg_opa(&style_base, 0);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_dropdown_0 = lv_dropdown_create(parent);
        lv_obj_set_name_static(lv_dropdown_0, "wp_dropdown_#");

        lv_obj_add_style(lv_dropdown_0, &style_base, 0);
        lv_obj_add_style(lv_dropdown_0, &style_base_light, 0);
        wp_dropdown_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, wp_dropdown_lv_dropdown_0_style_enabled_cb, lv_dropdown_0, NULL);
        lv_obj_add_style(lv_dropdown_0, &style_base_dark, 0);
        wp_dropdown_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, wp_dropdown_lv_dropdown_0_style_enabled_cb_2, lv_dropdown_0, NULL);
        lv_obj_t * lv_dropdown_list_0 = lv_dropdown_get_list(lv_dropdown_0);
        lv_obj_set_style_bg_opa(lv_dropdown_list_0, 255, 0);
        lv_obj_set_style_bg_color(lv_dropdown_list_0, lv_color_hex(0x656565), 0);
        lv_subject_add_observer_obj(sb_system_theme_color, wp_dropdown_lv_dropdown_list_0_style_bg_color_binding_cb, lv_dropdown_list_0, NULL);
        lv_subject_add_observer_obj(sb_system_theme_color, wp_dropdown_lv_dropdown_list_0_style_bg_color_binding_cb_2, lv_dropdown_list_0, NULL);
        lv_obj_add_style(lv_dropdown_list_0, &style_base, 0);
        lv_obj_add_style(lv_dropdown_list_0, &style_base_light, 0);
        wp_dropdown_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, wp_dropdown_lv_dropdown_list_0_style_enabled_cb, lv_dropdown_list_0, NULL);
        lv_obj_add_style(lv_dropdown_list_0, &style_base_dark, 0);
        wp_dropdown_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, wp_dropdown_lv_dropdown_list_0_style_enabled_cb_2, lv_dropdown_list_0, NULL);
        lv_obj_add_style(lv_dropdown_list_0, &style_text_dark, LV_PART_SELECTED | LV_STATE_PRESSED);
        wp_dropdown_style_text_dark_ref = &style_text_dark;
        lv_subject_add_observer_obj(sb_system_theme, wp_dropdown_lv_dropdown_list_0_style_enabled_cb_3, lv_dropdown_list_0, NULL);

        the_root = lv_dropdown_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wp_dropdown_lv_dropdown_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_dropdown_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void wp_dropdown_lv_dropdown_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_dropdown_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void wp_dropdown_lv_dropdown_list_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), LV_PART_SELECTED);
}

static void wp_dropdown_lv_dropdown_list_0_style_bg_color_binding_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), LV_PART_SELECTED | LV_STATE_CHECKED);
}

static void wp_dropdown_lv_dropdown_list_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_dropdown_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void wp_dropdown_lv_dropdown_list_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_dropdown_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void wp_dropdown_lv_dropdown_list_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_dropdown_style_text_dark_ref, LV_PART_SELECTED | LV_STATE_PRESSED, lv_subject_get_int(sb_system_theme) == 1);
}

