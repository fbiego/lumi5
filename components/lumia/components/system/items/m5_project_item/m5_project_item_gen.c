/**
 * @file m5_project_item_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "m5_project_item_gen.h"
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

static void m5_project_item_column_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * m5_project_item_create(lv_obj_t * parent, int32_t comments, int32_t likes, int32_t downloads, const char * project, const char * description, const char * category, const char * developer, const char * version)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_pad_all(&style_base, 16);
        lv_style_set_pad_row(&style_base, 8);
        lv_style_set_bg_opa(&style_base, 255);
        lv_style_set_text_color(&style_base, lv_color_hex(0xffffff));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];

        lv_obj_t * column_0 = column_create(parent);
        lv_obj_set_name_static(column_0, "m5_project_item_#");
        lv_subject_add_observer_obj(sb_system_theme_color, m5_project_item_column_0_style_bg_color_binding_cb, column_0, NULL);

        lv_obj_add_style(column_0, &style_base, 0);
        lv_obj_t * lv_label_0 = lv_label_create(column_0);
        lv_obj_set_width(lv_label_0, lv_pct(100));
        lv_label_set_text(lv_label_0, project);
        lv_obj_set_style_text_font(lv_label_0, font_inter_42, 0);

        lv_obj_t * lv_label_1 = lv_label_create(column_0);
        lv_obj_set_width(lv_label_1, lv_pct(100));
        lv_label_set_text(lv_label_1, description);
        lv_obj_set_style_text_font(lv_label_1, font_inter_24, 0);

        lv_obj_t * lv_label_2 = lv_label_create(column_0);
        lv_obj_set_width(lv_label_2, lv_pct(100));
        lv_label_set_text(lv_label_2, category);
        lv_obj_set_style_text_font(lv_label_2, font_inter_24, 0);

        lv_obj_t * row_0 = row_create(column_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_set_style_pad_top(row_0, 16, 0);
        lv_obj_set_style_text_font(row_0, font_inter_24, 0);
        lv_obj_t * lv_label_3 = lv_label_create(row_0);
        lv_obj_set_flex_grow(lv_label_3, 1);
        lv_obj_set_style_text_align(lv_label_3, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_text(lv_label_3, developer);

        lv_obj_t * lv_label_4 = lv_label_create(row_0);
        lv_obj_set_flex_grow(lv_label_4, 1);
        lv_obj_set_style_text_align(lv_label_4, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_text(lv_label_4, version);

        lv_obj_t * row_1 = row_create(column_0);
        lv_obj_set_width(row_1, lv_pct(100));
        lv_obj_set_style_pad_top(row_1, 16, 0);
        lv_obj_set_style_text_font(row_1, font_inter_24, 0);
        lv_obj_t * lv_label_5 = lv_label_create(row_1);
        lv_obj_set_flex_grow(lv_label_5, 1);
        lv_obj_set_style_text_align(lv_label_5, LV_TEXT_ALIGN_CENTER, 0);
        lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d", (int)(comments));
        lv_label_set_text(lv_label_5, eval_buf_1);

        lv_obj_t * lv_label_6 = lv_label_create(row_1);
        lv_obj_set_flex_grow(lv_label_6, 1);
        lv_obj_set_style_text_align(lv_label_6, LV_TEXT_ALIGN_CENTER, 0);
        lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d", (int)(likes));
        lv_label_set_text(lv_label_6, eval_buf_1);

        lv_obj_t * lv_label_7 = lv_label_create(row_1);
        lv_obj_set_flex_grow(lv_label_7, 1);
        lv_obj_set_style_text_align(lv_label_7, LV_TEXT_ALIGN_CENTER, 0);
        lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d", (int)(downloads));
        lv_label_set_text(lv_label_7, eval_buf_1);

        the_root = column_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void m5_project_item_column_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

