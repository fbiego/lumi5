/**
 * @file action_button_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "action_button_gen.h"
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

static lv_style_t * action_button_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * action_button_style_base_dark_ref; /* set in create(), read by a binding callback */
static void action_button_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void action_button_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * action_button_create(lv_obj_t * parent, const void * icon)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_pressed);

        lv_style_set_width(&style_base, 55);
        lv_style_set_height(&style_base, 55);
        lv_style_set_radius(&style_base, 30);
        lv_style_set_border_width(&style_base, 4);
        lv_style_set_bg_color(&style_pressed, lv_color_hex(0xb0b0b0));
        lv_style_set_bg_opa(&style_pressed, 150);
        lv_style_set_border_color(&style_pressed, lv_color_hex(0xb0b0b0));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "action_button_#");

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(container_0, &style_base_light, 0);
        action_button_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, action_button_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_base_dark, 0);
        action_button_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, action_button_container_0_style_enabled_cb_2, container_0, NULL);
        lv_obj_t * themed_dark_image_0 = themed_dark_image_create(container_0);
        lv_image_set_src(themed_dark_image_0, icon);
        lv_obj_set_align(themed_dark_image_0, LV_ALIGN_CENTER);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void action_button_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, action_button_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void action_button_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, action_button_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

