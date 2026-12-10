/**
 * @file notification_panel_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "notification_panel_gen.h"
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

static lv_style_t * notification_panel_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * notification_panel_style_base_dark_ref; /* set in create(), read by a binding callback */
static void notification_panel_container_0_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void notification_panel_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void notification_panel_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * notification_panel_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_bg_opa(&style_base, 255);
        lv_style_set_border_width(&style_base, 20);
        lv_style_set_border_side(&style_base, LV_BORDER_SIDE_BOTTOM);
        lv_style_set_pad_all(&style_base, 16);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "notification_panel_#");
        lv_subject_add_observer_obj(sb_system_theme_color, notification_panel_container_0_style_border_color_binding_cb, container_0, NULL);

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_base_light, 0);
        notification_panel_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, notification_panel_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_base_dark, 0);
        notification_panel_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, notification_panel_container_0_style_enabled_cb_2, container_0, NULL);
        notification_item_create(container_0, icon_app_settings, "Settings", "Update Available", "v1.2 is released. Settings updated with a new recovery image", "11:34");

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void notification_panel_container_0_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_border_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void notification_panel_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, notification_panel_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void notification_panel_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, notification_panel_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

