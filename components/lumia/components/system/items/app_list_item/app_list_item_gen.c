/**
 * @file app_list_item_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "app_list_item_gen.h"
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

static lv_style_t * app_list_item_style_text_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_list_item_style_text_dark_ref; /* set in create(), read by a binding callback */
static void app_list_item_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void app_list_item_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void app_list_item_container_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * app_list_item_create(lv_obj_t * parent, const void * icon, const char * text, const char * app)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_icon;
    static lv_style_t style_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_icon);
        lv_style_init(&style_pressed);

        lv_style_set_bg_opa(&style_base, 0);
        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, LV_SIZE_CONTENT);
        lv_style_set_layout(&style_base, LV_LAYOUT_FLEX);
        lv_style_set_pad_column(&style_base, 20);
        lv_style_set_flex_cross_place(&style_base, LV_FLEX_ALIGN_CENTER);
        lv_style_set_text_font(&style_base, font_inter_42);
        lv_style_set_width(&style_icon, 100);
        lv_style_set_height(&style_icon, 100);
        lv_style_set_bg_opa(&style_icon, 255);
        lv_style_set_bg_color(&style_pressed, lv_color_hex(0xe1e1e1));
        lv_style_set_bg_opa(&style_pressed, 150);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "app_list_item_#");

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(container_0, &style_text_light, 0);
        app_list_item_style_text_light_ref = &style_text_light;
        lv_subject_add_observer_obj(sb_system_theme, app_list_item_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_text_dark, 0);
        app_list_item_style_text_dark_ref = &style_text_dark;
        lv_subject_add_observer_obj(sb_system_theme, app_list_item_container_0_style_enabled_cb_2, container_0, NULL);
        lv_obj_t * container_1 = container_create(container_0);
        lv_obj_set_clickable(container_1, false);
        lv_subject_add_observer_obj(sb_system_theme_color, app_list_item_container_1_style_bg_color_binding_cb, container_1, NULL);
        lv_obj_add_style(container_1, &style_icon, 0);
        lv_obj_t * a1_image_0 = a1_image_create(container_1);
        lv_image_set_src(a1_image_0, icon);
        lv_obj_set_align(a1_image_0, LV_ALIGN_CENTER);

        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_label_set_text(lv_label_0, text);
        lv_label_set_translation_tag(lv_label_0, text);

        lv_obj_add_event_cb(container_0, app_launch_event_cb, LV_EVENT_CLICKED, (void *)app);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void app_list_item_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_list_item_style_text_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void app_list_item_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_list_item_style_text_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void app_list_item_container_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

