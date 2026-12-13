/**
 * @file app_preview_row_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "app_preview_row_gen.h"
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

static lv_style_t * app_preview_row_style_row_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_preview_row_style_row_dark_ref; /* set in create(), read by a binding callback */
static void app_preview_row_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void app_preview_row_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * app_preview_row_create(lv_obj_t * parent, const char * title, const char * detail)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_row;
    static lv_style_t style_row_light;
    static lv_style_t style_row_dark;
    static lv_style_t style_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_row);
        lv_style_init(&style_row_light);
        lv_style_init(&style_row_dark);
        lv_style_init(&style_pressed);

        lv_style_set_width(&style_row, lv_pct(100));
        lv_style_set_height(&style_row, LV_SIZE_CONTENT);
        lv_style_set_layout(&style_row, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_row, LV_FLEX_FLOW_COLUMN);
        lv_style_set_pad_all(&style_row, 16);
        lv_style_set_pad_row(&style_row, 6);
        lv_style_set_bg_opa(&style_row, 255);
        lv_style_set_bg_color(&style_row_light, lv_color_hex(0xeeeeee));
        lv_style_set_bg_color(&style_row_dark, lv_color_hex(0x242424));
        lv_style_set_bg_color(&style_pressed, lv_color_hex(0x7c7c7c));
        lv_style_set_bg_opa(&style_pressed, 150);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "app_preview_row_#");
        lv_obj_set_scrollable(container_0, false);

        lv_obj_add_style(container_0, &style_row, 0);
        lv_obj_add_style(container_0, &style_row_light, 0);
        app_preview_row_style_row_light_ref = &style_row_light;
        lv_subject_add_observer_obj(sb_system_theme, app_preview_row_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_row_dark, 0);
        app_preview_row_style_row_dark_ref = &style_row_dark;
        lv_subject_add_observer_obj(sb_system_theme, app_preview_row_container_0_style_enabled_cb_2, container_0, NULL);
        lv_obj_add_style(container_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_t * wp_title_0 = wp_title_create(container_0);
        lv_label_set_text(wp_title_0, title);
        lv_label_set_translation_tag(wp_title_0, title);

        lv_obj_t * wp_text_0 = wp_text_create(container_0);
        lv_label_set_text(wp_text_0, detail);
        lv_label_set_translation_tag(wp_text_0, detail);
        lv_obj_set_width(wp_text_0, lv_pct(100));
        lv_label_set_long_mode(wp_text_0, LV_LABEL_LONG_MODE_SCROLL_CIRCULAR);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void app_preview_row_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_preview_row_style_row_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void app_preview_row_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_preview_row_style_row_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

