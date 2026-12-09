/**
 * @file wp_spinner_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_spinner_gen.h"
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

static void wp_spinner_lv_spinner_0_style_arc_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wp_spinner_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_arc;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_arc);

        lv_style_set_arc_opa(&style_base, 50);
        lv_style_set_arc_width(&style_base, 5);
        lv_style_set_arc_width(&style_arc, 5);
        lv_style_set_arc_rounded(&style_arc, false);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_spinner_0 = lv_spinner_create(parent);
        lv_obj_set_name_static(lv_spinner_0, "wp_spinner_#");
        lv_subject_add_observer_obj(sb_system_theme_color, wp_spinner_lv_spinner_0_style_arc_color_binding_cb, lv_spinner_0, NULL);
        lv_obj_set_align(lv_spinner_0, LV_ALIGN_CENTER);

        lv_obj_add_style(lv_spinner_0, &style_base, 0);
        lv_obj_add_style(lv_spinner_0, &style_arc, LV_PART_INDICATOR);

        the_root = lv_spinner_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wp_spinner_lv_spinner_0_style_arc_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_arc_color(obj, lv_subject_get_color(sb_system_theme_color), LV_PART_INDICATOR);
}

