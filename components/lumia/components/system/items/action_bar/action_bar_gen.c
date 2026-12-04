/**
 * @file action_bar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "action_bar_gen.h"
#include "../../../../lumia.h"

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

static lv_style_t * action_bar_style_landscape_right_ref; /* set in create(), read by a binding callback */
static void action_bar_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * action_bar_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_landscape_right;
    static lv_style_t style_icon;
    static lv_style_t style_icon_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_landscape_right);
        lv_style_init(&style_icon);
        lv_style_init(&style_icon_pressed);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, 70);
        lv_style_set_bg_color(&style_base, lv_color_hex(0x838383));
        lv_style_set_bg_opa(&style_base, 155);
        lv_style_set_layout(&style_base, LV_LAYOUT_FLEX);
        lv_style_set_flex_main_place(&style_base, LV_FLEX_ALIGN_CENTER);
        lv_style_set_flex_track_place(&style_base, LV_FLEX_ALIGN_CENTER);
        lv_style_set_flex_cross_place(&style_base, LV_FLEX_ALIGN_CENTER);
        lv_style_set_pad_column(&style_base, 16);
        lv_style_set_align(&style_base, LV_ALIGN_BOTTOM_MID);
        lv_style_set_width(&style_landscape_right, 70);
        lv_style_set_height(&style_landscape_right, lv_pct(100));
        lv_style_set_align(&style_landscape_right, LV_ALIGN_RIGHT_MID);
        lv_style_set_pad_row(&style_landscape_right, 16);
        lv_style_set_flex_flow(&style_landscape_right, LV_FLEX_FLOW_COLUMN);
        lv_style_set_height(&style_icon, lv_pct(100));
        lv_style_set_width(&style_icon, 200);
        lv_style_set_bg_color(&style_icon_pressed, lv_color_hex(0xffffff));
        lv_style_set_bg_opa(&style_icon_pressed, 150);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "action_bar_#");

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_landscape_right, 0);
        action_bar_style_landscape_right_ref = &style_landscape_right;
        lv_subject_add_observer_obj(sb_system_orientation, action_bar_container_0_style_enabled_cb, container_0, NULL);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void action_bar_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, action_bar_style_landscape_right_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

