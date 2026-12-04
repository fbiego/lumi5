/**
 * @file app_page_plain_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "app_page_plain_gen.h"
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

static lv_style_t * app_page_plain_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_page_plain_style_base_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_page_plain_style_landscape_right_pad_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_page_plain_style_portrait_nav_ref; /* set in create(), read by a binding callback */
static void app_page_plain_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void app_page_plain_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void app_page_plain_container_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void app_page_plain_body_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * app_page_plain_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_page;
    static lv_style_t style_body;
    static lv_style_t style_portrait_nav;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_page);
        lv_style_init(&style_body);
        lv_style_init(&style_portrait_nav);

        lv_style_set_width(&style_page, lv_pct(100));
        lv_style_set_height(&style_page, lv_pct(100));
        lv_style_set_bg_opa(&style_page, 255);
        lv_style_set_pad_top(&style_page, 120);
        lv_style_set_layout(&style_page, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_page, LV_FLEX_FLOW_COLUMN);
        lv_style_set_width(&style_body, lv_pct(100));
        lv_style_set_height(&style_body, lv_pct(100));
        lv_style_set_layout(&style_body, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_body, LV_FLEX_FLOW_ROW_WRAP);
        lv_style_set_flex_main_place(&style_body, LV_FLEX_ALIGN_CENTER);
        lv_style_set_pad_all(&style_body, 28);
        lv_style_set_pad_row(&style_body, 24);
        lv_style_set_pad_column(&style_body, 24);
        lv_style_set_pad_bottom(&style_portrait_nav, 112);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "app_page_plain_#");
        lv_obj_set_scrollable(container_0, false);

        lv_obj_add_style(container_0, &style_page, 0);
        lv_obj_add_style(container_0, &style_base_light, 0);
        app_page_plain_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, app_page_plain_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_base_dark, 0);
        app_page_plain_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, app_page_plain_container_0_style_enabled_cb_2, container_0, NULL);
        lv_obj_add_style(container_0, &style_landscape_right_pad, 0);
        app_page_plain_style_landscape_right_pad_ref = &style_landscape_right_pad;
        lv_subject_add_observer_obj(sb_system_pad_right, app_page_plain_container_0_style_enabled_cb_3, container_0, NULL);
        lv_obj_t * body = container_create(container_0);
        lv_obj_set_name(body, "body");
        lv_obj_set_scrollbar_mode(body, LV_SCROLLBAR_MODE_AUTO);
        lv_obj_add_style(body, &style_body, 0);
        lv_obj_add_style(body, &style_portrait_nav, 0);
        app_page_plain_style_portrait_nav_ref = &style_portrait_nav;
        lv_subject_add_observer_obj(sb_system_orientation, app_page_plain_body_style_enabled_cb, body, NULL);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

lv_obj_t * app_page_plain_get_body(lv_obj_t *parent)
{
    return lv_obj_find_by_name(parent, "body");
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void app_page_plain_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_page_plain_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void app_page_plain_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_page_plain_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void app_page_plain_container_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_page_plain_style_landscape_right_pad_ref, 0, lv_subject_get_int(sb_system_pad_right) == 1);
}

static void app_page_plain_body_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_page_plain_style_portrait_nav_ref, 0, lv_subject_get_int(sb_system_orientation) == 0);
}

