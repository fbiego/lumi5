/**
 * @file settings_home_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_home_gen.h"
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

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * settings_home_create(lv_obj_t * parent)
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
        lv_style_set_pad_ver(&style_base, 24);
        lv_style_set_pad_bottom(&style_base, 124);
        lv_style_set_flex_grow(&style_base, 1);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "settings_home_#");

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_t * settings_list_item_0 = settings_list_item_create(container_0, icon_settings_system, "System", "Display, Battery, Sounds", "system");
        lv_obj_set_checked(settings_list_item_0, true);

        settings_list_item_create(container_0, icon_settings_devices, "Devices", "USB, microSD, expansion", "devices");

        settings_list_item_create(container_0, icon_settings_connectivity, "Connectivity", "Wi-Fi, antenna", "connectivity");

        settings_list_item_create(container_0, icon_settings_personalization, "Personalization", "Themes, Wallpapers, Lock Screen", "personalization");

        settings_list_item_create(container_0, img_notification, "Notification", "Sounds, Vibration, test", "notifications");

        settings_list_item_create(container_0, icon_settings_apps, "Apps", "Built-in apps, app management", "apps");

        settings_list_item_create(container_0, icon_settings_time, "Time & Language", "Date, time, device language", "time");

        settings_list_item_create(container_0, icon_settings_accounts, "Accounts", "Device profile, sign-in", "accounts");

        settings_list_item_create(container_0, icon_settings_updates, "Updates", "Firmware installation", "updates");

        settings_list_item_create(container_0, icon_settings_about, "About", "System information", "about");

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

