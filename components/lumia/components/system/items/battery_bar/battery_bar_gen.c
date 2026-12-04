/**
 * @file battery_bar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "battery_bar_gen.h"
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

static lv_style_t * battery_bar_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * battery_bar_style_grey_ref; /* set in create(), read by a binding callback */
static void battery_bar_lv_bar_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void battery_bar_lv_bar_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void battery_bar_a1_image_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * battery_bar_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_bar;
    static lv_style_t style_grey;
    static lv_style_t style_bar_indicator;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_bar);
        lv_style_init(&style_grey);
        lv_style_init(&style_bar_indicator);

        lv_style_set_radius(&style_bar, 1);
        lv_style_set_width(&style_bar, 51);
        lv_style_set_height(&style_bar, 24);
        lv_style_set_x(&style_bar, 5);
        lv_style_set_y(&style_bar, 20);
        lv_style_set_bg_opa(&style_bar, 0);
        lv_style_set_bg_color(&style_grey, lv_color_hex(0x727272));
        lv_style_set_radius(&style_bar_indicator, 1);
        lv_style_set_bg_opa(&style_bar_indicator, 255);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * themed_image_0 = themed_image_create(parent);
        lv_obj_set_name_static(themed_image_0, "battery_bar_#");
        lv_image_set_src(themed_image_0, icon_battery);

        lv_obj_add_style(themed_image_0, &style_base, 0);
        lv_obj_t * lv_bar_0 = lv_bar_create(themed_image_0);
        lv_bar_bind_value(lv_bar_0, sb_battery_percent);
        lv_obj_add_style(lv_bar_0, &style_bar, 0);
        lv_obj_add_style(lv_bar_0, &style_bar_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_bar_0, &style_base_light, LV_PART_INDICATOR);
        battery_bar_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, battery_bar_lv_bar_0_style_enabled_cb, lv_bar_0, NULL);
        lv_obj_add_style(lv_bar_0, &style_grey, LV_PART_INDICATOR);
        battery_bar_style_grey_ref = &style_grey;
        lv_subject_add_observer_obj(sb_system_theme, battery_bar_lv_bar_0_style_enabled_cb_2, lv_bar_0, NULL);

        lv_obj_t * a1_image_0 = a1_image_create(themed_image_0);
        lv_image_set_src(a1_image_0, icon_charge);
        lv_obj_set_align(a1_image_0, LV_ALIGN_CENTER);
        lv_obj_set_style_image_recolor(a1_image_0, lv_color_hex(0x00b106), 0);
        lv_subject_add_observer_obj(sb_battery_charge_state, battery_bar_a1_image_0_hidden_binding_cb, a1_image_0, NULL);

        the_root = themed_image_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void battery_bar_lv_bar_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, battery_bar_style_base_light_ref, LV_PART_INDICATOR, lv_subject_get_int(sb_system_theme) == 1);
}

static void battery_bar_lv_bar_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, battery_bar_style_grey_ref, LV_PART_INDICATOR, lv_subject_get_int(sb_system_theme) == 0);
}

static void battery_bar_a1_image_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_battery_charge_state) != 2);
}

