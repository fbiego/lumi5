/**
 * @file clock_item_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "clock_item_gen.h"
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

static void clock_item_column_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * clock_item_create(lv_obj_t * parent, const char * time, const char * location)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_width(&style_base, 480);
        lv_style_set_bg_opa(&style_base, 255);
        lv_style_set_pad_all(&style_base, 16);
        lv_style_set_text_color(&style_base, lv_color_hex(0xffffff));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * column_0 = column_create(parent);
        lv_obj_set_name_static(column_0, "clock_item_#");
        lv_subject_add_observer_obj(sb_system_theme_color, clock_item_column_0_style_bg_color_binding_cb, column_0, NULL);

        lv_obj_add_style(column_0, &style_base, 0);
        lv_obj_t * lv_label_0 = lv_label_create(column_0);
        lv_obj_set_width(lv_label_0, lv_pct(100));
        lv_label_set_long_mode(lv_label_0, LV_LABEL_LONG_MODE_CLIP);
        lv_obj_set_style_text_font(lv_label_0, font_inter_96, 0);
        lv_label_set_text(lv_label_0, time);

        lv_obj_t * lv_label_1 = lv_label_create(column_0);
        lv_obj_set_width(lv_label_1, lv_pct(100));
        lv_label_set_long_mode(lv_label_1, LV_LABEL_LONG_MODE_SCROLL_CIRCULAR);
        lv_obj_set_style_text_font(lv_label_1, font_inter_42, 0);
        lv_label_set_text(lv_label_1, location);

        the_root = column_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void clock_item_column_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

