/**
 * @file message_text_item_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "message_text_item_gen.h"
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

static void message_text_item_column_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * message_text_item_create(lv_obj_t * parent, const char * message, const char * time, bool received)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_base_end;
    static lv_style_t style_cont;
    static lv_style_t style_cont_2;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_base_end);
        lv_style_init(&style_cont);
        lv_style_init(&style_cont_2);

        lv_style_set_layout(&style_base, LV_LAYOUT_FLEX);
        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_flex_main_place(&style_base, LV_FLEX_ALIGN_END);
        lv_style_set_flex_main_place(&style_base_end, LV_FLEX_ALIGN_START);
        lv_style_set_width(&style_cont, 450);
        lv_style_set_bg_opa(&style_cont, 255);
        lv_style_set_pad_all(&style_cont, 8);
        lv_style_set_pad_row(&style_cont, 8);
        lv_style_set_text_color(&style_cont, lv_color_hex(0xffffff));
        lv_style_set_flex_cross_place(&style_cont, LV_FLEX_ALIGN_END);
        lv_style_set_bg_opa(&style_cont_2, 200);
        lv_style_set_flex_cross_place(&style_cont_2, LV_FLEX_ALIGN_START);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "message_text_item_#");

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_add_style(container_0, &style_base_end, 0);
        lv_obj_set_style_enabled(container_0, &style_base_end, 0, received);
        lv_obj_t * column_0 = column_create(container_0);
        lv_subject_add_observer_obj(sb_system_theme_color, message_text_item_column_0_style_bg_color_binding_cb, column_0, NULL);
        lv_obj_add_style(column_0, &style_cont, 0);
        lv_obj_add_style(column_0, &style_cont_2, 0);
        lv_obj_set_style_enabled(column_0, &style_cont_2, 0, received);
        lv_obj_t * lv_label_0 = lv_label_create(column_0);
        lv_obj_set_width(lv_label_0, lv_pct(100));
        lv_obj_set_style_text_font(lv_label_0, font_inter_36, 0);
        lv_label_set_text(lv_label_0, message);

        lv_obj_t * lv_label_1 = lv_label_create(column_0);
        lv_obj_set_style_text_font(lv_label_1, font_inter_24, 0);
        lv_label_set_text(lv_label_1, time);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void message_text_item_column_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

