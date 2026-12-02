#include "lockscreen.h"

enum {
    LOCKSCREEN_DRAG_SLOP = 12,
    LOCKSCREEN_PROGRESS_MAX = 1024,
    LOCKSCREEN_UNLOCK_THRESHOLD = LOCKSCREEN_PROGRESS_MAX / 5,
    LOCKSCREEN_SETTLE_MS = 200,
    LOCKSCREEN_ENTRY_MS = 260,
};

static lv_obj_t * lockscreen;
static void (*entry_ready)(void);
static void (*sound_handler)(bool locked);
static struct {
    lv_indev_t * indev;
    lv_point_t origin;
    int32_t progress;
    bool dragging;
} lockscreen_drag;

void lumia_lockscreen_set_sound_handler(void (*handler)(bool locked))
{
    sound_handler = handler;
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

static void lockscreen_unlock_complete(lv_anim_t * anim)
{
    (void)anim;
    lv_obj_delete(lockscreen);
    lumia_subject_set_lockscreen_visible(0);
    if (sound_handler && lumia_subject_get_sounds_lock()) sound_handler(false);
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
    if (unlock) lv_anim_set_completed_cb(&anim, lockscreen_unlock_complete);
    lv_anim_start(&anim);
}

static void lockscreen_swipe_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * content = lv_event_get_user_data(e);

    if (code == LV_EVENT_PRESSED) {
        lv_indev_t * indev = lv_event_get_indev(e);
        if (!indev || lv_indev_get_type(indev) != LV_INDEV_TYPE_POINTER ||
            lockscreen_drag.indev || lv_anim_get(content, lockscreen_set_progress) ||
            lv_anim_get(lv_obj_get_parent(content), lockscreen_set_offset)) return;

        lockscreen_drag.indev = indev;
        lockscreen_drag.dragging = false;
        lv_indev_get_point(indev, &lockscreen_drag.origin);
        return;
    }

    if (!lockscreen_drag.indev || lv_event_get_param(e) != lockscreen_drag.indev) return;
    if (code == LV_EVENT_PRESS_LOST || code == LV_EVENT_INDEV_RESET) {
        lockscreen_drag.indev = NULL;
        if (lockscreen_drag.dragging) lockscreen_settle(content, false);
        return;
    }
    if (code != LV_EVENT_PRESSING && code != LV_EVENT_RELEASED) return;

    lv_point_t point;
    lv_indev_get_point(lockscreen_drag.indev, &point);
    int32_t up = lockscreen_drag.origin.y - point.y;
    int32_t across = point.x - lockscreen_drag.origin.x;
    if (!lockscreen_drag.dragging && up >= LOCKSCREEN_DRAG_SLOP && up > LV_ABS(across)) {
        lockscreen_drag.dragging = true;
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
    lv_obj_bind_style_prop(view, LV_STYLE_BG_IMAGE_SRC, LV_PART_MAIN, &sb_lockscreen_wallpaper);
    lv_obj_t * clock = lv_obj_get_child(view, 0);
    content = container_create(view);
    lv_obj_set_name(content, "container_view");
    lv_obj_set_size(content, lv_pct(100), lv_pct(100));
    if (clock) {
        lv_obj_set_parent(clock, content);
        lv_subject_add_observer_obj(&sb_system_orientation, legacy_clock_orientation_cb, clock, NULL);
    }
    return content;
}

bool lumia_lockscreen_is_visible(void)
{
    return lockscreen != NULL;
}

bool lumia_lockscreen_show(lv_obj_t * status_bar, bool animated, void (*ready)(void))
{
    if (lockscreen) {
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
    lv_obj_add_flag(lockscreen, LV_OBJ_FLAG_FLOATING);
    lv_obj_remove_flag(lockscreen, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_CHAIN);
    lv_obj_remove_flag(view, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_CHAIN);
    lv_obj_set_style_bg_color(view, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(view, LV_OPA_COVER, LV_PART_MAIN);

    lv_obj_t * content = lockscreen_content(view);
    /* Keep input blocked across the display even while the view is sliding in. */
    lv_obj_t * input = lv_obj_create(lockscreen);
    lv_obj_remove_style_all(input);
    lv_obj_set_size(input, lv_pct(100), lv_pct(100));
    lv_obj_add_flag(input, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK);
    lv_obj_remove_flag(input, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_CHAIN);
    lv_obj_add_event_cb(input, lockscreen_swipe_cb, LV_EVENT_ALL, content);

    lumia_subject_set_lockscreen_visible(1);
    if (animated) lockscreen_slide_in(view, ready);
    else if (ready) lockscreen_finish_entry(ready);
    return true;
}
