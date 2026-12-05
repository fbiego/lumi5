/**
 * @file screen_messages_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_messages_gen.h"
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

static lv_style_t * screen_messages_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_messages_style_base_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_messages_style_home_cont_land_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_messages_style_sub_cont_land_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_messages_style_landscape_right_pad_ref; /* set in create(), read by a binding callback */
static void screen_messages_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_messages_lv_obj_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void screen_messages_main_view_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_messages_single_view_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_messages_single_view_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void screen_messages_single_view_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void screen_messages_single_view_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_messages_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_home_cont;
    static lv_style_t style_home_cont_land;
    static lv_style_t style_sub_cont;
    static lv_style_t style_sub_cont_land;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_home_cont);
        lv_style_init(&style_home_cont_land);
        lv_style_init(&style_sub_cont);
        lv_style_init(&style_sub_cont_land);

        lv_style_set_width(&style_home_cont, lv_pct(100));
        lv_style_set_height(&style_home_cont, lv_pct(100));
        lv_style_set_layout(&style_home_cont, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_home_cont, LV_FLEX_FLOW_COLUMN);
        lv_style_set_width(&style_home_cont_land, 560);
        lv_style_set_bg_color(&style_home_cont_land, lv_color_hex(0x3b3b3b));
        lv_style_set_bg_opa(&style_home_cont_land, 150);
        lv_style_set_bg_opa(&style_sub_cont, 255);
        lv_style_set_width(&style_sub_cont, lv_pct(100));
        lv_style_set_height(&style_sub_cont, lv_pct(100));
        lv_style_set_layout(&style_sub_cont, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_sub_cont, LV_FLEX_FLOW_COLUMN);
        lv_style_set_width(&style_sub_cont_land, 720);
        lv_style_set_pad_top(&style_sub_cont_land, 0);
        lv_style_set_align(&style_sub_cont_land, LV_ALIGN_TOP_RIGHT);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_messages_#");

        lv_obj_add_style(lv_obj_0, &style_base_light, 0);
        screen_messages_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, screen_messages_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_add_style(lv_obj_0, &style_base_dark, 0);
        screen_messages_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, screen_messages_lv_obj_0_style_enabled_cb_2, lv_obj_0, NULL);
        lv_obj_t * main_view = container_create(lv_obj_0);
        lv_obj_set_name(main_view, "main_view");
        lv_obj_add_style(main_view, &style_home_cont, 0);
        lv_obj_add_style(main_view, &style_home_cont_land, 0);
        screen_messages_style_home_cont_land_ref = &style_home_cont_land;
        lv_subject_add_observer_obj(sb_system_orientation, screen_messages_main_view_style_enabled_cb, main_view, NULL);
        app_title_create(main_view, icon_app_message, "Messages");

        lv_obj_t * app_main_list_0 = app_main_list_create(main_view);
        message_list_item_create(app_main_list_0, icon_settings_accounts, "John Doe", "Lorem ipsum", false);

        message_list_item_create(app_main_list_0, icon_settings_accounts, "John Doe", "Lorem ipsum", false);

        message_list_item_create(app_main_list_0, icon_settings_accounts, "John Doe", "Lorem ipsum", true);

        message_list_item_create(app_main_list_0, icon_settings_accounts, "John Doe", "Lorem ipsum", true);

        message_list_item_create(app_main_list_0, icon_settings_accounts, "John Doe", "Lorem ipsum", false);

        message_list_item_create(app_main_list_0, icon_settings_accounts, "John Doe", "Lorem ipsum", false);

        message_list_item_create(app_main_list_0, icon_settings_accounts, "John Doe", "Lorem ipsum", false);

        message_list_item_create(app_main_list_0, icon_settings_accounts, "John Doe", "Lorem ipsum", true);

        message_list_item_create(app_main_list_0, icon_settings_accounts, "John Doe", "Lorem ipsum", false);

        message_list_item_create(app_main_list_0, icon_settings_accounts, "John Doe", "Lorem ipsum", false);

        message_list_item_create(app_main_list_0, icon_settings_accounts, "John Doe", "Lorem ipsum", true);

        lv_obj_t * single_view = container_create(lv_obj_0);
        lv_obj_set_name(single_view, "single_view");
        lv_obj_set_hidden(single_view, true);
        lv_obj_add_style(single_view, &style_base_light, 0);
        screen_messages_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, screen_messages_single_view_style_enabled_cb, single_view, NULL);
        lv_obj_add_style(single_view, &style_base_dark, 0);
        screen_messages_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, screen_messages_single_view_style_enabled_cb_2, single_view, NULL);
        lv_obj_add_style(single_view, &style_sub_cont, 0);
        lv_obj_add_style(single_view, &style_sub_cont_land, 0);
        screen_messages_style_sub_cont_land_ref = &style_sub_cont_land;
        lv_subject_add_observer_obj(sb_system_orientation, screen_messages_single_view_style_enabled_cb_3, single_view, NULL);
        lv_obj_add_style(single_view, &style_landscape_right_pad, 0);
        screen_messages_style_landscape_right_pad_ref = &style_landscape_right_pad;
        lv_subject_add_observer_obj(sb_system_pad_right, screen_messages_single_view_style_enabled_cb_4, single_view, NULL);
        message_title_create(single_view, icon_settings_accounts, "John Doe");

        lv_obj_t * message_list = app_secondary_list_create(single_view);
        lv_obj_set_name(message_list, "message_list");
        lv_obj_set_style_pad_all(message_list, 24, 0);
        message_text_item_create(message_list, "lorem ipsum dolor sit amet", "12:45", false);

        message_text_item_create(message_list, "lorem ipsum dolor sit amet", "12:45", true);

        message_text_item_create(message_list, "lorem ipsum dolor sit amet", "12:45", false);

        message_text_item_create(message_list, "lorem ipsum dolor sit amet", "12:45", true);

        message_text_item_create(message_list, "lorem ipsum dolor sit amet", "12:45", false);

        message_text_item_create(message_list, "lorem ipsum dolor sit amet", "12:45", true);

        lv_obj_t * wp_textarea_0 = wp_textarea_create(single_view);
        lv_textarea_set_placeholder_text(wp_textarea_0, "Type message");
        lv_obj_set_style_pad_right(wp_textarea_0, 4, 0);
        lv_obj_set_style_margin_hor(wp_textarea_0, 8, 0);
        lv_obj_set_style_margin_bottom(wp_textarea_0, 8, 0);
        lv_obj_t * image_button_0 = image_button_create(wp_textarea_0);
        lv_obj_set_width(image_button_0, 80);
        lv_obj_set_height(image_button_0, 60);
        lv_image_set_src(image_button_0, icon_send);
        lv_obj_set_style_image_recolor(image_button_0, lv_color_hex3(0x555), 0);
        lv_obj_set_align(image_button_0, LV_ALIGN_RIGHT_MID);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_messages_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_messages_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void screen_messages_lv_obj_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_messages_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void screen_messages_main_view_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_messages_style_home_cont_land_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

static void screen_messages_single_view_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_messages_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void screen_messages_single_view_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_messages_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void screen_messages_single_view_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_messages_style_sub_cont_land_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

static void screen_messages_single_view_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_messages_style_landscape_right_pad_ref, 0, lv_subject_get_int(sb_system_pad_right) == 1);
}

