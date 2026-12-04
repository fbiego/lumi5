/**
 * @file wifi_tem_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wifi_tem_gen.h"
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

static lv_style_t * wifi_tem_style_text_grey_ref; /* set in create(), read by a binding callback */
static lv_style_t * wifi_tem_style_text_dark_ref; /* set in create(), read by a binding callback */
static void wifi_tem_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wifi_tem_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wifi_tem_create(lv_obj_t * parent, const char * text, bool open)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_pressed);

        lv_style_set_bg_opa(&style_base, 200);
        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, 72);
        lv_style_set_layout(&style_base, LV_LAYOUT_FLEX);
        lv_style_set_pad_hor(&style_base, 16);
        lv_style_set_bg_color(&style_base, lv_color_hex(0x222222));
        lv_style_set_flex_cross_place(&style_base, LV_FLEX_ALIGN_CENTER);
        lv_style_set_flex_track_place(&style_base, LV_FLEX_ALIGN_CENTER);
        lv_style_set_text_font(&style_base, font_inter_36);
        lv_style_set_bg_color(&style_pressed, lv_color_hex(0xe1e1e1));
        lv_style_set_bg_opa(&style_pressed, 150);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "wifi_tem_#");

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(container_0, &style_text_grey, 0);
        wifi_tem_style_text_grey_ref = &style_text_grey;
        lv_subject_add_observer_obj(sb_system_theme, wifi_tem_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_text_dark, 0);
        wifi_tem_style_text_dark_ref = &style_text_dark;
        lv_subject_add_observer_obj(sb_system_theme, wifi_tem_container_0_style_enabled_cb_2, container_0, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(container_0);
        lv_label_set_text(lv_label_0, text);
        lv_obj_set_flex_grow(lv_label_0, 1);

        lv_obj_t * themed_image_0 = themed_image_create(container_0);
        lv_image_set_src(themed_image_0, icon_lock);
        lv_obj_set_hidden(themed_image_0, open);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wifi_tem_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wifi_tem_style_text_grey_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void wifi_tem_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wifi_tem_style_text_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

