/**
 * @file screen_calendar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_calendar_gen.h"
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

static lv_style_t * screen_calendar_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_calendar_style_base_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_calendar_style_text_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_calendar_style_text_dark_ref; /* set in create(), read by a binding callback */
static void screen_calendar_lv_calendar_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_calendar_lv_calendar_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void screen_calendar_lv_calendar_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void screen_calendar_lv_calendar_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_calendar_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_calendar;
    static lv_style_t style_calendar_items;
    static lv_style_t style_header;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_calendar);
        lv_style_init(&style_calendar_items);
        lv_style_init(&style_header);

        lv_style_set_border_width(&style_calendar, 0);
        lv_style_set_radius(&style_calendar, 0);
        lv_style_set_text_font(&style_calendar, font_inter_24);
        lv_style_set_pad_all(&style_calendar, 4);
        lv_style_set_pad_row(&style_calendar, 8);
        lv_style_set_border_width(&style_calendar_items, 0);
        lv_style_set_radius(&style_calendar_items, 2);
        lv_style_set_text_font(&style_header, font_inter_36);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_calendar_#");
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_page_0 = app_page_create(lv_obj_0, icon_app_calendar, "calendar");
        lv_obj_t * app_page_0_body = app_page_get_body(app_page_0);
        if (app_page_0_body) {
        lv_obj_t * app_panel_0 = app_panel_create(app_page_0_body);
        lv_obj_t * lv_calendar_0 = lv_calendar_create(app_panel_0);
        lv_obj_set_width(lv_calendar_0, lv_pct(100));
        lv_obj_set_height(lv_calendar_0, 390);
        lv_calendar_set_today_day(lv_calendar_0, 4);
        lv_calendar_set_today_month(lv_calendar_0, 12);
        lv_calendar_set_today_year(lv_calendar_0, 2026);
        lv_calendar_set_shown_month(lv_calendar_0, 12);
        lv_calendar_set_shown_year(lv_calendar_0, 2026);
        lv_obj_add_style(lv_calendar_0, &style_calendar, 0);
        lv_obj_add_style(lv_calendar_0, &style_calendar_items, LV_PART_ITEMS);
        lv_obj_add_style(lv_calendar_0, &style_base_light, 0);
        screen_calendar_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, screen_calendar_lv_calendar_0_style_enabled_cb, lv_calendar_0, NULL);
        lv_obj_add_style(lv_calendar_0, &style_base_dark, 0);
        screen_calendar_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, screen_calendar_lv_calendar_0_style_enabled_cb_2, lv_calendar_0, NULL);
        lv_obj_add_style(lv_calendar_0, &style_text_light, 0);
        screen_calendar_style_text_light_ref = &style_text_light;
        lv_subject_add_observer_obj(sb_system_theme, screen_calendar_lv_calendar_0_style_enabled_cb_3, lv_calendar_0, NULL);
        lv_obj_add_style(lv_calendar_0, &style_text_dark, 0);
        screen_calendar_style_text_dark_ref = &style_text_dark;
        lv_subject_add_observer_obj(sb_system_theme, screen_calendar_lv_calendar_0_style_enabled_cb_4, lv_calendar_0, NULL);
        lv_calendar_add_header_arrow(lv_calendar_0);

        lv_obj_t * app_panel_1 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_0 = wp_title_create(app_panel_1);
        lv_label_set_translation_tag(wp_title_0, "schedule");

        calendar_item_create(app_panel_1, "Lumia UI Meeting", "12:00-12:30");

        lv_obj_t * wp_button_0 = wp_button_create(app_panel_1, "new_event", "none");
        lv_obj_set_width(wp_button_0, lv_pct(100));
        } else {
        LV_LOG_WARN("`body` slot of `app_page_0` doesn't exist");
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

static void screen_calendar_lv_calendar_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_calendar_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void screen_calendar_lv_calendar_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_calendar_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void screen_calendar_lv_calendar_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_calendar_style_text_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void screen_calendar_lv_calendar_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_calendar_style_text_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

