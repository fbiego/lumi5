#include "lockscreen.h"

#include "../keyboard/keyboard.h"

enum {
    LOCKSCREEN_DRAG_SLOP = 12,
    LOCKSCREEN_PROGRESS_MAX = 1024,
    LOCKSCREEN_UNLOCK_THRESHOLD = LOCKSCREEN_PROGRESS_MAX / 5,
    LOCKSCREEN_SETTLE_MS = 200,
    LOCKSCREEN_ENTRY_MS = 260,
    LOCKSCREEN_TAP_SLOP = 24,
    LOCKSCREEN_TAP_MS = 300,
    LOCKSCREEN_DOUBLE_TAP_MS = 400,
    LOCKSCREEN_DOUBLE_TAP_RADIUS = 64,
};

static lv_obj_t * lockscreen;
static lv_obj_t * clock_view;
static lv_obj_t * swipe_input;
static lv_obj_t * pin_view;
static lv_obj_t * pin_field;
static void (*entry_ready)(void);
static void (*sound_handler)(bool locked);
static void (*sleep_handler)(void);
static bool (*pin_validator)(const char *pin);
static struct {
    lv_indev_t * indev;
    lv_point_t origin;
    lv_point_t first_tap;
    uint32_t press_tick;
    uint32_t first_tap_tick;
    int32_t progress;
    bool dragging;
    bool tap_moved;
    bool waiting_for_second_tap;
} lockscreen_drag;

void lumia_lockscreen_set_sound_handler(void (*handler)(bool locked))
{
    sound_handler = handler;
}

void lumia_lockscreen_set_sleep_handler(void (*handler)(void))
{
    sleep_handler = handler;
}

void lumia_lockscreen_set_pin_validator(bool (*validator)(const char *pin))
{
    pin_validator = validator;
}

static void lockscreen_set_offset(void * var, int32_t progress)
{
    lv_obj_t * view = var;
    int32_t height = lv_display_get_vertical_resolution(lv_obj_get_display(view));
    lv_obj_set_style_translate_y(view, -height * progress / LOCKSCREEN_PROGRESS_MAX, LV_PART_MAIN);
}

static void lockscreen_set_progress(void * var, int32_t progress)
{
    lv_obj_t * content = var;
    lockscreen_drag.progress = progress;
    lockscreen_set_offset(content, progress);
    lv_obj_set_style_opa(content, (lv_opa_t)(LV_OPA_COVER * (LOCKSCREEN_PROGRESS_MAX - progress) /
                                            LOCKSCREEN_PROGRESS_MAX), LV_PART_MAIN);
}

static void lockscreen_unlock(void)
{
    lv_obj_delete(lockscreen);
    lumia_subject_set_lockscreen_visible(0);
    if (sound_handler && lumia_subject_get_sounds_lock()) sound_handler(false);
}

static void pin_key_clicked(lv_event_t * e)
{
    lv_obj_t * key = lv_event_get_current_target_obj(e);
    lv_obj_t * label = lv_obj_get_child_by_type(key, 0, &lv_label_class);
    const char * digit = label ? lv_label_get_text(label) : "";
    lumia_keyboard_play_key_sound();
    if (digit[0] == '\0') {
        lv_textarea_delete_char(pin_field);
        return;
    }

    lv_textarea_add_char(pin_field, digit[0]);
    const char * pin = lv_textarea_get_text(pin_field);
    if (lv_strlen(pin) != 4) return;

    bool accepted = pin_validator && pin_validator(pin);
    lv_textarea_set_text(pin_field, "");
    if (accepted) {
        lockscreen_unlock();
    } else {
        lv_textarea_set_placeholder_text(pin_field, "Incorrect PIN");
    }
}

static void lockscreen_swipe_complete(lv_anim_t * anim)
{
    (void)anim;
    if (!pin_validator) {
        lockscreen_unlock();
        return;
    }

    if (!pin_field) {
        // Keep the device locked if the PIN controls could not be created.
        lockscreen_set_progress(clock_view, 0);
        return;
    }
    lv_obj_set_hidden(clock_view, true);
    lv_obj_set_hidden(swipe_input, true);
    lv_obj_set_hidden(pin_view, false);
}

static void prepare_pin_view(lv_obj_t * view)
{
    pin_view = lv_obj_get_child_by_name(view, "lock_view");
    pin_field = NULL;
    if (!pin_view) return;

    lv_obj_t * keypad = lv_obj_get_child(pin_view, 1);
    if (!keypad || lv_obj_get_child_count(keypad) != 12) return;
    pin_field = lv_obj_get_child_by_type(pin_view, 0, &lv_textarea_class);
    if (!pin_field) return;

    lv_textarea_set_text(pin_field, "");
    lv_textarea_set_one_line(pin_field, true);
    lv_textarea_set_max_length(pin_field, 4);
    lv_textarea_set_accepted_chars(pin_field, "0123456789");
    lv_textarea_set_password_show_time(pin_field, 0);
    lv_textarea_set_placeholder_text(pin_field, "----");
    lv_obj_set_clickable(pin_field, false);
    lv_obj_set_scrollable(pin_view, false);
    lv_obj_set_scrollable(keypad, false);

    for (uint32_t i = 0; i < lv_obj_get_child_count(keypad); i++) {
        lv_obj_t * key = lv_obj_get_child(keypad, i);
        if (lv_obj_has_state(key, LV_STATE_DISABLED)) continue;
        lv_obj_set_clickable(key, true);
        lv_obj_add_event_cb(key, pin_key_clicked, LV_EVENT_CLICKED, NULL);
    }
}

static void lockscreen_finish_entry(void (*ready)(void))
{
    if (sound_handler && lumia_subject_get_sounds_lock()) sound_handler(true);
    if (ready) ready();
}

static void lockscreen_entry_complete(lv_anim_t * anim)
{
    (void)anim;
    void (*ready)(void) = entry_ready;
    entry_ready = NULL;
    lockscreen_finish_entry(ready);
}

static void lockscreen_slide_in(lv_obj_t * view, void (*ready)(void))
{
    lv_anim_t anim;
    lv_anim_init(&anim);
    lv_anim_set_var(&anim, view);
    lv_anim_set_exec_cb(&anim, lockscreen_set_offset);
    lv_anim_set_values(&anim, LOCKSCREEN_PROGRESS_MAX, 0);
    lv_anim_set_duration(&anim, LOCKSCREEN_ENTRY_MS);
    lv_anim_set_path_cb(&anim, lv_anim_path_ease_out);
    lv_anim_set_completed_cb(&anim, lockscreen_entry_complete);
    entry_ready = ready;
    if (!lv_anim_start(&anim)) {
        lockscreen_set_offset(view, 0);
        lockscreen_entry_complete(NULL);
    }
}

static void lockscreen_settle(lv_obj_t * content, bool unlock)
{
    lv_anim_t anim;
    lv_anim_init(&anim);
    lv_anim_set_var(&anim, content);
    lv_anim_set_exec_cb(&anim, lockscreen_set_progress);
    lv_anim_set_values(&anim, lockscreen_drag.progress, unlock ? LOCKSCREEN_PROGRESS_MAX : 0);
    lv_anim_set_duration(&anim, LOCKSCREEN_SETTLE_MS);
    lv_anim_set_path_cb(&anim, lv_anim_path_ease_out);
    if (unlock) lv_anim_set_completed_cb(&anim, lockscreen_swipe_complete);
    if (!lv_anim_start(&anim)) {
        lockscreen_set_progress(content, unlock ? LOCKSCREEN_PROGRESS_MAX : 0);
        if (unlock) lockscreen_swipe_complete(NULL);
    }
}

static void lockscreen_tap(lv_point_t point)
{
    if (!sleep_handler) return;
    bool double_tap = lockscreen_drag.waiting_for_second_tap &&
                      lv_tick_elaps(lockscreen_drag.first_tap_tick) <= LOCKSCREEN_DOUBLE_TAP_MS &&
                      LV_ABS(point.x - lockscreen_drag.first_tap.x) <= LOCKSCREEN_DOUBLE_TAP_RADIUS &&
                      LV_ABS(point.y - lockscreen_drag.first_tap.y) <= LOCKSCREEN_DOUBLE_TAP_RADIUS;
    lockscreen_drag.waiting_for_second_tap = !double_tap;
    if (double_tap) {
        sleep_handler();
    } else {
        lockscreen_drag.first_tap = point;
        lockscreen_drag.first_tap_tick = lv_tick_get();
    }
}

static void lockscreen_touch_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * content = lv_event_get_user_data(e);
    lv_obj_t * target = lv_event_get_current_target_obj(e);
    if (lv_event_get_target_obj(e) != target) return;
    bool swipe_enabled = target == swipe_input;
    if (!swipe_enabled && (!pin_view || lv_obj_is_hidden(pin_view))) return;

    if (code == LV_EVENT_PRESSED) {
        lv_indev_t * indev = lv_event_get_indev(e);
        if (!indev || lv_indev_get_type(indev) != LV_INDEV_TYPE_POINTER ||
            lockscreen_drag.indev || lv_anim_get(content, lockscreen_set_progress) ||
            lv_anim_get(lv_obj_get_parent(content), lockscreen_set_offset)) return;

        lockscreen_drag.indev = indev;
        lockscreen_drag.dragging = false;
        lockscreen_drag.tap_moved = false;
        lockscreen_drag.press_tick = lv_tick_get();
        lv_indev_get_point(indev, &lockscreen_drag.origin);
        return;
    }

    if (!lockscreen_drag.indev || lv_event_get_param(e) != lockscreen_drag.indev) return;
    if (code == LV_EVENT_PRESS_LOST || code == LV_EVENT_INDEV_RESET) {
        lockscreen_drag.indev = NULL;
        lockscreen_drag.waiting_for_second_tap = false;
        if (lockscreen_drag.dragging) lockscreen_settle(content, false);
        return;
    }
    if (code != LV_EVENT_PRESSING && code != LV_EVENT_RELEASED) return;

    lv_point_t point;
    lv_indev_get_point(lockscreen_drag.indev, &point);
    int32_t up = lockscreen_drag.origin.y - point.y;
    int32_t across = point.x - lockscreen_drag.origin.x;
    if (LV_ABS(up) > LOCKSCREEN_TAP_SLOP || LV_ABS(across) > LOCKSCREEN_TAP_SLOP) {
        lockscreen_drag.tap_moved = true;
    }
    if (swipe_enabled && !lockscreen_drag.dragging && up >= LOCKSCREEN_DRAG_SLOP && up > LV_ABS(across)) {
        lockscreen_drag.dragging = true;
        lockscreen_drag.waiting_for_second_tap = false;
    }
    if (lockscreen_drag.dragging) {
        int32_t height = lv_display_get_vertical_resolution(lv_obj_get_display(content));
        int32_t progress = LV_CLAMP(0, up, height) * LOCKSCREEN_PROGRESS_MAX / height;
        lockscreen_set_progress(content, progress);
    }
    if (code == LV_EVENT_RELEASED) {
        lockscreen_drag.indev = NULL;
        if (lockscreen_drag.dragging) {
            lockscreen_settle(content, lockscreen_drag.progress >= LOCKSCREEN_UNLOCK_THRESHOLD);
        } else if (!lockscreen_drag.tap_moved &&
                   lv_tick_elaps(lockscreen_drag.press_tick) <= LOCKSCREEN_TAP_MS) {
            lockscreen_tap(point);
        } else {
            lockscreen_drag.waiting_for_second_tap = false;
        }
    }
}

static void legacy_clock_orientation_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    lv_obj_t * clock = lv_observer_get_target(observer);
    lv_obj_set_y(clock, lv_subject_get_int(subject) == 1 ? -100 : -250);
}

static lv_obj_t * lockscreen_content(lv_obj_t * view)
{
    lv_obj_t * content = lv_obj_get_child_by_name(view, "container_view");
    if (content) return content;

    /* Match the current XML layout when using the older C export. */
    lv_obj_bind_style_prop(view, LV_STYLE_BG_IMAGE_SRC, LV_PART_MAIN, sb_lockscreen_wallpaper);
    lv_obj_t * clock = lv_obj_get_child(view, 0);
    content = container_create(view);
    lv_obj_set_name(content, "container_view");
    lv_obj_set_size(content, lv_pct(100), lv_pct(100));
    if (clock) {
        lv_obj_set_parent(clock, content);
        lv_subject_add_observer_obj(sb_system_orientation, legacy_clock_orientation_cb, clock, NULL);
    }
    return content;
}

bool lumia_lockscreen_is_visible(void)
{
    return lockscreen != NULL;
}

bool lumia_lockscreen_show(lv_obj_t * status_bar, bool animated, void (*ready)(void))
{
    lockscreen_drag.waiting_for_second_tap = false;
    if (lockscreen) {
        if (pin_field && !lv_obj_is_hidden(pin_view)) {
            lv_textarea_set_text(pin_field, "");
            lv_textarea_set_placeholder_text(pin_field, "----");
            lv_obj_set_hidden(pin_view, true);
            lockscreen_set_progress(clock_view, 0);
            lv_obj_set_hidden(clock_view, false);
            lv_obj_set_hidden(swipe_input, false);
        }
        if (ready) ready();
        return true;
    }

    lockscreen = container_create(lv_obj_get_parent(status_bar));
    if (!lockscreen) return false;

    lv_obj_null_on_delete(&lockscreen);
    lv_obj_t * view = lockscreen_view_create(lockscreen);
    if (!view) {
        lv_obj_delete(lockscreen);
        return false;
    }

    lv_obj_move_to_index(lockscreen, lv_obj_get_index(status_bar));
    lockscreen_drag.indev = NULL;
    lockscreen_drag.progress = 0;
    lockscreen_drag.dragging = false;
    lv_obj_set_size(lockscreen, lv_pct(100), lv_pct(100));
    lv_obj_set_clickable(lockscreen, true);
    lv_obj_set_floating(lockscreen, true);
    lv_obj_set_scrollable(lockscreen, false);
    lv_obj_set_scroll_chain(lockscreen,  false);
    lv_obj_set_scrollable(view, false);
    lv_obj_set_scroll_chain(view, false);
    lv_obj_set_style_bg_color(view, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(view, LV_OPA_COVER, LV_PART_MAIN);

    clock_view = lockscreen_content(view);
    prepare_pin_view(view);
    lv_obj_set_clickable(view, true);
    lv_obj_set_press_lock(view, true);
    lv_obj_add_event_cb(view, lockscreen_touch_cb, LV_EVENT_ALL, clock_view);
    /* Keep input blocked across the display even while the view is sliding in. */
    swipe_input = lv_obj_create(lockscreen);
    lv_obj_remove_style_all(swipe_input);
    lv_obj_set_size(swipe_input, lv_pct(100), lv_pct(100));
    lv_obj_set_clickable(swipe_input, true);
    lv_obj_set_press_lock(swipe_input, true);
    lv_obj_set_scrollable(swipe_input, false);
    lv_obj_set_scroll_chain(swipe_input, false);
    lv_obj_add_event_cb(swipe_input, lockscreen_touch_cb, LV_EVENT_ALL, clock_view);

    lumia_subject_set_lockscreen_visible(1);
    if (animated) lockscreen_slide_in(view, ready);
    else if (ready) lockscreen_finish_entry(ready);
    return true;
}
