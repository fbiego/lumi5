/**
 * @file screen_home_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_home_gen.h"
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

static lv_style_t * screen_home_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_home_style_base_dark_ref; /* set in create(), read by a binding callback */
static void screen_home_lv_obj_0_style_bg_image_src_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_lv_obj_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_home_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_home_#");
        lv_subject_add_observer_obj(sb_homescreen_wallpaper, screen_home_lv_obj_0_style_bg_image_src_binding_cb, lv_obj_0, NULL);

        lv_obj_add_style(lv_obj_0, &style_base_light, 0);
        screen_home_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, screen_home_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_add_style(lv_obj_0, &style_base_dark, 0);
        screen_home_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, screen_home_lv_obj_0_style_enabled_cb_2, lv_obj_0, NULL);
        lv_obj_add_event_cb(lv_obj_0, on_home_screen_cb, LV_EVENT_ALL, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_home_lv_obj_0_style_bg_image_src_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_image_src(obj, lv_subject_get_pointer(sb_homescreen_wallpaper), 0);
}

static void screen_home_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void screen_home_lv_obj_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

