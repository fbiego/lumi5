/**
 * @file screen_clock_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_clock_gen.h"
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

static lv_style_t * screen_clock_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_clock_style_base_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_clock_style_portrait_bottom_pad_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_clock_style_landscape_right_pad_ref; /* set in create(), read by a binding callback */
static void screen_clock_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_clock_lv_obj_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void screen_clock_lv_obj_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void screen_clock_lv_obj_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_clock_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_clock_#");
        lv_obj_set_style_pad_top(lv_obj_0, 80, 0);

        lv_obj_add_style(lv_obj_0, &style_base_light, 0);
        screen_clock_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, screen_clock_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_add_style(lv_obj_0, &style_base_dark, 0);
        screen_clock_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, screen_clock_lv_obj_0_style_enabled_cb_2, lv_obj_0, NULL);
        lv_obj_add_style(lv_obj_0, &style_portrait_bottom_pad, 0);
        screen_clock_style_portrait_bottom_pad_ref = &style_portrait_bottom_pad;
        lv_subject_add_observer_obj(sb_system_pad_bottom, screen_clock_lv_obj_0_style_enabled_cb_3, lv_obj_0, NULL);
        lv_obj_add_style(lv_obj_0, &style_landscape_right_pad, 0);
        screen_clock_style_landscape_right_pad_ref = &style_landscape_right_pad;
        lv_subject_add_observer_obj(sb_system_pad_right, screen_clock_lv_obj_0_style_enabled_cb_4, lv_obj_0, NULL);
        lv_obj_t * clock_view = row_create(lv_obj_0);
        lv_obj_set_name(clock_view, "clock_view");
        lv_obj_set_width(clock_view, lv_pct(100));
        lv_obj_set_height(clock_view, lv_pct(100));
        lv_obj_set_flex_flow(clock_view, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_pad_hor(clock_view, 110, 0);
        lv_obj_set_style_pad_row(clock_view, 20, 0);
        lv_obj_set_style_pad_column(clock_view, 20, 0);
        lv_obj_set_style_pad_bottom(clock_view, 100, 0);
        lv_obj_set_style_flex_cross_place(clock_view, LV_FLEX_ALIGN_CENTER, 0);

        lv_obj_t * action_bar_0 = action_bar_create(lv_obj_0);
        lv_obj_t * add_button = action_button_create(action_bar_0, icon_plus_sign);
        lv_obj_set_name(add_button, "add_button");

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_clock_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_clock_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void screen_clock_lv_obj_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_clock_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void screen_clock_lv_obj_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_clock_style_portrait_bottom_pad_ref, 0, lv_subject_get_int(sb_system_pad_bottom) == 1);
}

static void screen_clock_lv_obj_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_clock_style_landscape_right_pad_ref, 0, lv_subject_get_int(sb_system_pad_right) == 1);
}

