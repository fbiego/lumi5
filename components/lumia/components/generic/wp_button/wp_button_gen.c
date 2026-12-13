/**
 * @file wp_button_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_button_gen.h"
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

static void wp_button_container_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_button_container_0_style_bg_color_binding_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wp_button_create(lv_obj_t * parent, const char * text, const char * user_data)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_checked;
    static lv_style_t style_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_checked);
        lv_style_init(&style_pressed);

        lv_style_set_height(&style_base, 60);
        lv_style_set_radius(&style_base, 2);
        lv_style_set_pad_hor(&style_base, 16);
        lv_style_set_bg_opa(&style_base, 255);
        lv_style_set_bg_color(&style_base, lv_color_hex(0x6e6e6e));
        lv_style_set_text_color(&style_base, lv_color_hex(0xffffff));
        lv_style_set_text_font(&style_base, font_inter_24);
        lv_style_set_bg_opa(&style_checked, 200);
        lv_style_set_bg_opa(&style_pressed, 255);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "wp_button_#");
        lv_subject_add_observer_obj(sb_system_theme_color, wp_button_container_0_style_bg_color_binding_cb, container_0, NULL);
        lv_subject_add_observer_obj(sb_system_theme_color, wp_button_container_0_style_bg_color_binding_cb_2, container_0, NULL);

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_checked, LV_STATE_CHECKED);
        lv_obj_add_style(container_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_label_set_text(lv_label_0, text);
        lv_label_set_translation_tag(lv_label_0, text);
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);

        lv_obj_add_event_cb(container_0, wp_button_events_cb, LV_EVENT_CLICKED, (void *)user_data);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wp_button_container_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), LV_STATE_PRESSED);
}

static void wp_button_container_0_style_bg_color_binding_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), LV_STATE_CHECKED);
}

