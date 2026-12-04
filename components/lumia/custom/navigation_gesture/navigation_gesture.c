#include "navigation_gesture.h"

#include "../home_screen/home_screen.h"
#include "../status_overlay/status_overlay.h"

enum {
    NAVIGATION_SWIPE_EDGE_SIZE = 24,
    NAVIGATION_SWIPE_THRESHOLD = 64,
    NAVIGATION_LANDSCAPE_RIGHT = 1,
};

static struct {
    lv_indev_t * indev;
    lv_point_t origin;
} navigation_swipe;
static void (*sleep_handler)(void);

void lumia_navigation_set_sleep_handler(void (*handler)(void))
{
    sleep_handler = handler;
}

static void navigation_swipe_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_PRESSED) {
        lv_indev_t * indev = lv_event_get_indev(e);
        if (navigation_swipe.indev || !indev || lv_indev_get_type(indev) != LV_INDEV_TYPE_POINTER) return;
        navigation_swipe.indev = indev;
        lv_indev_get_point(indev, &navigation_swipe.origin);
        return;
    }

    if (!navigation_swipe.indev || lv_event_get_param(e) != navigation_swipe.indev) return;
    if (code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST || code == LV_EVENT_INDEV_RESET) {
        navigation_swipe.indev = NULL;
        return;
    }
    if (code != LV_EVENT_PRESSING) return;

    lv_point_t point;
    lv_indev_get_point(navigation_swipe.indev, &point);
    bool on_right = lv_subject_get_int(sb_system_orientation) == NAVIGATION_LANDSCAPE_RIGHT;
    int32_t left = navigation_swipe.origin.x - point.x;
    int32_t up = navigation_swipe.origin.y - point.y;
    int32_t inward = on_right ? left : up;
    int32_t across = on_right ? up : left;
    if (inward < NAVIGATION_SWIPE_THRESHOLD || inward <= LV_ABS(across)) return;

    /* Consume the rest of the swipe so it cannot click a navigation button. */
    lv_indev_wait_release(navigation_swipe.indev);
    navigation_swipe.indev = NULL;
    if (lumia_subject_get_navbar_hideable()) {
        lv_subject_set_int(sb_navbar_visible, !lv_subject_get_int(sb_navbar_visible));
    }
}

static void navigation_swipe_enable(lv_obj_t * target)
{
    lv_obj_set_clickable(target, true);
    lv_obj_set_press_lock(target, true);
    lv_obj_set_scrollable(target, false);
    lv_obj_set_scroll_chain(target, false);
    lv_obj_add_event_cb(target, navigation_swipe_cb, LV_EVENT_ALL, NULL);
}

static void navigation_swipe_update_edge(lv_observer_t * observer, lv_subject_t * subject)
{
    lv_obj_t * edge = lv_observer_get_target(observer);
    bool on_right = lv_subject_get_int(subject) == NAVIGATION_LANDSCAPE_RIGHT;
    if (on_right) {
        lv_obj_set_size(edge, NAVIGATION_SWIPE_EDGE_SIZE, lv_pct(100));
        lv_obj_align(edge, LV_ALIGN_RIGHT_MID, 0, 0);
    } else {
        lv_obj_set_size(edge, lv_pct(100), NAVIGATION_SWIPE_EDGE_SIZE);
        lv_obj_align(edge, LV_ALIGN_BOTTOM_MID, 0, 0);
    }
}

static void navigation_hideable_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    lv_obj_t * edge = lv_observer_get_target(observer);
    bool hideable = lv_subject_get_int(subject) != 0;
    lv_obj_set_hidden(edge, !hideable);
    if (!hideable) {
        lv_subject_set_int(sb_navbar_visible, 1);
    }
}

static void navigation_sleep_cb(lv_event_t * e)
{
    (void)e;
    if (sleep_handler) sleep_handler();
    else lumia_status_overlay_lock(true, NULL);
}

static void show_navigation(lv_obj_t * obj, bool value)
{
    lv_obj_set_hidden(obj, !value);
}

void lumia_navigation_gesture_init(lv_obj_t * layer)
{
    /* Keep a swipe target on the bar's edge when the bar is hidden. */
    lv_obj_t * edge = lv_obj_create(layer);
    lv_obj_remove_style_all(edge);
    lv_subject_add_observer_obj(sb_system_orientation, navigation_swipe_update_edge, edge, NULL);

    lv_obj_t * navigation = navigation_bar_create(layer);
    lv_subject_set_int(sb_navbar_visible, 1);
    lv_obj_bind_bool(navigation, sb_navbar_visible, show_navigation);
    lv_subject_add_observer_obj(sb_navbar_hideable, navigation_hideable_cb, edge, NULL);

    navigation_swipe_enable(edge);
    navigation_swipe_enable(navigation);
    for (uint32_t i = 0; i < lv_obj_get_child_count(navigation); i++) {
        navigation_swipe_enable(lv_obj_get_child(navigation, i));
    }

    lv_obj_t * home_button = lv_obj_get_child_by_name(navigation, "nav_home");
    if (home_button) {
        lv_obj_add_event_cb(home_button, lumia_home_button_cb, LV_EVENT_CLICKED, NULL);
    }

    lv_obj_t * back_button = lv_obj_get_child_by_name(navigation, "nav_back");
    if (back_button) {
        lv_obj_set_click_focusable(back_button, true);
        lv_obj_add_event_cb(back_button, lumia_back_button_cb, LV_EVENT_CLICKED, NULL);
    }

    lv_obj_t * sleep_button = lv_obj_get_child_by_name(navigation, "nav_sleep");
    if (sleep_button) {
        lv_obj_add_event_cb(sleep_button, navigation_sleep_cb, LV_EVENT_CLICKED, NULL);
    }
}
