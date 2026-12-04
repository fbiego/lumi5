/**
 * @file key_button_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "key_button_gen.h"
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

static lv_style_t * key_button_style_text_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * key_button_style_text_dark_ref; /* set in create(), read by a binding callback */
static void key_button_container_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void key_button_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void key_button_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * key_button_create(lv_obj_t * parent, const char * text)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_pressed);

        lv_style_set_width(&style_base, 208);
        lv_style_set_height(&style_base, 110);
        lv_style_set_text_font(&style_base, font_inter_96);
        lv_style_set_bg_opa(&style_pressed, 150);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "key_button_#");
        lv_obj_set_scrollable(container_0, false);
        lv_subject_add_observer_obj(sb_system_theme_color, key_button_container_0_style_bg_color_binding_cb, container_0, NULL);

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(container_0, &style_text_light, 0);
        key_button_style_text_light_ref = &style_text_light;
        lv_subject_add_observer_obj(sb_system_theme, key_button_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_text_dark, 0);
        key_button_style_text_dark_ref = &style_text_dark;
        lv_subject_add_observer_obj(sb_system_theme, key_button_container_0_style_enabled_cb_2, container_0, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_label_set_text(lv_label_0, text);
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void key_button_container_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void key_button_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, key_button_style_text_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void key_button_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, key_button_style_text_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

