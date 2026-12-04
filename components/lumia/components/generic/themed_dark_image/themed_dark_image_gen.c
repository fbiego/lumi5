/**
 * @file themed_dark_image_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "themed_dark_image_gen.h"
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

static lv_style_t * themed_dark_image_style_image_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * themed_dark_image_style_image_dark_ref; /* set in create(), read by a binding callback */
static void themed_dark_image_lv_image_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void themed_dark_image_lv_image_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * themed_dark_image_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_pressed);

        lv_style_set_image_recolor_opa(&style_base, 255);
        lv_style_set_opa(&style_pressed, 150);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_image_0 = lv_image_create(parent);
        lv_obj_set_name_static(lv_image_0, "themed_dark_image_#");

        lv_obj_add_style(lv_image_0, &style_base, 0);
        lv_obj_add_style(lv_image_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(lv_image_0, &style_image_light, 0);
        themed_dark_image_style_image_light_ref = &style_image_light;
        lv_subject_add_observer_obj(sb_system_theme, themed_dark_image_lv_image_0_style_enabled_cb, lv_image_0, NULL);
        lv_obj_add_style(lv_image_0, &style_image_dark, 0);
        themed_dark_image_style_image_dark_ref = &style_image_dark;
        lv_subject_add_observer_obj(sb_system_theme, themed_dark_image_lv_image_0_style_enabled_cb_2, lv_image_0, NULL);

        the_root = lv_image_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void themed_dark_image_lv_image_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, themed_dark_image_style_image_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void themed_dark_image_lv_image_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, themed_dark_image_style_image_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

