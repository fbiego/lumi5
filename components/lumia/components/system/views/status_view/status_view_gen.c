/**
 * @file status_view_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "status_view_gen.h"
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

static lv_style_t * status_view_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * status_view_style_base_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * status_view_style_status_cont_land_ref; /* set in create(), read by a binding callback */
static lv_style_t * status_view_style_status_cont_land2_ref; /* set in create(), read by a binding callback */
static lv_style_t * status_view_style_inner_land_ref; /* set in create(), read by a binding callback */
static lv_style_t * status_view_style_cont2_land_ref; /* set in create(), read by a binding callback */
static void status_view_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_view_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void status_view_container_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_view_container_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_view_top_left_view_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_view_bottom_right_view_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_view_container_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_view_container_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_view_lv_label_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_view_container_5_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * status_view_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_panel;
    static lv_style_t style_actions;
    static lv_style_t style_cont2;
    static lv_style_t style_cont2_land;
    static lv_style_t style_drag;
    static lv_style_t style_pill;
    static lv_style_t style_status_cont;
    static lv_style_t style_status_cont_land;
    static lv_style_t style_status_cont2;
    static lv_style_t style_status_cont_land2;
    static lv_style_t style_inner;
    static lv_style_t style_inner_land;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_panel);
        lv_style_init(&style_actions);
        lv_style_init(&style_cont2);
        lv_style_init(&style_cont2_land);
        lv_style_init(&style_drag);
        lv_style_init(&style_pill);
        lv_style_init(&style_status_cont);
        lv_style_init(&style_status_cont_land);
        lv_style_init(&style_status_cont2);
        lv_style_init(&style_status_cont_land2);
        lv_style_init(&style_inner);
        lv_style_init(&style_inner_land);

        lv_style_set_width(&style_panel, lv_pct(100));
        lv_style_set_height(&style_panel, lv_pct(100));
        lv_style_set_bg_opa(&style_panel, 255);
        lv_style_set_width(&style_actions, lv_pct(100));
        lv_style_set_layout(&style_actions, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_actions, LV_FLEX_FLOW_ROW_WRAP);
        lv_style_set_pad_column(&style_actions, 16);
        lv_style_set_pad_row(&style_actions, 16);
        lv_style_set_pad_all(&style_actions, 16);
        lv_style_set_y(&style_actions, 120);
        lv_style_set_width(&style_cont2, lv_pct(100));
        lv_style_set_layout(&style_cont2, LV_LAYOUT_FLEX);
        lv_style_set_flex_main_place(&style_cont2, LV_FLEX_ALIGN_END);
        lv_style_set_text_font(&style_cont2, font_inter_24);
        lv_style_set_pad_hor(&style_cont2, 16);
        lv_style_set_pad_column(&style_cont2, 20);
        lv_style_set_y(&style_cont2, 80);
        lv_style_set_pad_right(&style_cont2_land, 100);
        lv_style_set_width(&style_drag, lv_pct(100));
        lv_style_set_height(&style_drag, 40);
        lv_style_set_bg_opa(&style_drag, 255);
        lv_style_set_align(&style_drag, LV_ALIGN_BOTTOM_MID);
        lv_style_set_width(&style_pill, 100);
        lv_style_set_height(&style_pill, 10);
        lv_style_set_radius(&style_pill, 5);
        lv_style_set_bg_color(&style_pill, lv_color_hex(0xffffff));
        lv_style_set_bg_opa(&style_pill, 255);
        lv_style_set_align(&style_pill, LV_ALIGN_CENTER);
        lv_style_set_width(&style_status_cont, lv_pct(100));
        lv_style_set_height(&style_status_cont, lv_pct(100));
        lv_style_set_pad_top(&style_status_cont, 366);
        lv_style_set_pad_bottom(&style_status_cont, 56);
        lv_style_set_pad_top(&style_status_cont_land, 244);
        lv_style_set_width(&style_status_cont2, lv_pct(100));
        lv_style_set_height(&style_status_cont2, lv_pct(100));
        lv_style_set_pad_hor(&style_status_cont2, 16);
        lv_style_set_pad_row(&style_status_cont2, 16);
        lv_style_set_pad_column(&style_status_cont2, 16);
        lv_style_set_layout(&style_status_cont2, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_status_cont2, LV_FLEX_FLOW_COLUMN);
        lv_style_set_flex_flow(&style_status_cont_land2, LV_FLEX_FLOW_ROW);
        lv_style_set_width(&style_inner, lv_pct(100));
        lv_style_set_pad_ver(&style_inner, 24);
        lv_style_set_height(&style_inner_land, lv_pct(100));
        lv_style_set_flex_grow(&style_inner_land, 1);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "status_view_#");

        lv_obj_add_style(container_0, &style_panel, 0);
        lv_obj_add_style(container_0, &style_base_light, 0);
        status_view_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, status_view_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_base_dark, 0);
        status_view_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, status_view_container_0_style_enabled_cb_2, container_0, NULL);
        lv_obj_t * container_1 = container_create(container_0);
        lv_obj_add_style(container_1, &style_status_cont, 0);
        lv_obj_add_style(container_1, &style_status_cont_land, 0);
        status_view_style_status_cont_land_ref = &style_status_cont_land;
        lv_subject_add_observer_obj(sb_system_orientation, status_view_container_1_style_enabled_cb, container_1, NULL);
        lv_obj_t * container_2 = container_create(container_1);
        lv_obj_add_style(container_2, &style_status_cont2, 0);
        lv_obj_add_style(container_2, &style_status_cont_land2, 0);
        status_view_style_status_cont_land2_ref = &style_status_cont_land2;
        lv_subject_add_observer_obj(sb_system_orientation, status_view_container_2_style_enabled_cb, container_2, NULL);
        lv_obj_t * top_left_view = column_create(container_2);
        lv_obj_set_name(top_left_view, "top_left_view");
        lv_obj_add_style(top_left_view, &style_inner, 0);
        lv_obj_add_style(top_left_view, &style_inner_land, 0);
        status_view_style_inner_land_ref = &style_inner_land;
        lv_subject_add_observer_obj(sb_system_orientation, status_view_top_left_view_style_enabled_cb, top_left_view, NULL);
        media_card_create(top_left_view);

        lv_obj_t * bottom_right_view = column_create(container_2);
        lv_obj_set_name(bottom_right_view, "bottom_right_view");
        lv_obj_add_style(bottom_right_view, &style_inner, 0);
        lv_obj_add_style(bottom_right_view, &style_inner_land, 0);
        status_view_style_inner_land_ref = &style_inner_land;
        lv_subject_add_observer_obj(sb_system_orientation, status_view_bottom_right_view_style_enabled_cb, bottom_right_view, NULL);

        lv_obj_t * container_3 = container_create(container_0);
        lv_subject_add_observer_obj(sb_status_view_visible, status_view_container_3_hidden_binding_cb, container_3, NULL);
        lv_obj_add_style(container_3, &style_cont2, 0);
        lv_obj_add_style(container_3, &style_cont2_land, 0);
        status_view_style_cont2_land_ref = &style_cont2_land;
        lv_subject_add_observer_obj(sb_system_pad_right, status_view_container_3_style_enabled_cb, container_3, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(container_3);
        lv_label_bind_text(lv_label_0, sb_wifi_connected_name, NULL);
        lv_obj_set_flex_grow(lv_label_0, 1);
        lv_label_set_long_mode(lv_label_0, LV_LABEL_LONG_MODE_SCROLL_CIRCULAR);
        lv_subject_add_observer_obj(sb_wifi_connected, status_view_lv_label_0_hidden_binding_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(container_3);
        lv_label_bind_text(lv_label_1, sb_system_date, NULL);

        lv_obj_t * container_4 = container_create(container_0);
        lv_obj_add_style(container_4, &style_actions, 0);
        lv_obj_t * action_item_0 = action_item_create(container_4, icon_wifi, "WiFi");
        lv_obj_bind_checked(action_item_0, sb_system_wifi_enabled);

        lv_obj_t * action_item_1 = action_item_create(container_4, icon_bluetooth, "Bluetooth");
        lv_obj_bind_checked(action_item_1, sb_system_bluetooth);

        lv_obj_t * action_item_2 = action_item_create(container_4, icon_espnow, "ESP NOW");
        lv_obj_bind_checked(action_item_2, sb_system_espnow_enabled);

        lv_obj_t * action_item_3 = action_item_create(container_4, icon_airplane, "airplane_mode");
        lv_obj_bind_checked(action_item_3, sb_system_airplane);

        lv_obj_t * action_item_4 = action_item_create(container_4, icon_dark_mode, "dark_mode");
        lv_obj_bind_checked(action_item_4, sb_system_theme);

        lv_obj_t * action_item_5 = action_item_create(container_4, icon_rotation, "auto_rotate");
        lv_obj_bind_checked(action_item_5, sb_system_auto_rotate);

        lv_obj_t * action_item_6 = action_item_create(container_4, icon_brightness, "brightness");
        lv_obj_set_checkable(action_item_6, false);
        lv_obj_set_checked(action_item_6, true);
        lv_subject_increment_dsc_t * subject_increment_event_0 = lv_obj_add_subject_increment_event(action_item_6, sb_system_brightness, LV_EVENT_CLICKED, 30);
        lv_obj_set_subject_increment_event_rollover(action_item_6, subject_increment_event_0, true);
        lv_obj_set_subject_increment_event_min_value(action_item_6, subject_increment_event_0, 10);
        lv_obj_set_subject_increment_event_max_value(action_item_6, subject_increment_event_0, 100);
        lv_obj_t * lv_label_2 = lv_label_create(action_item_6);
        lv_obj_set_align(lv_label_2, LV_ALIGN_TOP_RIGHT);
        lv_label_bind_text(lv_label_2, sb_system_brightness, "%d%%");

        lv_obj_t * action_item_7 = action_item_create(container_4, icon_settings, "settings");
        lv_obj_set_checkable(action_item_7, false);
        lv_obj_add_event_cb(action_item_7, action_settings_event_cb, LV_EVENT_CLICKED, "screen_settings");

        lv_obj_t * container_5 = container_create(container_0);
        lv_subject_add_observer_obj(sb_system_theme_color, status_view_container_5_style_bg_color_binding_cb, container_5, NULL);
        lv_obj_add_style(container_5, &style_drag, 0);
        lv_obj_t * container_6 = container_create(container_5);
        lv_obj_set_clickable(container_6, false);
        lv_obj_add_style(container_6, &style_pill, 0);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void status_view_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_view_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void status_view_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_view_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void status_view_container_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_view_style_status_cont_land_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

static void status_view_container_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_view_style_status_cont_land2_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

static void status_view_top_left_view_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_view_style_inner_land_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

static void status_view_bottom_right_view_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_view_style_inner_land_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

static void status_view_container_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_status_view_visible) == 0);
}

static void status_view_container_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_view_style_cont2_land_ref, 0, lv_subject_get_int(sb_system_pad_right) == 1);
}

static void status_view_lv_label_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_wifi_connected) == 0);
}

static void status_view_container_5_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

