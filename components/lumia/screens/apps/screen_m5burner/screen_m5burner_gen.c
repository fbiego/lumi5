/**
 * @file screen_m5burner_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_m5burner_gen.h"
#include "../../../lumia.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <subjects>: one per instance, not settable from outside */
    lv_subject_t * split_selection;
} screen_m5burner_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static void screen_m5burner_destroy_instance(screen_m5burner_t * inst);
static void screen_m5burner_delete_cb(lv_event_t * e);
static lv_style_t * screen_m5burner_style_top_pad_ref; /* set in create(), read by a binding callback */
static void screen_m5burner_app_split_view_0_detail_open_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_m5burner_column_1_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_m5burner_column_2_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_m5burner_row_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_m5burner_set_subject_cb(lv_event_t * e);
static void screen_m5burner_row_2_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_m5burner_set_subject_cb_2(lv_event_t * e);
static void screen_m5burner_row_3_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_m5burner_set_subject_cb_3(lv_event_t * e);
static void screen_m5burner_row_4_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_m5burner_set_subject_cb_4(lv_event_t * e);
static void screen_m5burner_app_split_view_0_app_detail_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_m5burner_app_title_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_m5burner_set_subject_cb_5(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_m5burner_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    screen_m5burner_t * inst = lv_malloc(sizeof(screen_m5burner_t));
    lv_memzero(inst, sizeof(screen_m5burner_t));
    inst->split_selection = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(inst->split_selection, 0);
    lv_subject_set_max_value_int(inst->split_selection, 2);
    lv_subject_set_int(inst->split_selection, 0);

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_m5burner_#");
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_split_view_0 = app_split_view_create(lv_obj_0, lv_subject_get_int(inst->split_selection) != 0);
        lv_subject_add_observer_obj(inst->split_selection, screen_m5burner_app_split_view_0_detail_open_binding_cb, app_split_view_0, inst);
        lv_obj_t * app_split_view_0_app_main = app_split_view_get_app_main(app_split_view_0);
        if (app_split_view_0_app_main) {
        app_title_create(app_split_view_0_app_main, img_m5stack_64, "M5Burner Stats");

        lv_obj_t * column_0 = column_create(app_split_view_0_app_main);
        lv_obj_set_width(column_0, lv_pct(100));
        lv_obj_set_flex_grow(column_0, 1);
        lv_obj_set_style_pad_all(column_0, 24, 0);
        lv_obj_t * wp_text_0 = wp_text_create(column_0);
        lv_label_set_text(wp_text_0, "This is an unofficial app that shows stats from \nhttps://burner.m5stack.com/");

        lv_obj_t * row_0 = row_create(column_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_set_style_text_align(row_0, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_t * column_1 = column_create(row_0);
        lv_obj_set_flex_grow(column_1, 1);
        lv_obj_set_style_pad_row(column_1, 0, 0);
        lv_obj_set_style_pad_all(column_1, 8, 0);
        lv_obj_set_style_border_width(column_1, 2, 0);
        lv_subject_add_observer_obj(sb_system_theme_color, screen_m5burner_column_1_style_border_color_binding_cb, column_1, NULL);
        lv_obj_t * wp_title_0 = wp_title_create(column_1);
        lv_label_set_text(wp_title_0, "1203");

        lv_obj_t * wp_text_1 = wp_text_create(column_1);
        lv_label_set_text(wp_text_1, "Firmwares");

        lv_obj_t * column_2 = column_create(row_0);
        lv_obj_set_flex_grow(column_2, 1);
        lv_obj_set_style_pad_row(column_2, 0, 0);
        lv_obj_set_style_pad_all(column_2, 8, 0);
        lv_obj_set_style_border_width(column_2, 2, 0);
        lv_subject_add_observer_obj(sb_system_theme_color, screen_m5burner_column_2_style_border_color_binding_cb, column_2, NULL);
        lv_obj_t * wp_title_1 = wp_title_create(column_2);
        lv_label_set_text(wp_title_1, "450");

        lv_obj_t * wp_text_2 = wp_text_create(column_2);
        lv_label_set_text(wp_text_2, "Developers");

        lv_obj_t * wp_text_3 = wp_text_create(column_0);
        lv_label_set_text(wp_text_3, "Explore Categories");

        lv_obj_t * row_1 = row_create(column_0);
        lv_obj_set_width(row_1, lv_pct(100));
        lv_subject_add_observer_obj(sb_system_theme_color, screen_m5burner_row_1_style_bg_color_binding_cb, row_1, NULL);
        lv_obj_set_style_bg_opa(row_1, 255, 0);
        lv_obj_set_style_pad_all(row_1, 16, 0);
        lv_obj_add_style(row_1, &style_obj_pressed, LV_STATE_PRESSED);
        lv_obj_t * wp_title_2 = wp_title_create(row_1);
        lv_label_set_text(wp_title_2, "Developers");

        lv_obj_add_event_cb(row_1, screen_m5burner_set_subject_cb, LV_EVENT_CLICKED, inst);

        lv_obj_t * row_2 = row_create(column_0);
        lv_obj_set_width(row_2, lv_pct(100));
        lv_subject_add_observer_obj(sb_system_theme_color, screen_m5burner_row_2_style_bg_color_binding_cb, row_2, NULL);
        lv_obj_set_style_bg_opa(row_2, 255, 0);
        lv_obj_set_style_pad_all(row_2, 16, 0);
        lv_obj_add_style(row_2, &style_obj_pressed, LV_STATE_PRESSED);
        lv_obj_t * wp_title_3 = wp_title_create(row_2);
        lv_label_set_text(wp_title_3, "Trending Firmware");

        lv_obj_add_event_cb(row_2, screen_m5burner_set_subject_cb_2, LV_EVENT_CLICKED, inst);

        lv_obj_t * row_3 = row_create(column_0);
        lv_obj_set_width(row_3, lv_pct(100));
        lv_subject_add_observer_obj(sb_system_theme_color, screen_m5burner_row_3_style_bg_color_binding_cb, row_3, NULL);
        lv_obj_set_style_bg_opa(row_3, 255, 0);
        lv_obj_set_style_pad_all(row_3, 16, 0);
        lv_obj_add_style(row_3, &style_obj_pressed, LV_STATE_PRESSED);
        lv_obj_t * wp_title_4 = wp_title_create(row_3);
        lv_label_set_text(wp_title_4, "Tab5 Firmware");

        lv_obj_add_event_cb(row_3, screen_m5burner_set_subject_cb_3, LV_EVENT_CLICKED, inst);

        lv_obj_t * row_4 = row_create(column_0);
        lv_obj_set_width(row_4, lv_pct(100));
        lv_subject_add_observer_obj(sb_system_theme_color, screen_m5burner_row_4_style_bg_color_binding_cb, row_4, NULL);
        lv_obj_set_style_bg_opa(row_4, 255, 0);
        lv_obj_set_style_pad_all(row_4, 16, 0);
        lv_obj_add_style(row_4, &style_obj_pressed, LV_STATE_PRESSED);
        lv_obj_t * wp_title_5 = wp_title_create(row_4);
        lv_label_set_text(wp_title_5, "More from fbiego");

        lv_obj_add_event_cb(row_4, screen_m5burner_set_subject_cb_4, LV_EVENT_CLICKED, inst);
        } else {
        LV_LOG_WARN("`app_main` slot of `app_split_view_0` doesn't exist");
        }

        lv_obj_t * app_split_view_0_app_detail = app_split_view_get_app_detail(app_split_view_0);
        if (app_split_view_0_app_detail) {
        lv_obj_add_style(app_split_view_0_app_detail, &style_top_pad, 0);
        screen_m5burner_style_top_pad_ref = &style_top_pad;
        lv_subject_add_observer_obj(sb_system_orientation, screen_m5burner_app_split_view_0_app_detail_style_enabled_cb, app_split_view_0_app_detail, NULL);
        lv_obj_t * app_title_1 = app_title_create(app_split_view_0_app_detail, img_m5stack_64, "M5Burner Stats");
        lv_subject_add_observer_obj(sb_system_orientation, screen_m5burner_app_title_1_hidden_binding_cb, app_title_1, NULL);
        lv_obj_t * a1_image_0 = a1_image_create(app_title_1);
        lv_image_set_src(a1_image_0, icon_back);
        lv_obj_set_clickable(a1_image_0, true);
        lv_obj_add_style(a1_image_0, &style_icon_pressed, LV_STATE_PRESSED);
        lv_obj_add_event_cb(a1_image_0, screen_m5burner_set_subject_cb_5, LV_EVENT_CLICKED, inst);

        lv_obj_t * column_3 = column_create(app_split_view_0_app_detail);
        lv_obj_set_width(column_3, lv_pct(100));
        lv_obj_set_flex_grow(column_3, 1);
        lv_obj_set_style_pad_all(column_3, 24, 0);
        lv_obj_t * row_5 = row_create(column_3);
        lv_obj_set_width(row_5, lv_pct(100));
        lv_obj_set_style_flex_main_place(row_5, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(row_5, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_t * wp_text_4 = wp_text_create(row_5);
        lv_label_set_text(wp_text_4, "Sort by");

        lv_obj_t * wp_dropdown_0 = wp_dropdown_create(row_5);
        lv_obj_set_width(wp_dropdown_0, lv_pct(30));
        lv_dropdown_set_options(wp_dropdown_0, "Firmware\nLikes\nDownloads");

        m5_dev_item_create(column_3, 2, 15, 3, 376, "fbiego", "https://fbiego.com/");

        m5_dev_item_create(column_3, 2, 15, 3, 376, "fbiego", "https://fbiego.com/");

        m5_dev_item_create(column_3, 2, 15, 3, 376, "fbiego", "https://fbiego.com/");

        m5_dev_item_create(column_3, 2, 15, 3, 376, "fbiego", "https://fbiego.com/");
        } else {
        LV_LOG_WARN("`app_detail` slot of `app_split_view_0` doesn't exist");
        }

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, screen_m5burner_delete_cb, LV_EVENT_DELETE, inst);
    else screen_m5burner_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_m5burner_destroy_instance(screen_m5burner_t * inst)
{
    lv_subject_delete(inst->split_selection);
    lv_free(inst);
}

static void screen_m5burner_delete_cb(lv_event_t * e)
{
    screen_m5burner_destroy_instance(lv_event_get_user_data(e));
}

static void screen_m5burner_app_split_view_0_detail_open_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    screen_m5burner_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    app_split_view_set_detail_open(obj, lv_subject_get_int(inst->split_selection) != 0);
}

static void screen_m5burner_column_1_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_border_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void screen_m5burner_column_2_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_border_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void screen_m5burner_row_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void screen_m5burner_set_subject_cb(lv_event_t * e)
{
    screen_m5burner_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(inst->split_selection, 2);
}

static void screen_m5burner_row_2_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void screen_m5burner_set_subject_cb_2(lv_event_t * e)
{
    screen_m5burner_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(inst->split_selection, 2);
}

static void screen_m5burner_row_3_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void screen_m5burner_set_subject_cb_3(lv_event_t * e)
{
    screen_m5burner_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(inst->split_selection, 2);
}

static void screen_m5burner_row_4_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void screen_m5burner_set_subject_cb_4(lv_event_t * e)
{
    screen_m5burner_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(inst->split_selection, 2);
}

static void screen_m5burner_app_split_view_0_app_detail_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_m5burner_style_top_pad_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

static void screen_m5burner_app_title_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_system_orientation) == 1);
}

static void screen_m5burner_set_subject_cb_5(lv_event_t * e)
{
    screen_m5burner_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(inst->split_selection, 0);
}

