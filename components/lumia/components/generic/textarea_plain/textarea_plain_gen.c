/**
 * @file textarea_plain_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "textarea_plain_gen.h"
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

static lv_style_t * textarea_plain_style_text_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * textarea_plain_style_text_dark_ref; /* set in create(), read by a binding callback */
static void textarea_plain_lv_textarea_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void textarea_plain_lv_textarea_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * textarea_plain_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, 80);
        lv_style_set_text_align(&style_base, LV_TEXT_ALIGN_CENTER);
        lv_style_set_text_font(&style_base, font_inter_42);
        lv_style_set_text_letter_space(&style_base, 24);
        lv_style_set_pad_top(&style_base, 16);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_textarea_0 = lv_textarea_create(parent);
        lv_obj_set_name_static(lv_textarea_0, "textarea_plain_#");
        lv_textarea_set_text(lv_textarea_0, "1234");
        lv_textarea_set_password_mode(lv_textarea_0, false);

        lv_obj_remove_style_all(lv_textarea_0);
        lv_obj_add_style(lv_textarea_0, &style_base, 0);
        lv_obj_add_style(lv_textarea_0, &style_text_light, 0);
        textarea_plain_style_text_light_ref = &style_text_light;
        lv_subject_add_observer_obj(sb_system_theme, textarea_plain_lv_textarea_0_style_enabled_cb, lv_textarea_0, NULL);
        lv_obj_add_style(lv_textarea_0, &style_text_dark, 0);
        textarea_plain_style_text_dark_ref = &style_text_dark;
        lv_subject_add_observer_obj(sb_system_theme, textarea_plain_lv_textarea_0_style_enabled_cb_2, lv_textarea_0, NULL);

        the_root = lv_textarea_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void textarea_plain_lv_textarea_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, textarea_plain_style_text_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void textarea_plain_lv_textarea_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, textarea_plain_style_text_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

