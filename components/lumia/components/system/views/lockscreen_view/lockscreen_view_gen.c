/**
 * @file lockscreen_view_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "lockscreen_view_gen.h"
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

static lv_style_t * lockscreen_view_style_cont_land_ref; /* set in create(), read by a binding callback */
static void lockscreen_view_container_0_style_bg_image_src_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lockscreen_view_container_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lockscreen_view_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t style_cont;
    static lv_style_t style_cont_land;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&style_cont);
        lv_style_init(&style_cont_land);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, lv_pct(100));
        lv_style_set_text_color(&style_base, lv_color_hex(0xffffff));
        lv_style_set_layout(&style_cont, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_cont, LV_FLEX_FLOW_COLUMN);
        lv_style_set_align(&style_cont, LV_ALIGN_BOTTOM_LEFT);
        lv_style_set_x(&style_cont, 50);
        lv_style_set_y(&style_cont, -250);
        lv_style_set_x(&style_cont_land, 50);
        lv_style_set_y(&style_cont_land, -100);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "lockscreen_view_#");
        lv_subject_add_observer_obj(sb_lockscreen_wallpaper, lockscreen_view_container_0_style_bg_image_src_binding_cb, container_0, NULL);

        lv_obj_add_style(container_0, &style_base, 0);
        lv_obj_t * lock_view = column_create(container_0);
        lv_obj_set_name(lock_view, "lock_view");
        lv_obj_set_width(lock_view, 720);
        lv_obj_set_align(lock_view, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_set_style_pad_bottom(lock_view, 40, 0);
        lv_obj_set_hidden(lock_view, true);
        lv_obj_t * textarea_plain_0 = textarea_plain_create(lock_view);
        lv_textarea_set_password_mode(textarea_plain_0, true);
        lv_textarea_set_text(textarea_plain_0, "1234");

        lock_keypad_create(lock_view);

        lv_obj_t * container_view = container_create(container_0);
        lv_obj_set_name(container_view, "container_view");
        lv_obj_add_style(container_view, &style_base, 0);
        lv_obj_t * container_1 = container_create(container_view);
        lv_obj_set_clickable(container_1, false);
        lv_obj_add_style(container_1, &style_cont, 0);
        lv_obj_add_style(container_1, &style_cont_land, 0);
        lockscreen_view_style_cont_land_ref = &style_cont_land;
        lv_subject_add_observer_obj(sb_system_orientation, lockscreen_view_container_1_style_enabled_cb, container_1, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(container_1);
        lv_label_bind_text(lv_label_0, sb_system_time, NULL);
        lv_obj_set_style_text_font(lv_label_0, font_inter_120, 0);

        lv_obj_t * lv_label_1 = lv_label_create(container_1);
        lv_label_bind_text(lv_label_1, sb_system_date, NULL);
        lv_obj_set_style_text_font(lv_label_1, font_inter_42, 0);

        lv_obj_t * media_card_0 = media_card_create(container_view);
        lv_obj_set_style_pad_top(media_card_0, 100, 0);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lockscreen_view_container_0_style_bg_image_src_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_image_src(obj, lv_subject_get_pointer(sb_lockscreen_wallpaper), 0);
}

static void lockscreen_view_container_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, lockscreen_view_style_cont_land_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

