/**
 * @file home_tile_wide_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "home_tile_wide_gen.h"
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

static lv_style_t * home_tile_wide_style_expanded_ref; /* set in create(), read by a binding callback */
static void home_tile_wide_container_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_tile_wide_container_0_style_bg_opa_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_tile_wide_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * home_tile_wide_create(lv_obj_t * parent, const void * icon, const char * text, const char * app)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_expanded;
    static lv_style_t style_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_expanded);
        lv_style_init(&style_pressed);

        lv_style_set_width(&style_base, 455);
        lv_style_set_height(&style_base, 220);
        lv_style_set_pad_all(&style_base, 10);
        lv_style_set_text_color(&style_base, lv_color_hex(0xffffff));
        lv_style_set_text_font(&style_base, font_inter_24);
        lv_style_set_width(&style_expanded, 491);
        lv_style_set_height(&style_expanded, 238);
        lv_style_set_bg_color(&style_pressed, lv_color_hex(0xb9b9b9));
        lv_style_set_bg_opa(&style_pressed, 150);
        lv_style_set_translate_x(&style_pressed, 1);
        lv_style_set_translate_y(&style_pressed, 1);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "home_tile_wide_#");
        lv_subject_add_observer_obj(sb_system_theme_color, home_tile_wide_container_0_style_bg_color_binding_cb, container_0, NULL);
        lv_subject_add_observer_obj(sb_home_tile_opa, home_tile_wide_container_0_style_bg_opa_binding_cb, container_0, NULL);

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_expanded, 0);
        home_tile_wide_style_expanded_ref = &style_expanded;
        lv_subject_add_observer_obj(sb_home_tile_expand, home_tile_wide_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_t * a1_image_0 = a1_image_create(container_0);
        lv_image_set_src(a1_image_0, icon);
        lv_obj_set_align(a1_image_0, LV_ALIGN_CENTER);

        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_obj_set_width(lv_label_0, lv_pct(100));
        lv_label_set_text(lv_label_0, text);
        lv_label_set_translation_tag(lv_label_0, text);
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_LEFT);
        lv_label_set_long_mode(lv_label_0, LV_LABEL_LONG_MODE_SCROLL_CIRCULAR);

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

static void home_tile_wide_container_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void home_tile_wide_container_0_style_bg_opa_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_opa(obj, lv_subject_get_int(sb_home_tile_opa), 0);
}

static void home_tile_wide_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_tile_wide_style_expanded_ref, 0, lv_subject_get_int(sb_home_tile_expand) == 1);
}

