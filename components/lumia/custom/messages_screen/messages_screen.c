#include "messages_screen.h"

#include "../keyboard/keyboard.h"

enum {
    MESSAGE_MAX_CHARS = 96,
    MESSAGE_HISTORY_SIZE = 5,
};

typedef struct {
    const char * contact;
    const char * sent;
    const char * received;
    bool unread;
} demo_thread_t;

static const demo_thread_t threads[] = {
    {"Alex Morgan", "Are we still on for Saturday?", "Yep. Meet me outside the workshop at 10.", true},
    {"Jamie Lee", "How did the photos turn out?", "The one by the lake is my favorite.", false},
    {"Sam Rivera", "I found the old playlist.", "Send me the name of that last track.", true},
    {"Taylor Chen", "Can you bring a USB cable?", "Already packed one.", false},
    {"Nora Kim", "Made it home?", "Just got in. Thanks for checking!", false},
    {"Maya Patel", "What should I bring for lunch?", "I'll bring sandwiches. Could you bring drinks?", true},
};

#define THREAD_COUNT (sizeof(threads) / sizeof(threads[0]))

typedef struct {
    char text[4 * MESSAGE_MAX_CHARS + 1];
    char time[16];
} sent_message_t;

typedef struct {
    bool read;
    unsigned count;
    unsigned next;
    sent_message_t sent[MESSAGE_HISTORY_SIZE];
} thread_history_t;

typedef struct {
    lv_obj_t * screen;
    lv_obj_t * inbox;
    lv_obj_t * panel;
    lv_obj_t * title;
    lv_obj_t * list;
    lv_obj_t * composer;
    int selected;
} messages_view_t;

static thread_history_t history[THREAD_COUNT];
static messages_view_t * messages_view;

static sent_message_t * history_message(thread_history_t * thread, unsigned index)
{
    return &thread->sent[(thread->next + MESSAGE_HISTORY_SIZE - thread->count + index) %
                         MESSAGE_HISTORY_SIZE];
}

static const char * thread_preview(unsigned index)
{
    thread_history_t * thread = &history[index];
    if (!thread->count) return threads[index].received;
    return history_message(thread, thread->count - 1)->text;
}

static void scroll_to_latest(messages_view_t * view)
{
    lv_obj_update_layout(view->list);
    int32_t bottom = LV_MAX(0, lv_obj_get_scroll_y(view->list) + lv_obj_get_scroll_bottom(view->list));
    lv_obj_scroll_to_y(view->list, bottom, LV_ANIM_OFF);
}

static void conversation_clicked(lv_event_t * e)
{
    messages_view_t * view = lv_event_get_user_data(e);
    lv_obj_t * row = lv_event_get_current_target_obj(e);
    unsigned index = lv_obj_get_index(row);
    if (view->selected == (int)index) return;

    lumia_keyboard_close();
    view->selected = (int)index;
    history[index].read = true;
    lv_textarea_set_text(view->composer, "");
    lv_label_set_text(view->title, threads[index].contact);

    for (uint32_t i = 0; i < lv_obj_get_child_count(view->inbox); i++) {
        lv_obj_set_state(lv_obj_get_child(view->inbox, i), LV_STATE_CHECKED, i == index);
    }
    lv_obj_t * labels = lv_obj_get_child(row, 1);
    lv_obj_remove_state(lv_obj_get_child(labels, 0), LV_STATE_CHECKED);
    lv_obj_remove_state(lv_obj_get_child(labels, 1), LV_STATE_CHECKED);

    lv_obj_clean(view->list);
    message_text_item_create(view->list, threads[index].sent, "10:30", false);
    message_text_item_create(view->list, threads[index].received, "10:32", true);
    thread_history_t * thread = &history[index];
    for (unsigned i = 0; i < thread->count; i++) {
        sent_message_t * message = history_message(thread, i);
        message_text_item_create(view->list, message->text, message->time, false);
    }
    lv_obj_set_hidden(view->panel, false);
    scroll_to_latest(view);
}

static void send_message(lv_event_t * e)
{
    messages_view_t * view = lv_event_get_user_data(e);
    if (view->selected < 0) return;

    const char * text = lv_textarea_get_text(view->composer);
    while (*text == ' ' || *text == '\t' || *text == '\r' || *text == '\n') text++;
    if (*text == '\0') return;

    const char * time = lv_subject_get_string(sb_system_time);
    if (!message_text_item_create(view->list, text, time ? time : "", false)) return;

    thread_history_t * thread = &history[view->selected];
    sent_message_t * message = &thread->sent[thread->next];
    lv_snprintf(message->text, sizeof(message->text), "%s", text);
    lv_snprintf(message->time, sizeof(message->time), "%s", time ? time : "");
    thread->next = (thread->next + 1) % MESSAGE_HISTORY_SIZE;
    if (thread->count == MESSAGE_HISTORY_SIZE) {
        lv_obj_delete(lv_obj_get_child(view->list, 2));
    } else {
        thread->count++;
    }

    lv_obj_t * row = lv_obj_get_child(view->inbox, view->selected);
    lv_obj_t * preview = lv_obj_get_child(lv_obj_get_child(row, 1), 1);
    lv_label_set_text(preview, message->text);
    lv_textarea_set_text(view->composer, "");
    lumia_keyboard_close();
    scroll_to_latest(view);
}

bool lumia_messages_close_thread(lv_obj_t * screen)
{
    messages_view_t * view = messages_view;
    if (!view || view->screen != screen || view->selected < 0) return false;

    lumia_keyboard_close();
    lv_obj_set_state(lv_obj_get_child(view->inbox, view->selected), LV_STATE_CHECKED, false);
    view->selected = -1;
    lv_obj_set_hidden(view->panel, true);
    lv_obj_clean(view->list);
    return true;
}

static void messages_title_back_clicked(lv_event_t * e)
{
    lumia_messages_close_thread(lv_obj_get_screen(lv_event_get_current_target_obj(e)));
}

static void messages_deleted(lv_event_t * e)
{
    messages_view_t * view = lv_event_get_user_data(e);
    if (messages_view == view) messages_view = NULL;
    lv_free(view);
}

lv_obj_t * lumia_messages_screen_create(void)
{
    lv_obj_t * screen = screen_messages_create();
    if (!screen) return NULL;

    lv_obj_t * main = lv_obj_get_child_by_name(screen, "main_view");
    lv_obj_t * panel = lv_obj_get_child_by_name(screen, "single_view");
    if (!main || !panel) return screen;

    lv_obj_t * inbox = lv_obj_get_child(main, 1);
    lv_obj_t * header = lv_obj_get_child(panel, 0);
    lv_obj_t * list = lv_obj_get_child_by_name(panel, "message_list");
    lv_obj_t * composer = lv_obj_get_child_by_type(panel, 0, &lv_textarea_class);
    if (!inbox || !header || !list || !composer) return screen;

    lv_obj_t * title = lv_obj_get_child_by_type(header, 0, &lv_label_class);
    lv_obj_t * back = lv_obj_get_child_by_name(header, "settings_back_button");
    lv_obj_t * send = lv_obj_get_child_by_type(composer, 0, &lv_image_class);
    if (!title || !back || !send) return screen;

    messages_view_t * view = lv_malloc(sizeof(*view));
    if (!view) return screen;
    *view = (messages_view_t){
        .screen = screen,
        .inbox = inbox,
        .panel = panel,
        .title = title,
        .list = list,
        .composer = composer,
        .selected = -1,
    };
    if (!lv_obj_add_event_cb(screen, messages_deleted, LV_EVENT_DELETE, view)) {
        lv_free(view);
        return screen;
    }
    messages_view = view;

    lv_obj_set_scrollable(screen, false);
    lv_obj_bind_style(panel, &style_portrait_bottom_pad, LV_PART_MAIN, sb_system_pad_bottom, 1);
    // lv_obj_set_style_width(composer, lv_pct(97), LV_PART_MAIN);
    // int32_t send_width = lv_obj_get_style_width(send, LV_PART_MAIN);
    // lv_obj_set_style_pad_right(composer, send_width + 8, LV_PART_MAIN);
    // lv_obj_set_x(send, send_width);
    // lv_textarea_set_one_line(composer, true);
    lv_textarea_set_max_length(composer, MESSAGE_MAX_CHARS);
    lv_obj_set_click_focusable(send, false);
    lv_obj_add_event_cb(send, send_message, LV_EVENT_CLICKED, view);
    lv_obj_add_event_cb(composer, send_message, LV_EVENT_READY, view);
    lv_obj_add_event_cb(back, messages_title_back_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_clean(list);
    lv_obj_clean(inbox);

    for (unsigned i = 0; i < THREAD_COUNT; i++) {
        lv_obj_t * row = message_list_item_create(inbox, icon_settings_accounts, threads[i].contact,
                                                   thread_preview(i), threads[i].unread && !history[i].read);
        if (!row) break;
        lv_obj_set_checkable(row, false);
        lv_obj_set_radio_button(row, false);
        lv_obj_set_clickable(lv_obj_get_child(row, 0), false);
        lv_obj_t * labels = lv_obj_get_child(row, 1);
        lv_obj_set_flex_grow(labels, 1);
        lv_obj_t * preview = lv_obj_get_child(labels, 1);
        lv_obj_set_width(preview, lv_pct(100));
        // lv_obj_set_height(preview, lv_font_get_line_height(font_inter_24));
        lv_label_set_long_mode(preview, LV_LABEL_LONG_MODE_DOTS);
        lv_obj_add_event_cb(row, conversation_clicked, LV_EVENT_CLICKED, view);
    }
    return screen;
}
