/**
 * @file settings_system_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_system_gen.h"
#include "../../../../../lumia.h"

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

static void settings_system_wp_switch_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * settings_system_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, lv_pct(100));
        lv_style_set_layout(&style_base, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_base, LV_FLEX_FLOW_COLUMN);
        lv_style_set_pad_all(&style_base, 36);
        lv_style_set_pad_row(&style_base, 24);
        lv_style_set_pad_ver(&style_base, 100);
        lv_style_set_flex_grow(&style_base, 1);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "settings_system_#");

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_t * wp_title_0 = wp_title_create(container_0);
        lv_label_set_text(wp_title_0, "Brightness");

        wp_slider_create(container_0, 0, 100, sb_system_brightness);

        wp_space_create(container_0);

        lv_obj_t * wp_title_1 = wp_title_create(container_0);
        lv_label_set_text(wp_title_1, "Orientation");

        wp_switch_create(container_0, "Auto Rotate", sb_system_auto_rotate);

        lv_obj_t * wp_switch_1 = wp_switch_create(container_0, "Landscape", sb_system_orientation);
        lv_subject_add_observer_obj(sb_system_auto_rotate, settings_system_wp_switch_1_hidden_binding_cb, wp_switch_1, NULL);

        wp_space_create(container_0);

        lv_obj_t * wp_title_2 = wp_title_create(container_0);
        lv_label_set_text(wp_title_2, "Battery");

        lv_obj_t * wp_bar_0 = wp_bar_create(container_0);
        lv_bar_bind_value(wp_bar_0, sb_battery_percent);

        lv_obj_t * row_0 = row_create(container_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_set_style_pad_column(row_0, 16, 0);
        lv_obj_set_style_flex_main_place(row_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(row_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_t * wp_text_0 = wp_text_create(row_0);
        lv_obj_set_width(wp_text_0, LV_SIZE_CONTENT);
        lv_label_bind_text(wp_text_0, sb_battery_percent, "%d%%");

        lv_obj_t * wp_text_1 = wp_text_create(row_0);
        lv_label_bind_text(wp_text_1, sb_battery_charge_state, "%d");
        lv_obj_set_width(wp_text_1, LV_SIZE_CONTENT);

        lv_obj_t * row_1 = row_create(container_0);
        lv_obj_set_width(row_1, lv_pct(100));
        lv_obj_set_style_pad_column(row_1, 16, 0);
        lv_obj_set_style_flex_main_place(row_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(row_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_t * wp_text_2 = wp_text_create(row_1);
        lv_obj_set_width(wp_text_2, LV_SIZE_CONTENT);
        lv_label_bind_text(wp_text_2, sb_battery_voltage_mv, "Voltage: %d mV");

        lv_obj_t * wp_text_3 = wp_text_create(row_1);
        lv_obj_set_width(wp_text_3, LV_SIZE_CONTENT);
        lv_label_bind_text(wp_text_3, sb_battery_current_ma, "Current: %d mA");

        lv_obj_t * wp_text_4 = wp_text_create(row_1);
        lv_obj_set_width(wp_text_4, LV_SIZE_CONTENT);
        lv_label_bind_text(wp_text_4, sb_battery_power_mw, "Power: %d mW");

        lv_obj_t * wp_space_2 = wp_space_create(container_0);
        lv_obj_set_height(wp_space_2, 24);

        lv_obj_t * wp_title_3 = wp_title_create(container_0);
        lv_label_set_text(wp_title_3, "Screen Timeout");

        lv_obj_t * wp_dropdown_0 = wp_dropdown_create(container_0);
        lv_obj_set_width(wp_dropdown_0, 300);
        lv_dropdown_bind_value(wp_dropdown_0, sb_screen_timeout);
        lv_dropdown_set_options(wp_dropdown_0, "30 Seconds\n1 Minute\n5 Minutes\n10 Minutes");

        lv_obj_t * wp_space_3 = wp_space_create(container_0);
        lv_obj_set_height(wp_space_3, 8);

        wp_switch_create(container_0, "Double tap to wakeup", sb_wake_double_tap);

        wp_switch_create(container_0, "Keep screen on if charger is connected", sb_screen_charger_on);

        lv_obj_t * wp_space_4 = wp_space_create(container_0);
        lv_obj_set_height(wp_space_4, 24);

        lv_obj_t * wp_title_4 = wp_title_create(container_0);
        lv_label_set_text(wp_title_4, "Navigation Bar");

        wp_switch_create(container_0, "Swipe to hide Navigation bar", sb_navbar_hideable);

        lv_obj_t * wp_space_5 = wp_space_create(container_0);
        lv_obj_set_height(wp_space_5, 24);

        lv_obj_t * wp_title_5 = wp_title_create(container_0);
        lv_label_set_text(wp_title_5, "Sounds");

        lv_obj_t * column_0 = column_create(container_0);
        lv_obj_set_width(column_0, lv_pct(100));
        lv_obj_set_style_pad_row(column_0, 0, 0);
        lv_obj_t * wp_text_5 = wp_text_create(column_0);
        lv_label_set_text(wp_text_5, "System Volume");

        wp_slider_create(column_0, 0, 100, sb_system_volume);

        wp_switch_create(container_0, "Screen lock sounds", sb_sounds_lock);

        wp_switch_create(container_0, "Keyboard sounds", sb_sounds_keyboard);

        wp_space_create(container_0);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void settings_system_wp_switch_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_system_auto_rotate) == 1);
}

