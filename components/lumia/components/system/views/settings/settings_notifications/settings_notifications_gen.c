/**
 * @file settings_notifications_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_notifications_gen.h"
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

lv_obj_t * settings_notifications_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * settings_detail_0 = settings_detail_create(parent);
        lv_obj_set_name_static(settings_detail_0, "settings_notifications_#");

        lv_obj_t * wp_title_0 = wp_title_create(settings_detail_0);
        lv_label_set_translation_tag(wp_title_0, "notifications");

        wp_switch_create(settings_detail_0, "sounds", sb_notification_sounds);

        wp_switch_create(settings_detail_0, "popup_banner", sb_notification_peek);

        wp_space_create(settings_detail_0);

        lv_obj_t * wp_title_1 = wp_title_create(settings_detail_0);
        lv_label_set_translation_tag(wp_title_1, "test");

        lv_obj_t * wp_textarea_0 = wp_textarea_create(settings_detail_0);
        lv_textarea_set_text(wp_textarea_0, "Title");

        lv_obj_t * wp_textarea_1 = wp_textarea_create(settings_detail_0);
        lv_textarea_set_text(wp_textarea_1, "Sample Text");

        lv_obj_t * wp_button_0 = wp_button_create(settings_detail_0, "send", "none");
        lv_obj_set_width(wp_button_0, 200);

        lv_obj_t * wp_space_1 = wp_space_create(settings_detail_0);
        lv_obj_set_height(wp_space_1, 24);

        lv_obj_t * wp_title_2 = wp_title_create(settings_detail_0);
        lv_label_set_translation_tag(wp_title_2, "sounds");

        lv_obj_t * column_0 = column_create(settings_detail_0);
        lv_obj_set_width(column_0, lv_pct(100));
        lv_obj_set_style_pad_row(column_0, 8, 0);
        lv_obj_t * wp_text_0 = wp_text_create(column_0);
        lv_label_set_translation_tag(wp_text_0, "system_volume");

        wp_slider_create(column_0, 0, 100, sb_system_volume);

        wp_switch_create(settings_detail_0, "screen_lock_sounds", sb_sounds_lock);

        wp_switch_create(settings_detail_0, "keyboard_sounds", sb_sounds_keyboard);

        the_root = settings_detail_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

