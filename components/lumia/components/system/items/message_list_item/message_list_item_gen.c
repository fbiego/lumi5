/**
 * @file message_list_item_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "message_list_item_gen.h"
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

static lv_style_t * message_list_item_style_checked_ref; /* set in create(), read by a binding callback */
static lv_style_t * message_list_item_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * message_list_item_style_base_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * message_list_item_style_text_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * message_list_item_style_text_dark_ref; /* set in create(), read by a binding callback */
static void message_list_item_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void message_list_item_container_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void message_list_item_container_1_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void message_list_item_container_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void message_list_item_container_2_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void message_list_item_lv_label_0_style_text_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void message_list_item_lv_label_1_style_text_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * message_list_item_create(lv_obj_t * parent, const void * icon, const char * title, const char * label, bool unread)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_pressed;
    static lv_style_t style_checked;
    static lv_style_t style_text;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_pressed);
        lv_style_init(&style_checked);
        lv_style_init(&style_text);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, 110);
        lv_style_set_pad_all(&style_base, 16);
        lv_style_set_pad_hor(&style_base, 36);
        lv_style_set_pad_column(&style_base, 16);
        lv_style_set_layout(&style_base, LV_LAYOUT_FLEX);
        lv_style_set_flex_track_place(&style_base, LV_FLEX_ALIGN_CENTER);
        lv_style_set_flex_cross_place(&style_base, LV_FLEX_ALIGN_CENTER);
        lv_style_set_bg_color(&style_pressed, lv_color_hex(0xe1e1e1));
        lv_style_set_bg_opa(&style_pressed, 150);
        lv_style_set_bg_color(&style_checked, lv_color_hex(0xe1e1e1));
        lv_style_set_bg_opa(&style_checked, 100);
        lv_style_set_layout(&style_text, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_text, LV_FLEX_FLOW_COLUMN);
        lv_style_set_text_font(&style_text, font_inter_36);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "message_list_item_#");
        lv_obj_set_checkable(container_0, true);
        lv_obj_set_radio_button(container_0, true);
        lv_obj_set_scrollable(container_0, false);

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(container_0, &style_checked, LV_STATE_CHECKED);
        message_list_item_style_checked_ref = &style_checked;
        lv_subject_add_observer_obj(sb_system_orientation, message_list_item_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_t * container_1 = container_create(container_0);
        lv_obj_set_width(container_1, 100);
        lv_obj_set_height(container_1, 100);
        lv_obj_set_style_radius(container_1, 50, 0);
        lv_obj_set_style_bg_opa(container_1, 50, 0);
        lv_obj_add_style(container_1, &style_base_light, 0);
        message_list_item_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, message_list_item_container_1_style_enabled_cb, container_1, NULL);
        lv_obj_add_style(container_1, &style_base_dark, 0);
        message_list_item_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, message_list_item_container_1_style_enabled_cb_2, container_1, NULL);
        lv_obj_t * themed_dark_image_0 = themed_dark_image_create(container_1);
        lv_image_set_src(themed_dark_image_0, icon);
        lv_obj_set_style_image_recolor_opa(themed_dark_image_0, 255, 0);
        lv_obj_set_align(themed_dark_image_0, LV_ALIGN_CENTER);

        lv_obj_t * container_2 = container_create(container_0);
        lv_obj_set_clickable(container_2, false);
        lv_obj_add_style(container_2, &style_text, 0);
        lv_obj_add_style(container_2, &style_text_light, 0);
        message_list_item_style_text_light_ref = &style_text_light;
        lv_subject_add_observer_obj(sb_system_theme, message_list_item_container_2_style_enabled_cb, container_2, NULL);
        lv_obj_add_style(container_2, &style_text_dark, 0);
        message_list_item_style_text_dark_ref = &style_text_dark;
        lv_subject_add_observer_obj(sb_system_theme, message_list_item_container_2_style_enabled_cb_2, container_2, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(container_2);
        lv_label_set_text(lv_label_0, title);
        lv_subject_add_observer_obj(sb_system_theme_color, message_list_item_lv_label_0_style_text_color_binding_cb, lv_label_0, NULL);
        lv_obj_set_checked(lv_label_0, unread);

        lv_obj_t * lv_label_1 = lv_label_create(container_2);
        lv_label_set_text(lv_label_1, label);
        lv_obj_set_style_text_font(lv_label_1, font_inter_24, 0);
        lv_subject_add_observer_obj(sb_system_theme_color, message_list_item_lv_label_1_style_text_color_binding_cb, lv_label_1, NULL);
        lv_obj_set_checked(lv_label_1, unread);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void message_list_item_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, message_list_item_style_checked_ref, LV_STATE_CHECKED, lv_subject_get_int(sb_system_orientation) == 1);
}

static void message_list_item_container_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, message_list_item_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void message_list_item_container_1_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, message_list_item_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void message_list_item_container_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, message_list_item_style_text_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void message_list_item_container_2_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, message_list_item_style_text_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void message_list_item_lv_label_0_style_text_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_text_color(obj, lv_subject_get_color(sb_system_theme_color), LV_STATE_CHECKED);
}

static void message_list_item_lv_label_1_style_text_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_text_color(obj, lv_subject_get_color(sb_system_theme_color), LV_STATE_CHECKED);
}

