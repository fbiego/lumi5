/**
 * @file notification_item_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "notification_item_gen.h"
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

static lv_style_t * notification_item_style_text_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * notification_item_style_text_dark_ref; /* set in create(), read by a binding callback */
static void notification_item_column_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void notification_item_column_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void notification_item_container_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * notification_item_create(lv_obj_t * parent, const void * icon, const char * app, const char * title, const char * text, const char * time)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_icon;
    static lv_style_t style_pressed;
    static lv_style_t style_unchecked;
    static lv_style_t style_checked;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_icon);
        lv_style_init(&style_pressed);
        lv_style_init(&style_unchecked);
        lv_style_init(&style_checked);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_pad_row(&style_base, 8);
        lv_style_set_pad_all(&style_base, 8);
        lv_style_set_width(&style_icon, 80);
        lv_style_set_height(&style_icon, 80);
        lv_style_set_bg_opa(&style_icon, 255);
        lv_style_set_bg_opa(&style_pressed, 150);
        lv_style_set_width(&style_unchecked, LV_SIZE_CONTENT);
        lv_style_set_width(&style_checked, lv_pct(100));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * column_0 = column_create(parent);
        lv_obj_set_name_static(column_0, "notification_item_#");

        lv_obj_add_style(column_0, &style_base, 0);
        lv_obj_add_style(column_0, &style_text_light, 0);
        notification_item_style_text_light_ref = &style_text_light;
        lv_subject_add_observer_obj(sb_system_theme, notification_item_column_0_style_enabled_cb, column_0, NULL);
        lv_obj_add_style(column_0, &style_text_dark, 0);
        notification_item_style_text_dark_ref = &style_text_dark;
        lv_subject_add_observer_obj(sb_system_theme, notification_item_column_0_style_enabled_cb_2, column_0, NULL);
        lv_obj_t * row_0 = row_create(column_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_set_style_text_font(row_0, font_inter_42, 0);
        lv_obj_set_style_flex_cross_place(row_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_add_style(row_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_t * container_0 = container_create(row_0);
        lv_obj_set_clickable(container_0, false);
        lv_subject_add_observer_obj(sb_system_theme_color, notification_item_container_0_style_bg_color_binding_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_icon, 0);
        lv_obj_t * a1_image_0 = a1_image_create(container_0);
        lv_image_set_src(a1_image_0, icon);
        lv_obj_set_align(a1_image_0, LV_ALIGN_CENTER);
        lv_image_set_scale_x(a1_image_0, 200);
        lv_image_set_scale_y(a1_image_0, 200);

        lv_obj_t * lv_label_0 = lv_label_create(row_0);
        lv_label_set_text(lv_label_0, app);

        lv_obj_t * row_1 = row_create(column_0);
        lv_obj_set_width(row_1, lv_pct(100));
        lv_obj_set_state_trickle(row_1, true);
        lv_obj_set_checkable(row_1, true);
        lv_obj_add_style(row_1, &style_pressed, LV_STATE_PRESSED);
        lv_obj_t * column_1 = column_create(row_1);
        lv_obj_set_flex_grow(column_1, 1);
        lv_obj_set_style_pad_row(column_1, 8, 0);
        lv_obj_set_style_pad_column(column_1, 8, 0);
        lv_obj_set_clickable(column_1, false);
        lv_obj_set_state_trickle(column_1, true);
        lv_obj_t * wp_title_0 = wp_title_create(column_1);
        lv_label_set_text(wp_title_0, title);
        lv_obj_set_style_text_font(wp_title_0, font_inter_36, 0);
        lv_label_set_long_mode(wp_title_0, LV_LABEL_LONG_MODE_CLIP);

        lv_obj_t * wp_text_0 = wp_text_create(column_1);
        lv_label_set_text(wp_text_0, text);
        lv_obj_set_style_text_opa(wp_text_0, 150, 0);
        lv_obj_add_style(wp_text_0, &style_unchecked, 0);
        lv_obj_add_style(wp_text_0, &style_checked, LV_STATE_CHECKED);

        lv_obj_t * lv_label_1 = lv_label_create(row_1);
        lv_label_set_text(lv_label_1, time);
        lv_obj_set_style_text_font(lv_label_1, font_inter_24, 0);
        lv_obj_set_style_text_opa(lv_label_1, 150, 0);

        the_root = column_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void notification_item_column_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, notification_item_style_text_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void notification_item_column_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, notification_item_style_text_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void notification_item_container_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

