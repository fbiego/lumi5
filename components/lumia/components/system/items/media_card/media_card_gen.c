/**
 * @file media_card_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "media_card_gen.h"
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

static lv_style_t * media_card_style_landscape_ref; /* set in create(), read by a binding callback */
static lv_style_t * media_card_style_text_grey_ref; /* set in create(), read by a binding callback */
static lv_style_t * media_card_style_text_dark_ref; /* set in create(), read by a binding callback */
static void media_card_column_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void media_card_column_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void media_card_column_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void media_card_column_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void media_card_image_button_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void media_card_image_button_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * media_card_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_landscape;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_landscape);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_pad_row(&style_base, 8);
        lv_style_set_width(&style_landscape, 700);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * column_0 = column_create(parent);
        lv_obj_set_name_static(column_0, "media_card_#");
        lv_subject_add_observer_obj(sb_media_state, media_card_column_0_hidden_binding_cb, column_0, NULL);

        lv_obj_add_style(column_0, &style_base, 0);
        lv_obj_add_style(column_0, &style_landscape, 0);
        media_card_style_landscape_ref = &style_landscape;
        lv_subject_add_observer_obj(sb_system_orientation, media_card_column_0_style_enabled_cb, column_0, NULL);
        lv_obj_add_style(column_0, &style_text_grey, 0);
        media_card_style_text_grey_ref = &style_text_grey;
        lv_subject_add_observer_obj(sb_system_theme, media_card_column_0_style_enabled_cb_2, column_0, NULL);
        lv_obj_add_style(column_0, &style_text_dark, 0);
        media_card_style_text_dark_ref = &style_text_dark;
        lv_subject_add_observer_obj(sb_system_theme, media_card_column_0_style_enabled_cb_3, column_0, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(column_0);
        lv_obj_set_width(lv_label_0, lv_pct(100));
        lv_obj_set_style_text_align(lv_label_0, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_long_mode(lv_label_0, LV_LABEL_LONG_MODE_SCROLL_CIRCULAR);
        lv_obj_set_style_text_font(lv_label_0, font_inter_36, 0);
        lv_label_bind_text(lv_label_0, sb_media_track, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(column_0);
        lv_obj_set_width(lv_label_1, lv_pct(100));
        lv_obj_set_style_text_align(lv_label_1, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_long_mode(lv_label_1, LV_LABEL_LONG_MODE_SCROLL_CIRCULAR);
        lv_obj_set_style_text_font(lv_label_1, font_inter_36, 0);
        lv_label_bind_text(lv_label_1, sb_media_artist, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(column_0);
        lv_obj_set_width(lv_label_2, lv_pct(100));
        lv_label_set_long_mode(lv_label_2, LV_LABEL_LONG_MODE_SCROLL_CIRCULAR);
        lv_obj_set_style_text_align(lv_label_2, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_style_text_font(lv_label_2, font_inter_24, 0);
        lv_label_bind_text(lv_label_2, sb_media_app, NULL);

        wp_slider_create(column_0, 0, 100, sb_media_volume);

        lv_obj_t * row_0 = row_create(column_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_set_style_pad_ver(row_0, 16, 0);
        lv_obj_t * image_button_0 = image_button_create(row_0);
        lv_obj_set_flex_grow(image_button_0, 1);
        lv_image_set_src(image_button_0, icon_music_previous);

        lv_obj_t * image_button_1 = image_button_create(row_0);
        lv_obj_set_flex_grow(image_button_1, 1);
        lv_image_set_src(image_button_1, icon_music_play);
        lv_subject_add_observer_obj(sb_media_state, media_card_image_button_1_hidden_binding_cb, image_button_1, NULL);

        lv_obj_t * image_button_2 = image_button_create(row_0);
        lv_obj_set_flex_grow(image_button_2, 1);
        lv_image_set_src(image_button_2, icon_music_pause);
        lv_subject_add_observer_obj(sb_media_state, media_card_image_button_2_hidden_binding_cb, image_button_2, NULL);

        lv_obj_t * image_button_3 = image_button_create(row_0);
        lv_obj_set_flex_grow(image_button_3, 1);
        lv_image_set_src(image_button_3, icon_music_next);

        the_root = column_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void media_card_column_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_media_state) == 0);
}

static void media_card_column_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, media_card_style_landscape_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

static void media_card_column_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, media_card_style_text_grey_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void media_card_column_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, media_card_style_text_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void media_card_image_button_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_media_state) != 1);
}

static void media_card_image_button_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_media_state) != 2);
}

