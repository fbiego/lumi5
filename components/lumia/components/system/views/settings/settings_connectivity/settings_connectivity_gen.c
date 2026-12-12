/**
 * @file settings_connectivity_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_connectivity_gen.h"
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

static void settings_connectivity_column_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_connectivity_wp_text_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_connectivity_wp_title_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_connectivity_wifi_scan_list_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * settings_connectivity_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * settings_detail_0 = settings_detail_create(parent);
        lv_obj_set_name_static(settings_detail_0, "settings_connectivity_#");

        lv_obj_t * wp_title_0 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_0, "Wi-Fi");

        wp_switch_create(settings_detail_0, "Enable", sb_system_wifi_enabled);

        lv_obj_t * wp_text_0 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_0, "2.4 GHz Wi-Fi 6 through the ESP32-C6 wireless module.");

        lv_obj_t * column_0 = column_create(settings_detail_0);
        lv_obj_set_width(column_0, lv_pct(100));
        lv_subject_add_observer_obj(sb_system_wifi_enabled, settings_connectivity_column_0_hidden_binding_cb, column_0, NULL);
        lv_obj_t * wp_text_1 = wp_text_create(column_0);
        lv_label_bind_text(wp_text_1, sb_wifi_connected_name, NULL);
        lv_subject_add_observer_obj(sb_wifi_connected, settings_connectivity_wp_text_1_hidden_binding_cb, wp_text_1, NULL);

        lv_obj_t * wp_button_0 = wp_button_create(column_0, "Scan for networks", "wifi_scan");
        lv_obj_set_width(wp_button_0, 240);

        wp_space_create(column_0);

        lv_obj_t * wp_title_1 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_1, "Available networks");
        lv_subject_add_observer_obj(sb_system_wifi_enabled, settings_connectivity_wp_title_1_hidden_binding_cb, wp_title_1, NULL);

        lv_obj_t * wifi_scan_list = column_create(settings_detail_0);
        lv_obj_set_name(wifi_scan_list, "wifi_scan_list");
        lv_obj_set_width(wifi_scan_list, lv_pct(100));
        lv_obj_set_style_pad_row(wifi_scan_list, 8, 0);
        lv_subject_add_observer_obj(sb_system_wifi_enabled, settings_connectivity_wifi_scan_list_hidden_binding_cb, wifi_scan_list, NULL);
        wifi_tem_create(wifi_scan_list, "Wu LAN Tan", false);

        wifi_tem_create(wifi_scan_list, "Wu LAN Tan", false);

        wifi_tem_create(wifi_scan_list, "Wu LAN Tan", false);

        wifi_tem_create(wifi_scan_list, "Wu LAN Tan", false);

        wifi_tem_create(wifi_scan_list, "Wu LAN Tan", false);

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_2 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_2, "ESP NOW");

        wp_switch_create(settings_detail_0, "Enable", sb_system_espnow_enabled);

        lv_obj_t * wp_text_2 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_2, "Turning on ESP NOW will disable Wi-Fi it it is not connected to channel 1.");

        lv_obj_t * wp_title_3 = wp_title_create(settings_detail_0);
        lv_label_set_text(wp_title_3, "Antenna");

        wp_switch_create(settings_detail_0, "External Antenna", sb_preview_external_antenna);

        lv_obj_t * wp_text_3 = wp_text_create(settings_detail_0);
        lv_label_set_text(wp_text_3, "The Tab5 supports its internal antenna or an external MMCX antenna.");

        the_root = settings_detail_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void settings_connectivity_column_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_system_wifi_enabled) == 0);
}

static void settings_connectivity_wp_text_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_wifi_connected) == 0);
}

static void settings_connectivity_wp_title_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_system_wifi_enabled) == 0);
}

static void settings_connectivity_wifi_scan_list_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_system_wifi_enabled) == 0);
}

