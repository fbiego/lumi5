#include "keyboard.h"

#if LV_FONT_MONTSERRAT_36 || defined(LUMIA_PREVIEW_MONTSERRAT_36)
LV_FONT_DECLARE(lv_font_montserrat_36)
#endif

static lv_obj_t * keyboard_view;
static lv_obj_t * keyboard;
static lv_obj_t * textarea;
static lv_obj_t * scroll_parent;
static lv_style_t keyboard_inset;
static void (*key_sound_handler)(void);

static void keyboard_screen_unload_cb(lv_event_t * e);

void lumia_keyboard_set_key_sound_handler(void (*handler)(void))
{
    key_sound_handler = handler;
}

void lumia_keyboard_play_key_sound(void)
{
    if (key_sound_handler && lumia_subject_get_sounds_keyboard()) key_sound_handler();
}

static void keyboard_key_sound(lv_event_t * e)
{
    (void)e;
    lumia_keyboard_play_key_sound();
}

static void keyboard_remove_inset(bool deleting)
{
    if (!scroll_parent) return;

    lv_obj_t * parent = scroll_parent;
    scroll_parent = NULL;
    lv_obj_remove_style(parent, &keyboard_inset, LV_PART_MAIN);
    if (!deleting) {
        lv_obj_update_layout(parent);
        int32_t y = lv_obj_get_scroll_y(parent);
        int32_t max_y = LV_MAX(0, y + lv_obj_get_scroll_bottom(parent));
        lv_obj_scroll_to_y(parent, LV_CLAMP(0, y, max_y), LV_ANIM_OFF);
    }
}

static bool keyboard_close(bool deleting)
{
    if (!textarea) return false;

    lv_obj_remove_event_cb(lv_obj_get_screen(textarea), keyboard_screen_unload_cb);
    textarea = NULL;
    lv_keyboard_set_textarea(keyboard, NULL);
    lv_obj_set_hidden(keyboard_view, true);
    keyboard_remove_inset(deleting);
    return true;
}

bool lumia_keyboard_close(void)
{
    return keyboard_close(false);
}

static void keyboard_screen_unload_cb(lv_event_t * e)
{
    (void)e;
    lumia_keyboard_close();
}

static void keyboard_view_delete_cb(lv_event_t * e)
{
    (void)e;
    keyboard_close(true);
    keyboard_view = NULL;
    keyboard = NULL;
    lv_style_reset(&keyboard_inset);
}

void lumia_keyboard_init(lv_obj_t * layer)
{
    if (keyboard_view) return;

    keyboard_view = wp_keyboard_create(layer);
    if (!keyboard_view) return;

    keyboard = lv_obj_get_child(keyboard_view, 0);
    if (!keyboard) {
        lv_obj_delete(keyboard_view);
        keyboard_view = NULL;
        return;
    }

    lv_style_init(&keyboard_inset);
    lv_obj_set_hidden(keyboard_view, true);
    lv_obj_set_floating(keyboard_view, true);
    lv_obj_set_scrollable(keyboard_view, false);
    lv_obj_set_click_focusable(keyboard, false);

    /* Keep Inter for display text and use a built-in font for the control keys. */
    static lv_font_t key_font;
    key_font = *font_inter_36;
#if LV_FONT_MONTSERRAT_36 || defined(LUMIA_PREVIEW_MONTSERRAT_36)
    key_font.fallback = &lv_font_montserrat_36;
#else
    key_font.fallback = LV_FONT_DEFAULT;
#endif
    lv_obj_set_style_text_font(keyboard, &key_font, LV_PART_ITEMS);

    lv_obj_add_event_cb(keyboard, keyboard_key_sound, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_event_cb(keyboard_view, keyboard_view_delete_cb, LV_EVENT_DELETE, NULL);
}

static void keyboard_reveal_textarea(void)
{
    lv_obj_update_layout(textarea);
    lv_obj_update_layout(keyboard);

    lv_area_t field;
    lv_area_t keys;
    lv_obj_get_coords(textarea, &field);
    lv_obj_get_coords(keyboard, &keys);
    if (field.y2 < keys.y1) return;

    lv_obj_t * parent = lv_obj_get_parent(textarea);
    while (parent && !(lv_obj_is_scrollable(parent) &&
                       (lv_obj_get_scroll_dir(parent) & LV_DIR_VER))) {
        parent = lv_obj_get_parent(parent);
    }
    if (!parent) return;

    /* Extend the scroll range when the last field would otherwise sit behind the keys. */
    lv_area_t content;
    lv_obj_get_content_coords(parent, &content);
    int32_t visible_bottom = LV_MIN(content.y2, keys.y1 - 12);
    int32_t extra = content.y2 - visible_bottom;
    lv_style_set_pad_bottom(&keyboard_inset, lv_obj_get_style_pad_bottom(parent, LV_PART_MAIN) + extra);
    lv_obj_add_style(parent, &keyboard_inset, LV_PART_MAIN);
    scroll_parent = parent;
    lv_obj_update_layout(parent);
    lv_obj_scroll_by_bounded(parent, 0, LV_MIN(0, visible_bottom - field.y2), LV_ANIM_OFF);
}

void lumia_keyboard_open(lv_obj_t * field)
{
    if (field == textarea) return;

    lv_display_t * display = lv_obj_get_display(field);
    lv_obj_t * screen = lv_obj_get_screen(field);
    if (screen != lv_display_get_screen_active(display)) return;

    /* Also support the Editor when previewing a textarea outside the Home screen. */
    lumia_keyboard_init(lv_display_get_layer_top(display));
    if (!keyboard) return;

    lumia_keyboard_close();
    textarea = field;
    lv_obj_add_event_cb(screen, keyboard_screen_unload_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
    const char * accepted = lv_textarea_get_accepted_chars(field);
    lv_keyboard_set_mode(keyboard, accepted && lv_streq(accepted, "0123456789") ?
                         LV_KEYBOARD_MODE_NUMBER : LV_KEYBOARD_MODE_TEXT_LOWER);
    lv_keyboard_set_textarea(keyboard, field);
    lv_obj_set_hidden(keyboard_view, false);
    keyboard_reveal_textarea();
}

static void keyboard_align_dialog(lv_observer_t * observer, lv_subject_t * subject)
{
    lv_obj_t * dialog = lv_observer_get_target(observer);
    int32_t top = lv_subject_get_int(subject) == 1 ? 44 : lv_pct(22);
    lv_obj_align(dialog, LV_ALIGN_TOP_MID, 0, top);
}

void lumia_keyboard_align_dialog(lv_obj_t * dialog)
{
    lv_subject_add_observer_obj(sb_system_orientation, keyboard_align_dialog, dialog, NULL);
}

void wp_textarea_event_cb(lv_event_t * e)
{
    lv_obj_t * target = lv_event_get_current_target_obj(e);
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_FOCUSED || code == LV_EVENT_CLICKED) {
        lumia_keyboard_open(target);
    } else if (target == textarea &&
               (code == LV_EVENT_DEFOCUSED || code == LV_EVENT_LEAVE ||
                code == LV_EVENT_READY || code == LV_EVENT_CANCEL || code == LV_EVENT_DELETE)) {
        keyboard_close(code == LV_EVENT_DELETE);
    }
}
