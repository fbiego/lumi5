/**
 * @file app_panel_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "app_panel_gen.h"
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

static lv_style_t * app_panel_style_panel_landscape_ref; /* set in create(), read by a binding callback */
static void app_panel_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * app_panel_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_panel;
    static lv_style_t style_panel_landscape;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_panel);
        lv_style_init(&style_panel_landscape);

        lv_style_set_width(&style_panel, lv_pct(100));
        lv_style_set_height(&style_panel, LV_SIZE_CONTENT);
        lv_style_set_layout(&style_panel, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_panel, LV_FLEX_FLOW_COLUMN);
        lv_style_set_pad_row(&style_panel, 16);
        lv_style_set_max_width(&style_panel_landscape, 540);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "app_panel_#");
        lv_obj_set_scrollable(container_0, false);
        lv_obj_set_clickable(container_0, false);

        lv_obj_add_style(container_0, &style_panel, 0);
        lv_obj_add_style(container_0, &style_panel_landscape, 0);
        app_panel_style_panel_landscape_ref = &style_panel_landscape;
        lv_subject_add_observer_obj(sb_system_orientation, app_panel_container_0_style_enabled_cb, container_0, NULL);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void app_panel_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_panel_style_panel_landscape_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

