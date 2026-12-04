/**
 * @file wd_keyboard_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "wd_keyboard_private_gen.h"
#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif
#include "../../lumia.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/

void wd_keyboard_constructor_hook(lv_obj_t * obj);
void wd_keyboard_destructor_hook(lv_obj_t * obj);
void wd_keyboard_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void wd_keyboard_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void wd_keyboard_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void wd_keyboard_event(const lv_obj_class_t * class_p, lv_event_t * e);
static lv_style_t * wd_keyboard_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * wd_keyboard_style_base_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * wd_keyboard_style_keys_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * wd_keyboard_style_keys_dark_checked_ref; /* set in create(), read by a binding callback */
static void wd_keyboard_obj_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wd_keyboard_obj_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void wd_keyboard_obj_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void wd_keyboard_obj_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t wd_keyboard_class = {
    .base_class = &lv_keyboard_class,
    .constructor_cb = wd_keyboard_constructor,
    .destructor_cb = wd_keyboard_destructor,
    .event_cb = wd_keyboard_event,
    .instance_size = sizeof(wd_keyboard_t),
    .editable = 1,
    .name = "wd_keyboard"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wd_keyboard_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&wd_keyboard_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void wd_keyboard_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    wd_keyboard_t * widget = (wd_keyboard_t *)obj;
    static lv_style_t style_keyboard;
    static lv_style_t style_keys_light;
    static lv_style_t style_keys_light_checked;
    static lv_style_t style_keys_light_pressed;
    static lv_style_t style_keys_dark;
    static lv_style_t style_keys_dark_checked;
    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_keyboard);
        lv_style_init(&style_keys_light);
        lv_style_init(&style_keys_light_checked);
        lv_style_init(&style_keys_light_pressed);
        lv_style_init(&style_keys_dark);
        lv_style_init(&style_keys_dark_checked);

        lv_style_set_height(&style_keyboard, 360);
        lv_style_set_pad_row(&style_keyboard, 8);
        lv_style_set_pad_column(&style_keyboard, 8);
        lv_style_set_pad_all(&style_keyboard, 8);
        lv_style_set_bg_color(&style_keys_light, lv_color_hex(0xcfcfcf));
        lv_style_set_radius(&style_keys_light, 0);
        lv_style_set_text_color(&style_keys_light, lv_color_hex(0x000000));
        lv_style_set_bg_opa(&style_keys_light, 255);
        lv_style_set_text_font(&style_keys_light, font_inter_36);
        lv_style_set_bg_color(&style_keys_light_checked, lv_color_hex(0xa0a0a0));
        lv_style_set_text_color(&style_keys_light_checked, lv_color_hex(0x000000));
        lv_style_set_bg_opa(&style_keys_light_checked, 255);
        lv_style_set_bg_opa(&style_keys_light_pressed, 155);
        lv_style_set_bg_color(&style_keys_dark, lv_color_hex(0x464646));
        lv_style_set_radius(&style_keys_dark, 0);
        lv_style_set_text_color(&style_keys_dark, lv_color_hex(0xffffff));
        lv_style_set_text_font(&style_keys_dark, font_inter_36);
        lv_style_set_bg_color(&style_keys_dark_checked, lv_color_hex(0x2a2a2a));
        lv_style_set_text_color(&style_keys_dark_checked, lv_color_hex(0xffffff));

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_add_style(obj, &style_keyboard, 0);
        lv_obj_add_style(obj, &style_base_light, 0);
        wd_keyboard_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, wd_keyboard_obj_style_enabled_cb, obj, NULL);
        lv_obj_add_style(obj, &style_base_dark, 0);
        wd_keyboard_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, wd_keyboard_obj_style_enabled_cb_2, obj, NULL);
        lv_obj_add_style(obj, &style_keys_light, LV_PART_ITEMS);
        lv_obj_add_style(obj, &style_keys_light_checked, LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_add_style(obj, &style_keys_light_pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
        lv_obj_add_style(obj, &style_keys_dark, LV_PART_ITEMS);
        wd_keyboard_style_keys_dark_ref = &style_keys_dark;
        lv_subject_add_observer_obj(sb_system_theme, wd_keyboard_obj_style_enabled_cb_3, obj, NULL);
        lv_obj_add_style(obj, &style_keys_dark_checked, LV_PART_ITEMS | LV_STATE_CHECKED);
        wd_keyboard_style_keys_dark_checked_ref = &style_keys_dark_checked;
        lv_subject_add_observer_obj(sb_system_theme, wd_keyboard_obj_style_enabled_cb_4, obj, NULL);

        the_root = obj;
    }
    #endif
    wd_keyboard_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void wd_keyboard_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    wd_keyboard_destructor_hook(obj);
}

static void wd_keyboard_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&wd_keyboard_class, e);
    if(res != LV_RESULT_OK) return;

    wd_keyboard_event_hook(e);
}

static void wd_keyboard_obj_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wd_keyboard_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void wd_keyboard_obj_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wd_keyboard_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void wd_keyboard_obj_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wd_keyboard_style_keys_dark_ref, LV_PART_ITEMS, lv_subject_get_int(sb_system_theme) == 1);
}

static void wd_keyboard_obj_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wd_keyboard_style_keys_dark_checked_ref, LV_PART_ITEMS | LV_STATE_CHECKED, lv_subject_get_int(sb_system_theme) == 1);
}
