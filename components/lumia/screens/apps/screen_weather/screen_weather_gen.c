/**
 * @file screen_weather_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_weather_gen.h"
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

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_weather_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_weather_#");
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_page_0 = app_page_create(lv_obj_0, icon_app_weather, "Weather");
        lv_obj_t * app_page_0_body = app_page_get_body(app_page_0);
        if (app_page_0_body) {
        lv_obj_t * app_panel_0 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_0 = wp_title_create(app_panel_0);
        lv_label_set_text(wp_title_0, "Example forecast");

        lv_obj_t * row_0 = row_create(app_panel_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_set_style_flex_cross_place(row_0, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_style_pad_column(row_0, 12, 0);
        lv_obj_t * wp_title_1 = wp_title_create(row_0);
        lv_obj_set_width(wp_title_1, LV_SIZE_CONTENT);
        lv_label_set_text(wp_title_1, "24");
        lv_obj_set_style_text_font(wp_title_1, font_inter_120, 0);

        lv_obj_t * wp_title_2 = wp_title_create(row_0);
        lv_obj_set_width(wp_title_2, LV_SIZE_CONTENT);
        lv_label_set_text(wp_title_2, "C");

        lv_obj_t * wp_text_0 = wp_text_create(app_panel_0);
        lv_label_set_text(wp_text_0, "Partly cloudy");

        lv_obj_t * wp_text_1 = wp_text_create(app_panel_0);
        lv_label_set_text(wp_text_1, "High 26 C  /  Low 17 C");

        lv_obj_t * wp_textarea_0 = wp_textarea_create(app_panel_0);
        lv_textarea_set_one_line(wp_textarea_0, true);
        lv_textarea_set_placeholder_text(wp_textarea_0, "Search for a city");

        lv_obj_t * wp_button_0 = wp_button_create(app_panel_0, "Refresh weather", "none");
        lv_obj_set_width(wp_button_0, lv_pct(100));

        lv_obj_t * app_panel_1 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_3 = wp_title_create(app_panel_1);
        lv_label_set_text(wp_title_3, "Next three days");

        app_preview_row_create(app_panel_1, "Monday", "Cloudy  /  23 C / 17 C");

        app_preview_row_create(app_panel_1, "Tuesday", "Showers  /  21 C / 16 C");

        app_preview_row_create(app_panel_1, "Wednesday", "Sunny  /  25 C / 18 C");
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

