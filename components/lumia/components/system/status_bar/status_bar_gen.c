/**
 * @file status_bar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "status_bar_gen.h"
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

static lv_style_t * status_bar_style_text_grey_ref; /* set in create(), read by a binding callback */
static lv_style_t * status_bar_style_text_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * status_bar_style_landscape_right_pad_ref; /* set in create(), read by a binding callback */
static void status_bar_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_bar_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void status_bar_container_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void status_bar_themed_image_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_bar_themed_image_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_bar_themed_image_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_bar_themed_image_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_bar_themed_image_4_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_bar_lv_label_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * status_bar_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_cont;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_cont);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, 80);
        lv_style_set_pad_column(&style_base, 10);
        lv_style_set_pad_hor(&style_base, 15);
        lv_style_set_text_font(&style_base, font_inter_36);
        lv_style_set_layout(&style_base, LV_LAYOUT_FLEX);
        lv_style_set_flex_cross_place(&style_base, LV_FLEX_ALIGN_CENTER);
        lv_style_set_flex_track_place(&style_base, LV_FLEX_ALIGN_CENTER);
        lv_style_set_flex_main_place(&style_base, LV_FLEX_ALIGN_END);
        lv_style_set_layout(&style_cont, LV_LAYOUT_FLEX);
        lv_style_set_flex_grow(&style_cont, 1);
        lv_style_set_pad_column(&style_cont, 10);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "status_bar_#");
        lv_obj_set_scrollable(container_0, false);

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_text_grey, 0);
        status_bar_style_text_grey_ref = &style_text_grey;
        lv_subject_add_observer_obj(sb_system_theme, status_bar_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_text_dark, 0);
        status_bar_style_text_dark_ref = &style_text_dark;
        lv_subject_add_observer_obj(sb_system_theme, status_bar_container_0_style_enabled_cb_2, container_0, NULL);
        lv_obj_add_style(container_0, &style_landscape_right_pad, 0);
        status_bar_style_landscape_right_pad_ref = &style_landscape_right_pad;
        lv_subject_add_observer_obj(sb_system_pad_right, status_bar_container_0_style_enabled_cb_3, container_0, NULL);
        lv_obj_t * container_1 = container_create(container_0);
        lv_obj_add_style(container_1, &style_cont, 0);
        lv_obj_t * themed_image_0 = themed_image_create(container_1);
        lv_image_set_src(themed_image_0, icon_wifi);
        lv_subject_add_observer_obj(sb_wifi_connected, status_bar_themed_image_0_hidden_binding_cb, themed_image_0, NULL);

        lv_obj_t * themed_image_1 = themed_image_create(container_1);
        lv_image_set_src(themed_image_1, icon_bluetooth);
        lv_subject_add_observer_obj(sb_system_bluetooth, status_bar_themed_image_1_hidden_binding_cb, themed_image_1, NULL);

        lv_obj_t * themed_image_2 = themed_image_create(container_1);
        lv_image_set_src(themed_image_2, icon_espnow);
        lv_subject_add_observer_obj(sb_system_espnow_enabled, status_bar_themed_image_2_hidden_binding_cb, themed_image_2, NULL);

        lv_obj_t * themed_image_3 = themed_image_create(container_1);
        lv_image_set_src(themed_image_3, icon_airplane);
        lv_subject_add_observer_obj(sb_system_airplane, status_bar_themed_image_3_hidden_binding_cb, themed_image_3, NULL);

        lv_obj_t * themed_image_4 = themed_image_create(container_0);
        lv_image_set_src(themed_image_4, icon_notification);
        lv_subject_add_observer_obj(sb_notification_count, status_bar_themed_image_4_hidden_binding_cb, themed_image_4, NULL);

        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_label_bind_text(lv_label_0, sb_battery_percent, "%d%%");
        lv_obj_set_style_text_font(lv_label_0, font_inter_24, 0);
        lv_subject_add_observer_obj(sb_status_view_visible, status_bar_lv_label_0_hidden_binding_cb, lv_label_0, NULL);

        battery_bar_create(container_0);

        lv_obj_t * lv_label_1 = lv_label_create(container_0);
        lv_label_bind_text(lv_label_1, sb_system_time, NULL);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void status_bar_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_bar_style_text_grey_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void status_bar_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_bar_style_text_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void status_bar_container_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_bar_style_landscape_right_pad_ref, 0, lv_subject_get_int(sb_system_pad_right) == 1);
}

static void status_bar_themed_image_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_wifi_connected) == 0);
}

static void status_bar_themed_image_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_system_bluetooth) == 0);
}

static void status_bar_themed_image_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_system_espnow_enabled) == 0);
}

static void status_bar_themed_image_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_system_airplane) == 0);
}

static void status_bar_themed_image_4_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_notification_count) == 0);
}

static void status_bar_lv_label_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_status_view_visible) == 0);
}

