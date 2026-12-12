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
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_page_0 = app_page_create(lv_obj_0, icon_app_weather, "Weather");
        lv_obj_t * app_page_0_body = app_page_get_body(app_page_0);
        if (app_page_0_body) {
        lv_obj_t * app_panel_0 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_title_0 = wp_title_create(app_panel_0);
        lv_label_set_text(wp_title_0, "Weather location");

        lv_obj_t * wp_text_0 = wp_text_create(app_panel_0);
        lv_label_set_text(wp_text_0, "Choose a city to see its weather.");

        lv_obj_t * wp_button_0 = wp_button_create(app_panel_0, "Choose city", "none");
        lv_obj_set_width(wp_button_0, lv_pct(100));

        lv_obj_t * wp_button_1 = wp_button_create(app_panel_0, "Refresh weather", "none");
        lv_obj_set_width(wp_button_1, lv_pct(100));

        lv_obj_t * app_panel_1 = app_panel_create(app_page_0_body);
        lv_obj_t * wp_text_1 = wp_text_create(app_panel_1);
        lv_label_set_text(wp_text_1, "Weather by Open-Meteo · City data by GeoNames");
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

