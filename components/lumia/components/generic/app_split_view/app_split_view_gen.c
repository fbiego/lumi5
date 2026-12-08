/**
 * @file app_split_view_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "app_split_view_gen.h"
#include "../../../lumia.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * detail_open;
} app_split_view_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t app_split_view_get_instance_event;
static void app_split_view_get_instance_cb(lv_event_t * e);
static app_split_view_t * app_split_view_get_instance(lv_obj_t * obj);
static void app_split_view_destroy_instance(app_split_view_t * inst);
static void app_split_view_delete_cb(lv_event_t * e);
static lv_style_t * app_split_view_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_split_view_style_base_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_split_view_style_split_landscape_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_split_view_style_landscape_right_pad_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_split_view_style_portrait_bottom_pad_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_split_view_style_main_landscape_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_split_view_style_detail_landscape_ref; /* set in create(), read by a binding callback */
static void app_split_view_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void app_split_view_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void app_split_view_container_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void app_split_view_container_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);
static void app_split_view_container_0_style_enabled_cb_5(lv_observer_t * observer, lv_subject_t * subject);
static void app_split_view_app_main_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void app_split_view_app_detail_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void app_split_view_app_detail_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void app_split_view_app_detail_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void app_split_view_app_detail_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * app_split_view_create(lv_obj_t * parent, int32_t detail_open)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_split;
    static lv_style_t style_split_landscape;
    static lv_style_t style_pane;
    static lv_style_t style_main_landscape;
    static lv_style_t style_detail;
    static lv_style_t style_detail_landscape;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_split);
        lv_style_init(&style_split_landscape);
        lv_style_init(&style_pane);
        lv_style_init(&style_main_landscape);
        lv_style_init(&style_detail);
        lv_style_init(&style_detail_landscape);

        lv_style_set_width(&style_split, lv_pct(100));
        lv_style_set_height(&style_split, lv_pct(100));
        lv_style_set_bg_opa(&style_split, 255);
        lv_style_set_layout(&style_split_landscape, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_split_landscape, LV_FLEX_FLOW_ROW);
        lv_style_set_width(&style_pane, lv_pct(100));
        lv_style_set_height(&style_pane, lv_pct(100));
        lv_style_set_layout(&style_pane, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_pane, LV_FLEX_FLOW_COLUMN);
        lv_style_set_width(&style_main_landscape, lv_pct(44));
        lv_style_set_bg_color(&style_main_landscape, lv_color_hex(0x3b3b3b));
        lv_style_set_bg_opa(&style_main_landscape, 150);
        lv_style_set_bg_opa(&style_detail, 255);
        lv_style_set_flex_grow(&style_detail_landscape, 1);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(app_split_view_get_instance_event == 0) app_split_view_get_instance_event = lv_event_register_id();
    app_split_view_t * inst = lv_malloc(sizeof(app_split_view_t));
    lv_memzero(inst, sizeof(app_split_view_t));
    inst->detail_open = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->detail_open, detail_open);

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "app_split_view_#");
        lv_obj_add_event_cb(container_0, app_split_view_get_instance_cb, app_split_view_get_instance_event, inst);
        lv_obj_set_scrollable(container_0, false);

        lv_obj_add_style(container_0, &style_split, 0);
        lv_obj_add_style(container_0, &style_base_light, 0);
        app_split_view_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, app_split_view_container_0_style_enabled_cb, container_0, NULL);
        lv_obj_add_style(container_0, &style_base_dark, 0);
        app_split_view_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, app_split_view_container_0_style_enabled_cb_2, container_0, NULL);
        lv_obj_add_style(container_0, &style_split_landscape, 0);
        app_split_view_style_split_landscape_ref = &style_split_landscape;
        lv_subject_add_observer_obj(sb_system_orientation, app_split_view_container_0_style_enabled_cb_3, container_0, NULL);
        lv_obj_add_style(container_0, &style_landscape_right_pad, 0);
        app_split_view_style_landscape_right_pad_ref = &style_landscape_right_pad;
        lv_subject_add_observer_obj(sb_system_pad_right, app_split_view_container_0_style_enabled_cb_4, container_0, NULL);
        lv_obj_add_style(container_0, &style_portrait_bottom_pad, 0);
        app_split_view_style_portrait_bottom_pad_ref = &style_portrait_bottom_pad;
        lv_subject_add_observer_obj(sb_system_pad_bottom, app_split_view_container_0_style_enabled_cb_5, container_0, NULL);
        lv_obj_t * app_main = container_create(container_0);
        lv_obj_set_name(app_main, "app_main");
        lv_obj_set_scrollable(app_main, false);
        lv_obj_add_style(app_main, &style_pane, 0);
        lv_obj_add_style(app_main, &style_main_landscape, 0);
        app_split_view_style_main_landscape_ref = &style_main_landscape;
        lv_subject_add_observer_obj(sb_system_orientation, app_split_view_app_main_style_enabled_cb, app_main, NULL);

        lv_obj_t * app_detail = container_create(container_0);
        lv_obj_set_name(app_detail, "app_detail");
        lv_obj_set_scrollable(app_detail, false);
        lv_subject_add_observer_obj(sb_system_orientation, app_split_view_app_detail_hidden_binding_cb, app_detail, inst);
        lv_subject_add_observer_obj(inst->detail_open, app_split_view_app_detail_hidden_binding_cb, app_detail, inst);
        lv_obj_add_style(app_detail, &style_pane, 0);
        lv_obj_add_style(app_detail, &style_detail, 0);
        lv_obj_add_style(app_detail, &style_base_light, 0);
        app_split_view_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, app_split_view_app_detail_style_enabled_cb, app_detail, NULL);
        lv_obj_add_style(app_detail, &style_base_dark, 0);
        app_split_view_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, app_split_view_app_detail_style_enabled_cb_2, app_detail, NULL);
        lv_obj_add_style(app_detail, &style_detail_landscape, 0);
        app_split_view_style_detail_landscape_ref = &style_detail_landscape;
        lv_subject_add_observer_obj(sb_system_orientation, app_split_view_app_detail_style_enabled_cb_3, app_detail, NULL);

        the_root = container_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, app_split_view_delete_cb, LV_EVENT_DELETE, inst);
    else app_split_view_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void app_split_view_set_detail_open(lv_obj_t * obj, int32_t detail_open)
{
    app_split_view_t * inst = app_split_view_get_instance(obj);
    if(inst) lv_subject_set_int(inst->detail_open, detail_open);
}

int32_t app_split_view_get_detail_open(lv_obj_t * obj)
{
    app_split_view_t * inst = app_split_view_get_instance(obj);
    return inst ? (int32_t)lv_subject_get_int(inst->detail_open) : (int32_t)0;
}

lv_obj_t * app_split_view_get_app_main(lv_obj_t *parent)
{
    return lv_obj_find_by_name(parent, "app_main");
}

lv_obj_t * app_split_view_get_app_detail(lv_obj_t *parent)
{
    return lv_obj_find_by_name(parent, "app_detail");
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void app_split_view_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static app_split_view_t * app_split_view_get_instance(lv_obj_t * obj)
{
    app_split_view_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, app_split_view_get_instance_event, &inst);
    }
    return inst;
}

static void app_split_view_destroy_instance(app_split_view_t * inst)
{
    lv_subject_delete(inst->detail_open);
    lv_free(inst);
}

static void app_split_view_delete_cb(lv_event_t * e)
{
    app_split_view_destroy_instance(lv_event_get_user_data(e));
}

static void app_split_view_container_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_split_view_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void app_split_view_container_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_split_view_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void app_split_view_container_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_split_view_style_split_landscape_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

static void app_split_view_container_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_split_view_style_landscape_right_pad_ref, 0, lv_subject_get_int(sb_system_pad_right) == 1);
}

static void app_split_view_container_0_style_enabled_cb_5(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_split_view_style_portrait_bottom_pad_ref, 0, lv_subject_get_int(sb_system_pad_bottom) == 1);
}

static void app_split_view_app_main_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_split_view_style_main_landscape_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

static void app_split_view_app_detail_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    app_split_view_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(sb_system_orientation) == 0 && lv_subject_get_int(inst->detail_open) == 0);
}

static void app_split_view_app_detail_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_split_view_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void app_split_view_app_detail_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_split_view_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void app_split_view_app_detail_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_split_view_style_detail_landscape_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

