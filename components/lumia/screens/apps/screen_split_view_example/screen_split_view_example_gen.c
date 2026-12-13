/**
 * @file screen_split_view_example_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_split_view_example_gen.h"
#include "../../../lumia.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <subjects>: one per instance, not settable from outside */
    lv_subject_t * split_selection;
} screen_split_view_example_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static void screen_split_view_example_destroy_instance(screen_split_view_example_t * inst);
static void screen_split_view_example_delete_cb(lv_event_t * e);
static void screen_split_view_example_app_split_view_0_detail_open_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_split_view_example_first_item_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_split_view_example_set_subject_cb(lv_event_t * e);
static void screen_split_view_example_second_item_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_split_view_example_set_subject_cb_2(lv_event_t * e);
static void screen_split_view_example_app_title_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_split_view_example_set_subject_cb_3(lv_event_t * e);
static void screen_split_view_example_wp_title_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_split_view_example_wp_title_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_split_view_example_wp_title_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_split_view_example_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    screen_split_view_example_t * inst = lv_malloc(sizeof(screen_split_view_example_t));
    lv_memzero(inst, sizeof(screen_split_view_example_t));
    inst->split_selection = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(inst->split_selection, 0);
    lv_subject_set_max_value_int(inst->split_selection, 2);
    lv_subject_set_int(inst->split_selection, 0);

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_split_view_example_#");
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * app_split_view_0 = app_split_view_create(lv_obj_0, lv_subject_get_int(inst->split_selection) != 0);
        lv_subject_add_observer_obj(inst->split_selection, screen_split_view_example_app_split_view_0_detail_open_binding_cb, app_split_view_0, inst);
        lv_obj_t * app_split_view_0_app_main = app_split_view_get_app_main(app_split_view_0);
        if (app_split_view_0_app_main) {
        app_title_create(app_split_view_0_app_main, icon_app_settings, "items");

        lv_obj_t * column_0 = column_create(app_split_view_0_app_main);
        lv_obj_set_width(column_0, lv_pct(100));
        lv_obj_set_flex_grow(column_0, 1);
        lv_obj_set_style_pad_all(column_0, 24, 0);
        lv_obj_t * first_item = wp_button_create(column_0, "first_item", "none");
        lv_obj_set_name(first_item, "first_item");
        lv_obj_set_width(first_item, lv_pct(100));
        lv_subject_add_observer_obj(inst->split_selection, screen_split_view_example_first_item_checked_binding_cb, first_item, inst);
        lv_obj_add_event_cb(first_item, screen_split_view_example_set_subject_cb, LV_EVENT_CLICKED, inst);

        lv_obj_t * second_item = wp_button_create(column_0, "second_item", "none");
        lv_obj_set_name(second_item, "second_item");
        lv_obj_set_width(second_item, lv_pct(100));
        lv_subject_add_observer_obj(inst->split_selection, screen_split_view_example_second_item_checked_binding_cb, second_item, inst);
        lv_obj_add_event_cb(second_item, screen_split_view_example_set_subject_cb_2, LV_EVENT_CLICKED, inst);
        } else {
        LV_LOG_WARN("`app_main` slot of `app_split_view_0` doesn't exist");
        }

        lv_obj_t * app_split_view_0_app_detail = app_split_view_get_app_detail(app_split_view_0);
        if (app_split_view_0_app_detail) {
        lv_obj_t * app_title_1 = app_title_create(app_split_view_0_app_detail, icon_app_settings, "items");
        lv_subject_add_observer_obj(sb_system_orientation, screen_split_view_example_app_title_1_hidden_binding_cb, app_title_1, NULL);
        lv_obj_t * a1_image_0 = a1_image_create(app_title_1);
        lv_image_set_src(a1_image_0, icon_back);
        lv_obj_set_clickable(a1_image_0, true);
        lv_obj_add_style(a1_image_0, &style_icon_pressed, LV_STATE_PRESSED);
        lv_obj_add_event_cb(a1_image_0, screen_split_view_example_set_subject_cb_3, LV_EVENT_CLICKED, inst);

        lv_obj_t * column_1 = column_create(app_split_view_0_app_detail);
        lv_obj_set_width(column_1, lv_pct(100));
        lv_obj_set_flex_grow(column_1, 1);
        lv_obj_set_style_pad_all(column_1, 24, 0);
        lv_obj_set_style_pad_top(column_1, 100, 0);
        lv_obj_t * wp_title_0 = wp_title_create(column_1);
        lv_label_set_translation_tag(wp_title_0, "select_item");
        lv_subject_add_observer_obj(inst->split_selection, screen_split_view_example_wp_title_0_hidden_binding_cb, wp_title_0, inst);

        lv_obj_t * wp_title_1 = wp_title_create(column_1);
        lv_label_set_translation_tag(wp_title_1, "first_item");
        lv_subject_add_observer_obj(inst->split_selection, screen_split_view_example_wp_title_1_hidden_binding_cb, wp_title_1, inst);

        lv_obj_t * wp_title_2 = wp_title_create(column_1);
        lv_label_set_translation_tag(wp_title_2, "second_item");
        lv_subject_add_observer_obj(inst->split_selection, screen_split_view_example_wp_title_2_hidden_binding_cb, wp_title_2, inst);
        } else {
        LV_LOG_WARN("`app_detail` slot of `app_split_view_0` doesn't exist");
        }

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, screen_split_view_example_delete_cb, LV_EVENT_DELETE, inst);
    else screen_split_view_example_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_split_view_example_destroy_instance(screen_split_view_example_t * inst)
{
    lv_subject_delete(inst->split_selection);
    lv_free(inst);
}

static void screen_split_view_example_delete_cb(lv_event_t * e)
{
    screen_split_view_example_destroy_instance(lv_event_get_user_data(e));
}

static void screen_split_view_example_app_split_view_0_detail_open_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    screen_split_view_example_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    app_split_view_set_detail_open(obj, lv_subject_get_int(inst->split_selection) != 0);
}

static void screen_split_view_example_first_item_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    screen_split_view_example_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_checked(obj, lv_subject_get_int(inst->split_selection) == 1);
}

static void screen_split_view_example_set_subject_cb(lv_event_t * e)
{
    screen_split_view_example_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(inst->split_selection, 1);
}

static void screen_split_view_example_second_item_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    screen_split_view_example_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_checked(obj, lv_subject_get_int(inst->split_selection) == 2);
}

static void screen_split_view_example_set_subject_cb_2(lv_event_t * e)
{
    screen_split_view_example_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(inst->split_selection, 2);
}

static void screen_split_view_example_app_title_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_system_orientation) == 1);
}

static void screen_split_view_example_set_subject_cb_3(lv_event_t * e)
{
    screen_split_view_example_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(inst->split_selection, 0);
}

static void screen_split_view_example_wp_title_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    screen_split_view_example_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->split_selection) != 0);
}

static void screen_split_view_example_wp_title_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    screen_split_view_example_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->split_selection) != 1);
}

static void screen_split_view_example_wp_title_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    screen_split_view_example_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->split_selection) != 2);
}

