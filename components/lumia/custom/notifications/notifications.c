#include "notifications_ui.h"

#include "../home_screen/home_screen.h"
#include "../keyboard/keyboard.h"
#include "../lockscreen/lockscreen.h"
#include "../status_overlay/status_overlay.h"

enum {
    BANNER_DURATION_MS = 6000,
    BANNER_ANIMATION_MS = 180,
    BANNER_MAX_WIDTH = 720,
    SWIPE_SLOP = 16,
    SWIPE_THRESHOLD = 64,
};

typedef struct notification_entry {
    struct notification_entry * next;
    lv_obj_t * row;
    uint32_t id;
    char * app_id;
    char * settings_section;
} notification_entry_t;

static notification_entry_t * notifications;
static uint32_t next_id;
static int32_t notification_count;
static lv_obj_t * notification_list;
static lv_obj_t * banner;
static notification_entry_t * banner_entry;
static lv_timer_t * banner_timer;
static void (*sound_handler)(void);

void lumia_notifications_set_sound_handler(void (*handler)(void))
{
    sound_handler = handler;
}

static struct {
    lv_obj_t * target;
    lv_indev_t * indev;
    lv_point_t origin;
    bool moved;
} touch;

static void stop_banner_timer(void)
{
    if (!banner_timer) return;
    lv_timer_delete(banner_timer);
    banner_timer = NULL;
}

static void banner_deleted_cb(lv_event_t * e)
{
    if (touch.target == lv_event_get_current_target_obj(e)) touch.target = NULL;
    stop_banner_timer();
    banner_entry = NULL;
    banner = NULL;
}

void lumia_notification_hide_banner(void)
{
    if (banner) lv_obj_delete(banner);
}

static void banner_set_progress(void * obj, int32_t progress)
{
    int32_t offset = lv_obj_get_height(obj) * (100 - progress) / 100;
    lv_obj_set_style_translate_y(obj, -offset, LV_PART_MAIN);
}

static void banner_hide_complete(lv_anim_t * anim)
{
    lv_obj_delete(anim->var);
}

static void banner_animate(bool show)
{
    lv_anim_t anim;
    lv_anim_init(&anim);
    lv_anim_set_var(&anim, banner);
    lv_anim_set_exec_cb(&anim, banner_set_progress);
    lv_anim_set_values(&anim, show ? 0 : 100, show ? 100 : 0);
    lv_anim_set_duration(&anim, BANNER_ANIMATION_MS);
    lv_anim_set_path_cb(&anim, lv_anim_path_ease_out);
    if (!show) lv_anim_set_completed_cb(&anim, banner_hide_complete);
    if (!lv_anim_start(&anim)) {
        if (show) banner_set_progress(banner, 100);
        else lumia_notification_hide_banner();
    }
}

static void banner_timeout_cb(lv_timer_t * timer)
{
    (void)timer;
    stop_banner_timer();
    banner_animate(false);
}

bool lumia_notification_dismiss(uint32_t id)
{
    notification_entry_t ** link = &notifications;
    while (*link && (*link)->id != id) link = &(*link)->next;
    notification_entry_t * entry = *link;
    if (!entry) return false;

    *link = entry->next;
    if (banner_entry == entry) lumia_notification_hide_banner();
    if (touch.target == entry->row) touch.target = NULL;
    lv_obj_delete(entry->row);
    lv_free(entry->app_id);
    lv_free(entry->settings_section);
    lv_free(entry);
    lumia_subject_set_notification_count(--notification_count);
    return true;
}

static void notification_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_PRESSED && code != LV_EVENT_PRESSING && code != LV_EVENT_RELEASED &&
        code != LV_EVENT_PRESS_LOST && code != LV_EVENT_INDEV_RESET && code != LV_EVENT_CLICKED) return;

    lv_obj_t * obj = lv_event_get_current_target_obj(e);
    lv_indev_t * indev = lv_event_get_param(e);
    bool pointer = indev && lv_indev_get_type(indev) == LV_INDEV_TYPE_POINTER;
    bool is_banner = obj == banner;
    notification_entry_t * entry = lv_event_get_user_data(e);

    if (code == LV_EVENT_PRESSED && pointer) {
        if (is_banner) {
            lv_anim_delete(banner, banner_set_progress);
            banner_set_progress(banner, 100);
            stop_banner_timer();
        }
        touch.target = obj;
        touch.indev = indev;
        lv_indev_get_point(indev, &touch.origin);
        touch.moved = false;
        return;
    }

    if (code == LV_EVENT_CLICKED) {
        if (pointer && (obj != touch.target || indev != touch.indev || touch.moved)) return;
        if (lumia_lockscreen_is_visible()) return;
        uint32_t id = entry->id;
        bool opened = entry->settings_section ? lumia_open_settings_section(entry->settings_section) :
                                                lumia_open_app(entry->app_id, NULL);
        if (opened) {
            lumia_notification_hide_banner();
            lumia_status_overlay_close();
            lumia_notification_dismiss(id);
        }
        return;
    }
    if (obj != touch.target || indev != touch.indev) return;

    if (code == LV_EVENT_PRESS_LOST || code == LV_EVENT_INDEV_RESET) {
        touch.target = NULL;
        lv_obj_set_style_translate_x(obj, 0, LV_PART_MAIN);
        if (is_banner) lumia_notification_hide_banner();
        return;
    }

    lv_point_t point;
    lv_indev_get_point(indev, &point);
    int32_t dx = point.x - touch.origin.x;
    int32_t dy = point.y - touch.origin.y;
    bool left = dx < 0 && -dx > LV_ABS(dy);
    bool up = dy < 0 && -dy > LV_ABS(dx);
    if (LV_MAX(LV_ABS(dx), LV_ABS(dy)) >= SWIPE_SLOP || lv_indev_get_scroll_obj(indev)) touch.moved = true;

    if (code == LV_EVENT_PRESSING) {
        lv_obj_set_style_translate_x(obj, touch.moved && left ? dx : 0, LV_PART_MAIN);
        if (is_banner) lv_obj_set_style_translate_y(obj, touch.moved && up ? dy : 0, LV_PART_MAIN);
        return;
    }

    if (code == LV_EVENT_RELEASED) {
        if (!lv_indev_get_scroll_obj(indev) && left && -dx >= SWIPE_THRESHOLD) {
            lumia_notification_dismiss(entry->id);
        } else if (is_banner && up && -dy >= SWIPE_THRESHOLD) {
            lumia_notification_hide_banner();
        } else {
            lv_obj_set_style_translate_x(obj, 0, LV_PART_MAIN);
            if (is_banner) {
                banner_set_progress(obj, 100);
                banner_timer = lv_timer_create(banner_timeout_cb, BANNER_DURATION_MS, NULL);
            }
        }
    }
}

static void make_content_passive(lv_obj_t * obj)
{
    lv_obj_set_clickable(obj, false);
    lv_obj_set_scrollable(obj, false);
    for (uint32_t i = 0; i < lv_obj_get_child_count(obj); i++) {
        make_content_passive(lv_obj_get_child(obj, i));
    }
}

static void enable_gestures(lv_obj_t * obj, notification_entry_t * entry, bool scroll_parent)
{
    make_content_passive(obj);
    lv_obj_set_clickable(obj, true);
    lv_obj_set_press_lock(obj, true);
    lv_obj_set_scroll_chain_hor(obj, false);
    lv_obj_set_scroll_chain_ver(obj, scroll_parent);
    lv_obj_add_event_cb(obj, notification_event_cb, LV_EVENT_ALL, entry);
}

static lv_obj_t * create_item(lv_obj_t * parent, const lumia_notification_t * notification, bool peek)
{
    lv_obj_t * item = notification_item_create(
        parent, notification->icon ? notification->icon : icon_notification,
        notification->app_name ? notification->app_name : "",
        notification->title ? notification->title : "", notification->text ? notification->text : "",
        notification->time ? notification->time : lv_subject_get_string(sb_system_time));
    if (!item) return NULL;

    /* The text column is next to the timestamp in the item's second row. */
    lv_obj_t * details = lv_obj_get_child(item, 1);
    if (!details) return item;
    lv_obj_t * labels = lv_obj_get_child(details, 0);
    if (!labels) return item;
    lv_obj_t * title = lv_obj_get_child_by_type(labels, 0, &lv_label_class);
    lv_obj_t * text = lv_obj_get_child_by_type(labels, 1, &lv_label_class);
    if (!title || !text) return item;
    lv_obj_set_width(title, lv_pct(100));
    lv_label_set_long_mode(title, LV_LABEL_LONG_MODE_DOTS);
    lv_obj_set_width(text, lv_pct(100));
    lv_label_set_long_mode(text, peek ? LV_LABEL_LONG_MODE_DOTS : LV_LABEL_LONG_MODE_WRAP);
    if (peek) lv_obj_set_style_max_height(text, 3 * lv_font_get_line_height(font_inter_24), LV_PART_MAIN);
    return item;
}

static void show_banner(notification_entry_t * entry, const lumia_notification_t * notification)
{
    lumia_notification_hide_banner();
    lv_obj_t * layer = lv_display_get_layer_top(lv_obj_get_display(notification_list));
    banner = notification_panel_create(layer);
    if (!banner) return;
    /* The component ships with one sample item for its Editor preview. */
    lv_obj_clean(banner);
    if (!create_item(banner, notification, true)) {
        lv_obj_delete(banner);
        banner = NULL;
        return;
    }

    banner_entry = entry;
    lv_obj_add_event_cb(banner, banner_deleted_cb, LV_EVENT_DELETE, NULL);
    lv_obj_set_style_max_width(banner, BANNER_MAX_WIDTH, LV_PART_MAIN);
    lv_obj_align(banner, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_floating(banner, true);
    enable_gestures(banner, entry, false);
    lv_obj_update_layout(banner);
    banner_animate(true);
    banner_timer = lv_timer_create(banner_timeout_cb, BANNER_DURATION_MS, NULL);
}

uint32_t lumia_notification_post(const lumia_notification_t * notification)
{
    if (!notification || !notification_list) return 0;
    notification_entry_t * entry = lv_malloc_zeroed(sizeof(*entry));
    if (!entry) return 0;

    const char * section = notification->settings_section;
    const char * app_id = notification->app_id;
    if (section && section[0]) {
        entry->settings_section = lv_strdup(section);
        if (!entry->settings_section) {
            lv_free(entry);
            return 0;
        }
    } else if (app_id && app_id[0]) {
        entry->app_id = lv_strdup(app_id);
        if (!entry->app_id) {
            lv_free(entry);
            return 0;
        }
    }
    entry->row = create_item(notification_list, notification, false);
    if (!entry->row) {
        lv_free(entry->app_id);
        lv_free(entry->settings_section);
        lv_free(entry);
        return 0;
    }

    if (++next_id == 0) ++next_id;
    uint32_t id = entry->id = next_id;
    entry->next = notifications;
    notifications = entry;
    enable_gestures(entry->row, entry, true);
    lv_obj_move_to_index(entry->row, 0);
    lv_obj_scroll_to_y(notification_list, 0, LV_ANIM_OFF);
    if (lumia_subject_get_notification_peek()) show_banner(entry, notification);
    lumia_subject_set_notification_count(++notification_count);
    if (sound_handler && lumia_subject_get_notification_sounds()) sound_handler();
    return id;
}

static void notification_list_deleted_cb(lv_event_t * e)
{
    (void)e;
    notification_list = NULL;
    lumia_notification_hide_banner();
    touch.target = NULL;
    while (notifications) {
        notification_entry_t * entry = notifications;
        notifications = entry->next;
        lv_free(entry->app_id);
        lv_free(entry->settings_section);
        lv_free(entry);
    }
    notification_count = 0;
    lumia_subject_set_notification_count(0);
}

static void peek_changed_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    (void)observer;
    if (!lv_subject_get_int(subject)) lumia_notification_hide_banner();
}

void lumia_notifications_attach(lv_obj_t * list)
{
    if (!list || notification_list) return;
    notification_list = list;
    lv_obj_set_flex_grow(list, 1);
    lv_obj_set_scrollable(list, true);
    lv_obj_set_scroll_dir(list, LV_DIR_VER);
    lv_obj_set_scroll_chain(list, false);
    lv_obj_add_event_cb(list, notification_list_deleted_cb, LV_EVENT_DELETE, NULL);
    lv_subject_add_observer_obj(sb_notification_peek, peek_changed_cb, list, NULL);
}

static void send_test_notification_cb(lv_event_t * e)
{
    lv_obj_t * content = lv_event_get_user_data(e);
    lv_obj_t * title = lv_obj_get_child_by_type(content, 0, &lv_textarea_class);
    lv_obj_t * text = lv_obj_get_child_by_type(content, 1, &lv_textarea_class);
    lumia_notification_t notification = {
        .icon = icon_app_settings,
        .app_name = "Settings",
        .title = lv_textarea_get_text(title),
        .text = lv_textarea_get_text(text),
        .settings_section = "notifications",
    };
    if (!notification.title[0]) notification.title = "Test notification";
    if (lumia_notification_post(&notification)) lumia_keyboard_close();
}

lv_obj_t * lumia_notification_settings_create(lv_obj_t * parent)
{
    lv_obj_t * content = settings_notifications_create(parent);
    if (!content) return NULL;
    lv_obj_t * text = lv_obj_get_child_by_type(content, 1, &lv_textarea_class);
    lv_obj_t * send = text ? lv_obj_get_child(content, lv_obj_get_index(text) + 1) : NULL;
    if (send) {
        lv_obj_set_clickable(send, true);
        lv_obj_add_event_cb(send, send_test_notification_cb, LV_EVENT_CLICKED, content);
    }
    return content;
}
