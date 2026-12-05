/**
 * @file message_title_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "message_title_gen.h"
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

static lv_style_t * message_title_style_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * message_title_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * message_title_style_base_dark_ref; /* set in create(), read by a binding callback */
static void message_title_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void message_title_settings_back_button_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void message_title_container_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void message_title_container_1_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * message_title_create(lv_obj_t * parent, const void * icon, const char * text)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_dark;
    static lv_style_t style_icon_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_dark);
        lv_style_init(&style_icon_pressed);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, 180);
        lv_style_set_bg_color(&style_base, lv_color_hex(0x575757));
        lv_style_set_bg_opa(&style_base, 255);
        lv_style_set_layout(&style_base, LV_LAYOUT_FLEX);
        lv_style_set_text_color(&style_base, lv_color_hex3(0xfff));
        lv_style_set_text_font(&style_base, font_inter_42);
        lv_style_set_pad_all(&style_base, 30);
        lv_style_set_pad_column(&style_base, 30);
        lv_style_set_pad_bottom(&style_base, 16);
        lv_style_set_flex_cross_place(&style_base, LV_FLEX_ALIGN_CENTER);
        lv_style_set_flex_track_place(&style_base, LV_FLEX_ALIGN_END);
        lv_style_set_bg_color(&style_dark, lv_color_hex(0x323232));
        lv_style_set_bg_color(&style_icon_pressed, lv_color_hex(0xffffff));
        lv_style_set_bg_opa(&style_icon_pressed, 0);
        lv_style_set_image_recolor(&style_icon_pressed, lv_color_hex(0xa0a0a0));
        lv_style_set_image_recolor_opa(&style_icon_pressed, 200);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "message_title_#");

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_dark, 0);
        message_title_style_dark_ref = &style_dark;
        lv_subject_add_observer_obj(sb_system_theme, message_title_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_t * settings_back_button = a1_image_create(container_0);
        lv_obj_set_name(settings_back_button, "settings_back_button");
        lv_image_set_src(settings_back_button, icon_back);
        lv_obj_set_clickable(settings_back_button, true);
        lv_subject_add_observer_obj(sb_system_orientation, message_title_settings_back_button_hidden_binding_cb, settings_back_button, NULL);
        lv_obj_add_style(settings_back_button, &style_icon_pressed, LV_STATE_PRESSED);

        lv_obj_t * container_1 = container_create(container_0);
        lv_obj_set_width(container_1, 100);
        lv_obj_set_height(container_1, 100);
        lv_obj_set_style_radius(container_1, 50, 0);
        lv_obj_set_style_bg_opa(container_1, 50, 0);
        lv_obj_add_style(container_1, &style_base_light, 0);
        message_title_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, message_title_container_1_style_enabled_cb, container_1, NULL);
        lv_obj_add_style(container_1, &style_base_dark, 0);
        message_title_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, message_title_container_1_style_enabled_cb_2, container_1, NULL);
        lv_obj_t * themed_dark_image_0 = themed_dark_image_create(container_1);
        lv_image_set_src(themed_dark_image_0, icon);
        lv_obj_set_style_image_recolor_opa(themed_dark_image_0, 255, 0);
        lv_obj_set_align(themed_dark_image_0, LV_ALIGN_CENTER);

        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_label_set_text(lv_label_0, text);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void message_title_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, message_title_style_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void message_title_settings_back_button_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_system_orientation) == 1);
}

static void message_title_container_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, message_title_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void message_title_container_1_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, message_title_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

