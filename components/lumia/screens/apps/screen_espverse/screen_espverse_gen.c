/**
 * @file screen_espverse_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_espverse_gen.h"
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

static lv_style_t * screen_espverse_style_top_pad_ref; /* set in create(), read by a binding callback */
static void screen_espverse_column_1_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_espverse_column_2_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_espverse_column_3_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_espverse_column_4_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_espverse_stats_split_app_detail_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_espverse_app_title_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_espverse_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_stat;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_stat);

        lv_style_set_pad_all(&style_stat, 8);
        lv_style_set_pad_row(&style_stat, 0);
        lv_style_set_border_width(&style_stat, 2);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_espverse_#");
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * stats_split = app_split_view_create(lv_obj_0, 0);
        lv_obj_set_name(stats_split, "stats_split");
        lv_obj_t * stats_split_app_main = app_split_view_get_app_main(stats_split);
        if (stats_split_app_main) {
        app_title_create(stats_split_app_main, icon_app_store, "espverse_stats");

        lv_obj_t * column_0 = column_create(stats_split_app_main);
        lv_obj_set_width(column_0, lv_pct(100));
        lv_obj_set_flex_grow(column_0, 1);
        lv_obj_set_style_pad_all(column_0, 24, 0);
        lv_obj_set_scroll_dir(column_0, LV_DIR_VER);
        lv_obj_t * row_0 = row_create(column_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_t * column_1 = column_create(row_0);
        lv_obj_set_width(column_1, 0);
        lv_obj_set_flex_grow(column_1, 1);
        lv_subject_add_observer_obj(sb_system_theme_color, screen_espverse_column_1_style_border_color_binding_cb, column_1, NULL);
        lv_obj_add_style(column_1, &style_stat, 0);
        lv_obj_t * total_projects = wp_title_create(column_1);
        lv_obj_set_name(total_projects, "total_projects");
        lv_label_set_text(total_projects, "-");

        lv_obj_t * wp_text_0 = wp_text_create(column_1);
        lv_label_set_translation_tag(wp_text_0, "projects");

        lv_obj_t * column_2 = column_create(row_0);
        lv_obj_set_width(column_2, 0);
        lv_obj_set_flex_grow(column_2, 1);
        lv_subject_add_observer_obj(sb_system_theme_color, screen_espverse_column_2_style_border_color_binding_cb, column_2, NULL);
        lv_obj_add_style(column_2, &style_stat, 0);
        lv_obj_t * total_flashes = wp_title_create(column_2);
        lv_obj_set_name(total_flashes, "total_flashes");
        lv_label_set_text(total_flashes, "-");

        lv_obj_t * wp_text_1 = wp_text_create(column_2);
        lv_label_set_translation_tag(wp_text_1, "flashes");

        lv_obj_t * row_1 = row_create(column_0);
        lv_obj_set_width(row_1, lv_pct(100));
        lv_obj_t * column_3 = column_create(row_1);
        lv_obj_set_width(column_3, 0);
        lv_obj_set_flex_grow(column_3, 1);
        lv_subject_add_observer_obj(sb_system_theme_color, screen_espverse_column_3_style_border_color_binding_cb, column_3, NULL);
        lv_obj_add_style(column_3, &style_stat, 0);
        lv_obj_t * total_boards = wp_title_create(column_3);
        lv_obj_set_name(total_boards, "total_boards");
        lv_label_set_text(total_boards, "-");

        lv_obj_t * wp_text_2 = wp_text_create(column_3);
        lv_label_set_translation_tag(wp_text_2, "boards");

        lv_obj_t * column_4 = column_create(row_1);
        lv_obj_set_width(column_4, 0);
        lv_obj_set_flex_grow(column_4, 1);
        lv_subject_add_observer_obj(sb_system_theme_color, screen_espverse_column_4_style_border_color_binding_cb, column_4, NULL);
        lv_obj_add_style(column_4, &style_stat, 0);
        lv_obj_t * total_manufacturers = wp_title_create(column_4);
        lv_obj_set_name(total_manufacturers, "total_manufacturers");
        lv_label_set_text(total_manufacturers, "-");

        lv_obj_t * wp_text_3 = wp_text_create(column_4);
        lv_label_set_translation_tag(wp_text_3, "manufacturers");

        lv_obj_t * overview_status = wp_text_create(column_0);
        lv_obj_set_name(overview_status, "overview_status");
        lv_obj_set_hidden(overview_status, true);

        lv_obj_t * browse_projects = wp_button_theme_large_create(column_0, "browse_projects");
        lv_obj_set_name(browse_projects, "browse_projects");
        lv_obj_set_width(browse_projects, lv_pct(100));
        lv_obj_set_clickable(browse_projects, true);

        lv_obj_t * browse_boards = wp_button_theme_large_create(column_0, "browse_boards");
        lv_obj_set_name(browse_boards, "browse_boards");
        lv_obj_set_width(browse_boards, lv_pct(100));
        lv_obj_set_clickable(browse_boards, true);

        lv_obj_t * browse_manufacturers = wp_button_theme_large_create(column_0, "browse_manufacturers");
        lv_obj_set_name(browse_manufacturers, "browse_manufacturers");
        lv_obj_set_width(browse_manufacturers, lv_pct(100));
        lv_obj_set_clickable(browse_manufacturers, true);
        } else {
        LV_LOG_WARN("`app_main` slot of `stats_split` doesn't exist");
        }

        lv_obj_t * stats_split_app_detail = app_split_view_get_app_detail(stats_split);
        if (stats_split_app_detail) {
        lv_obj_add_style(stats_split_app_detail, &style_top_pad, 0);
        screen_espverse_style_top_pad_ref = &style_top_pad;
        lv_subject_add_observer_obj(sb_system_orientation, screen_espverse_stats_split_app_detail_style_enabled_cb, stats_split_app_detail, NULL);
        lv_obj_t * app_title_1 = app_title_create(stats_split_app_detail, icon_app_store, "espverse_stats");
        lv_subject_add_observer_obj(sb_system_orientation, screen_espverse_app_title_1_hidden_binding_cb, app_title_1, NULL);
        lv_obj_t * stats_back = a1_image_create(app_title_1);
        lv_obj_set_name(stats_back, "stats_back");
        lv_image_set_src(stats_back, icon_back);
        lv_obj_set_clickable(stats_back, true);
        lv_obj_add_style(stats_back, &style_icon_pressed, LV_STATE_PRESSED);

        lv_obj_t * column_5 = column_create(stats_split_app_detail);
        lv_obj_set_width(column_5, lv_pct(100));
        lv_obj_set_flex_grow(column_5, 1);
        lv_obj_set_style_pad_all(column_5, 24, 0);
        lv_obj_set_scrollable(column_5, false);
        lv_obj_t * category_title = wp_title_create(column_5);
        lv_obj_set_name(category_title, "category_title");
        lv_label_set_translation_tag(category_title, "projects");

        lv_obj_t * stats_list = column_create(column_5);
        lv_obj_set_name(stats_list, "stats_list");
        lv_obj_set_width(stats_list, lv_pct(100));
        lv_obj_set_flex_grow(stats_list, 1);
        lv_obj_set_scroll_dir(stats_list, LV_DIR_VER);

        lv_obj_t * row_2 = row_create(column_5);
        lv_obj_set_width(row_2, lv_pct(100));
        lv_obj_set_style_flex_cross_place(row_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_t * previous_page = wp_button_create(row_2, "previous", "none");
        lv_obj_set_name(previous_page, "previous_page");
        lv_obj_set_width(previous_page, 150);
        lv_obj_set_clickable(previous_page, true);

        lv_obj_t * page_number = wp_text_create(row_2);
        lv_obj_set_name(page_number, "page_number");
        lv_obj_set_width(page_number, 0);
        lv_obj_set_flex_grow(page_number, 1);
        lv_obj_set_style_text_align(page_number, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_text(page_number, "1");

        lv_obj_t * next_page = wp_button_create(row_2, "next", "none");
        lv_obj_set_name(next_page, "next_page");
        lv_obj_set_width(next_page, 150);
        lv_obj_set_clickable(next_page, true);
        } else {
        LV_LOG_WARN("`app_detail` slot of `stats_split` doesn't exist");
        }

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_espverse_column_1_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_border_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void screen_espverse_column_2_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_border_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void screen_espverse_column_3_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_border_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void screen_espverse_column_4_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_border_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void screen_espverse_stats_split_app_detail_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_espverse_style_top_pad_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

static void screen_espverse_app_title_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_system_orientation) == 1);
}

