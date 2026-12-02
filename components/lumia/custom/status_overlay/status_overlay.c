#include "status_overlay.h"

#include "../../lumia.h"
#include "../home_screen/home_screen.h"
#include "../keyboard/keyboard.h"
#include "../lockscreen/lockscreen.h"
#include "../navigation_gesture/navigation_gesture.h"

enum {
    STATUS_DRAG_SLOP = 12,
    STATUS_DRAG_THRESHOLD = 64,
    STATUS_SETTLE_MS = 180,
    STATUS_BAR_FADE_OUT_MS = 90,
    STATUS_BAR_FADE_IN_MS = 140,
};

static lv_obj_t * shared_status_bar;
static lv_obj_t * shared_status_panel;

static struct {
    lv_indev_t * indev;
    lv_point_t origin;
    bool opening;
    bool dragging;
} status_drag;

static void status_panel_set_height(void * obj, int32_t height)
{
    lv_obj_set_height(obj, height);
}

static void status_bar_set_opacity(void * obj, int32_t opacity)
{
    lv_obj_set_style_opa(obj, (lv_opa_t)opacity, LV_PART_MAIN);
}

static void status_bar_fade(lv_opa_t opacity, uint32_t duration)
{
    lv_anim_t anim;
    lv_anim_init(&anim);
    lv_anim_set_var(&anim, shared_status_bar);
    lv_anim_set_exec_cb(&anim, status_bar_set_opacity);
    lv_anim_set_values(&anim, lv_obj_get_style_opa(shared_status_bar, LV_PART_MAIN), opacity);
    lv_anim_set_duration(&anim, duration);
    lv_anim_start(&anim);
}

static void status_panel_settled(lv_anim_t * anim)
{
    lv_obj_t * panel = anim->var;
    bool open = anim->end_value != 0;
    if (open) {
        lv_obj_set_height(panel, lv_pct(100));
    } else {
        lv_obj_add_flag(panel, LV_OBJ_FLAG_HIDDEN);
    }
    status_bar_fade(LV_OPA_COVER, STATUS_BAR_FADE_IN_MS);
    lv_subject_set_int(&sb_status_view_visible, open);
}

static void status_panel_settle(lv_obj_t * panel, int32_t target_height)
{
    lv_obj_update_layout(panel);
    lv_anim_t anim;
    lv_anim_init(&anim);
    lv_anim_set_var(&anim, panel);
    lv_anim_set_exec_cb(&anim, status_panel_set_height);
    lv_anim_set_values(&anim, lv_obj_get_height(panel), target_height);
    lv_anim_set_duration(&anim, STATUS_SETTLE_MS);
    lv_anim_set_path_cb(&anim, lv_anim_path_ease_out);
    lv_anim_set_completed_cb(&anim, status_panel_settled);
    lv_anim_start(&anim);
}

void action_settings_event_cb(lv_event_t * e)
{
    lv_obj_t * panel = shared_status_panel;
    if (panel && !lv_obj_has_flag(panel, LV_OBJ_FLAG_HIDDEN)) {
        status_drag.indev = NULL;
        lv_subject_set_int(&sb_status_view_visible, 0);
        status_bar_fade(LV_OPA_TRANSP, STATUS_BAR_FADE_OUT_MS);
        status_panel_settle(panel, 0);
    }
    lumia_open_settings(lv_event_get_current_target_obj(e));
}

static void status_drag_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * panel = lv_event_get_user_data(e);

    if (code == LV_EVENT_PRESSED) {
        if (lumia_lockscreen_is_visible()) return;

        lv_indev_t * indev = lv_event_get_indev(e);
        if (!indev || lv_indev_get_type(indev) != LV_INDEV_TYPE_POINTER ||
            status_drag.indev || lv_anim_get(panel, status_panel_set_height)) return;

        bool opening = lv_obj_has_flag(panel, LV_OBJ_FLAG_HIDDEN);
        lv_obj_t * target = lv_event_get_current_target(e);
        bool from_handle = lv_obj_get_parent(target) == panel;
        if (opening == from_handle) return;

        status_drag.indev = indev;
        lv_indev_get_point(indev, &status_drag.origin);
        status_drag.opening = opening;
        status_drag.dragging = false;
        return;
    }

    if (code != LV_EVENT_PRESSING && code != LV_EVENT_RELEASED &&
        code != LV_EVENT_PRESS_LOST && code != LV_EVENT_INDEV_RESET) return;
    if (!status_drag.indev || lv_event_get_param(e) != status_drag.indev) return;

    int32_t height = lv_display_get_vertical_resolution(lv_obj_get_display(panel));
    if (code == LV_EVENT_PRESS_LOST || code == LV_EVENT_INDEV_RESET) {
        if (status_drag.dragging) status_panel_settle(panel, status_drag.opening ? 0 : height);
        status_drag.indev = NULL;
        return;
    }

    lv_point_t point;
    lv_indev_get_point(status_drag.indev, &point);
    int32_t dx = point.x - status_drag.origin.x;
    int32_t dy = point.y - status_drag.origin.y;
    int32_t travel = status_drag.opening ? dy : -dy;

    if (!status_drag.dragging && travel >= STATUS_DRAG_SLOP && travel > LV_ABS(dx)) {
        status_drag.dragging = true;
        if (status_drag.opening) lumia_keyboard_close();
        lv_subject_set_int(&sb_status_view_visible, 0);
        status_bar_fade(LV_OPA_TRANSP, STATUS_BAR_FADE_OUT_MS);
    }
    if (status_drag.dragging) {
        int32_t panel_height = (status_drag.opening ? 0 : height) + dy;
        lv_obj_set_height(panel, LV_CLAMP(0, panel_height, height));
        lv_obj_remove_flag(panel, LV_OBJ_FLAG_HIDDEN);
    }

    if (code == LV_EVENT_RELEASED) {
        if (status_drag.dragging) {
            bool open = travel >= STATUS_DRAG_THRESHOLD ? status_drag.opening : !status_drag.opening;
            status_panel_settle(panel, open ? height : 0);
        }
        status_drag.indev = NULL;
    }
}

static void status_drag_enable(lv_obj_t * target, lv_obj_t * panel)
{
    lv_obj_add_flag(target, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK);
    lv_obj_remove_flag(target, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_CHAIN);
    lv_obj_add_event_cb(target, status_drag_cb, LV_EVENT_ALL, panel);
}

bool lumia_status_overlay_lock(bool animated, void (*ready)(void))
{
    if (!shared_status_bar) return false;
    lumia_keyboard_close();
    return lumia_lockscreen_show(shared_status_bar, animated, ready);
}

void lumia_status_overlay_init(void)
{
    if (shared_status_bar) return;

    lv_obj_t * layer = lv_layer_top();


    /* Keep the keyboard beneath the navigation bar, shade and lock screen. */
    lumia_keyboard_init(layer);
    lumia_navigation_gesture_init(layer);

    lv_obj_t * panel = status_view_create(layer);
    shared_status_panel = panel;
    lv_obj_null_on_delete(&shared_status_panel);
    lv_obj_add_flag(panel, LV_OBJ_FLAG_FLOATING | LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(panel, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_CHAIN);
    lv_obj_align(panel, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_set_height(panel, 0);

    /* Keep the shared bar above the shade and lock screen. */
    shared_status_bar = status_bar_create(layer);
    lv_obj_null_on_delete(&shared_status_bar);
    lumia_lockscreen_show(shared_status_bar, false, NULL);

    /* Capture presses across the whole bar, including over its indicators. */
    lv_obj_t * hit_area = lv_obj_create(shared_status_bar);
    lv_obj_remove_style_all(hit_area);
    lv_obj_add_flag(hit_area, LV_OBJ_FLAG_FLOATING);
    lv_obj_set_size(hit_area, lv_pct(100), lv_pct(100));
    lv_obj_center(hit_area);
    status_drag_enable(hit_area, panel);
    status_drag_enable(shared_status_bar, panel);

    /* The bottom drag handle is the final child in status_view.xml. */
    status_drag_enable(lv_obj_get_child(panel, -1), panel);
}
