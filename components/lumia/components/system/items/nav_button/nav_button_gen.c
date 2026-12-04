/**
 * @file nav_button_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "nav_button_gen.h"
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

static lv_style_t * nav_button_style_icon_vertical_ref; /* set in create(), read by a binding callback */
static void nav_button_a1_image_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * nav_button_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_icon;
    static lv_style_t style_icon_vertical;
    static lv_style_t style_icon_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_icon);
        lv_style_init(&style_icon_vertical);
        lv_style_init(&style_icon_pressed);

        lv_style_set_width(&style_icon, 200);
        lv_style_set_height(&style_icon, 70);
        lv_style_set_radius(&style_icon, 5);
        lv_style_set_width(&style_icon_vertical, 70);
        lv_style_set_height(&style_icon_vertical, 200);
        lv_style_set_bg_color(&style_icon_pressed, lv_color_hex(0xffffff));
        lv_style_set_bg_opa(&style_icon_pressed, 0);
        lv_style_set_image_recolor(&style_icon_pressed, lv_color_hex(0xa0a0a0));
        lv_style_set_image_recolor_opa(&style_icon_pressed, 200);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * a1_image_0 = a1_image_create(parent);
        lv_obj_set_name_static(a1_image_0, "nav_button_#");
        lv_obj_set_clickable(a1_image_0, true);

        lv_obj_add_style(a1_image_0, &style_icon, 0);
        lv_obj_add_style(a1_image_0, &style_icon_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(a1_image_0, &style_icon_vertical, 0);
        nav_button_style_icon_vertical_ref = &style_icon_vertical;
        lv_subject_add_observer_obj(sb_system_orientation, nav_button_a1_image_0_style_enabled_cb, a1_image_0, NULL);

        the_root = a1_image_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void nav_button_a1_image_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, nav_button_style_icon_vertical_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

