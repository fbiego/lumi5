/**
 * @file screen_phone_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_phone_gen.h"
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

static lv_style_t * screen_phone_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_phone_style_base_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_phone_style_portrait_bottom_pad_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_phone_style_landscape_right_pad_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_phone_style_cont_land_ref; /* set in create(), read by a binding callback */
static void screen_phone_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_phone_lv_obj_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void screen_phone_lv_obj_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void screen_phone_lv_obj_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);
static void screen_phone_row_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_phone_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_cont;
    static lv_style_t style_cont_land;
    static lv_style_t style_panel;
    static lv_style_t style_keypad;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_cont);
        lv_style_init(&style_cont_land);
        lv_style_init(&style_panel);
        lv_style_init(&style_keypad);

        lv_style_set_width(&style_cont, lv_pct(100));
        lv_style_set_flex_cross_place(&style_cont, LV_FLEX_ALIGN_CENTER);
        lv_style_set_pad_all(&style_cont, 24);
        lv_style_set_pad_top(&style_cont, 120);
        lv_style_set_width(&style_cont_land, 460);
        lv_style_set_pad_all(&style_panel, 24);
        lv_style_set_align(&style_panel, LV_ALIGN_BOTTOM_RIGHT);
        lv_style_set_pad_row(&style_keypad, 10);
        lv_style_set_pad_column(&style_keypad, 24);
        lv_style_set_layout(&style_keypad, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_keypad, LV_FLEX_FLOW_ROW_WRAP);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_phone_#");
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_base_light, 0);
        screen_phone_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, screen_phone_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_add_style(lv_obj_0, &style_base_dark, 0);
        screen_phone_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, screen_phone_lv_obj_0_style_enabled_cb_2, lv_obj_0, NULL);
        lv_obj_add_style(lv_obj_0, &style_portrait_bottom_pad, 0);
        screen_phone_style_portrait_bottom_pad_ref = &style_portrait_bottom_pad;
        lv_subject_add_observer_obj(sb_system_pad_bottom, screen_phone_lv_obj_0_style_enabled_cb_3, lv_obj_0, NULL);
        lv_obj_add_style(lv_obj_0, &style_landscape_right_pad, 0);
        screen_phone_style_landscape_right_pad_ref = &style_landscape_right_pad;
        lv_subject_add_observer_obj(sb_system_pad_right, screen_phone_lv_obj_0_style_enabled_cb_4, lv_obj_0, NULL);
        lv_obj_t * row_0 = row_create(lv_obj_0);
        lv_obj_add_style(row_0, &style_cont, 0);
        lv_obj_add_style(row_0, &style_cont_land, 0);
        screen_phone_style_cont_land_ref = &style_cont_land;
        lv_subject_add_observer_obj(sb_system_orientation, screen_phone_row_0_style_enabled_cb, row_0, NULL);
        lv_obj_t * textarea_plain_0 = textarea_plain_create(row_0);
        lv_obj_set_height(textarea_plain_0, LV_SIZE_CONTENT);
        lv_obj_set_style_text_letter_space(textarea_plain_0, 0, 0);
        lv_obj_set_flex_grow(textarea_plain_0, 1);
        lv_textarea_set_text(textarea_plain_0, "123435435");

        lv_obj_t * themed_image_0 = themed_image_create(row_0);
        lv_image_set_src(themed_image_0, icon_backspace);
        lv_obj_set_clickable(themed_image_0, true);

        lv_obj_t * column_0 = column_create(lv_obj_0);
        lv_obj_set_width(column_0, 720);
        lv_obj_set_height(column_0, 650);
        lv_obj_add_style(column_0, &style_panel, 0);
        lv_obj_t * container_0 = container_create(column_0);
        lv_obj_set_width(container_0, lv_pct(100));
        lv_obj_add_style(container_0, &style_keypad, 0);
        key_button_create(container_0, "1");

        key_button_create(container_0, "2");

        key_button_create(container_0, "3");

        key_button_create(container_0, "4");

        key_button_create(container_0, "5");

        key_button_create(container_0, "6");

        key_button_create(container_0, "7");

        key_button_create(container_0, "8");

        key_button_create(container_0, "9");

        key_button_create(container_0, "*");

        key_button_create(container_0, "0");

        key_button_create(container_0, "#");

        lv_obj_t * wp_button_0 = wp_button_create(column_0, "Call", "none");
        lv_obj_set_width(wp_button_0, lv_pct(100));
        lv_obj_set_height(wp_button_0, 110);
        lv_obj_set_style_text_font(wp_button_0, font_inter_42, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_phone_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_phone_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void screen_phone_lv_obj_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_phone_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void screen_phone_lv_obj_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_phone_style_portrait_bottom_pad_ref, 0, lv_subject_get_int(sb_system_pad_bottom) == 1);
}

static void screen_phone_lv_obj_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_phone_style_landscape_right_pad_ref, 0, lv_subject_get_int(sb_system_pad_right) == 1);
}

static void screen_phone_row_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_phone_style_cont_land_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

