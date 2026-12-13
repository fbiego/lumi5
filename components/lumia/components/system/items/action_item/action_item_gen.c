/**
 * @file action_item_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "action_item_gen.h"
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

static lv_style_t * action_item_style_landscape_ref; /* set in create(), read by a binding callback */
static void action_item_container_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void action_item_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * action_item_create(lv_obj_t * parent, const void * icon, const char * text)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_landscape;
    static lv_style_t style_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_landscape);
        lv_style_init(&style_pressed);

        lv_style_set_width(&style_base, 160);
        lv_style_set_height(&style_base, 100);
        lv_style_set_bg_opa(&style_base, 255);
        lv_style_set_bg_color(&style_base, lv_color_hex(0x727272));
        lv_style_set_text_color(&style_base, lv_color_hex(0xffffff));
        lv_style_set_text_font(&style_base, font_inter_24);
        lv_style_set_pad_all(&style_base, 10);
        lv_style_set_width(&style_landscape, 142);
        lv_style_set_height(&style_landscape, 90);
        lv_style_set_pad_all(&style_landscape, 8);
        lv_style_set_bg_color(&style_pressed, lv_color_hex(0xb0b0b0));
        lv_style_set_bg_opa(&style_pressed, 150);
        lv_style_set_translate_x(&style_pressed, 1);
        lv_style_set_translate_y(&style_pressed, 1);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "action_item_#");
        lv_obj_set_checkable(container_0, true);
        lv_subject_add_observer_obj(sb_system_theme_color, action_item_container_0_style_bg_color_binding_cb, container_0, NULL);

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(container_0, &style_landscape, 0);
        action_item_style_landscape_ref = &style_landscape;
        lv_subject_add_observer_obj(sb_system_orientation, action_item_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_t * a1_image_0 = a1_image_create(container_0);
        lv_image_set_src(a1_image_0, icon);

        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_label_set_text(lv_label_0, text);
        lv_label_set_translation_tag(lv_label_0, text);
        lv_obj_set_width(lv_label_0, lv_pct(100));
        lv_label_set_long_mode(lv_label_0, LV_LABEL_LONG_MODE_CLIP);
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_LEFT);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void action_item_container_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), LV_STATE_CHECKED);
}

static void action_item_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, action_item_style_landscape_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

