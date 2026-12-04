#include "tab5_city_clocks.h"

#include <ctype.h>
#include <string.h>

#include "custom/app_screens/app_screens.h"
#include "custom/keyboard/keyboard.h"
#include "nvs.h"
#include "system/tab5_clock.h"

enum { CITY_LIMIT = 24, CITY_NAME_SIZE = 65 };

typedef struct {
    char name[CITY_NAME_SIZE];
    uint8_t offset;
} city_clock_t;

typedef struct {
    uint32_t count;
    city_clock_t entries[CITY_LIMIT];
} city_clocks_t;

static const char *STORAGE_KEY = "city_clocks_v1";
static nvs_handle_t storage;
static bool storage_ready;
static city_clocks_t clocks;
static lv_obj_t *city_list;
static lv_obj_t *time_labels[CITY_LIMIT];
static lv_obj_t *overlay;
static unsigned selected_city;
static lv_obj_t *name_field;
static lv_obj_t *offset_dropdown;

static void open_editor(unsigned index);
static void choose_action(lv_event_t *event);

static bool save_clocks(const city_clocks_t *updated)
{
    if (!storage_ready) return false;
    if (nvs_set_blob(storage, STORAGE_KEY, updated, sizeof(*updated)) != ESP_OK ||
        nvs_commit(storage) != ESP_OK) return false;
    clocks = *updated;
    return true;
}

static void refresh_times(lv_observer_t *observer, lv_subject_t *subject)
{
    (void)observer;
    (void)subject;
    for (unsigned i = 0; i < clocks.count; i++) {
        if (!time_labels[i]) continue;
        char text[16];
        tab5_clock_format_offset(clocks.entries[i].offset, text, sizeof(text));
        if (!lv_streq(lv_label_get_text(time_labels[i]), text)) lv_label_set_text(time_labels[i], text);
    }
}

static void render_clocks(void)
{
    lv_obj_clean(city_list);
    memset(time_labels, 0, sizeof(time_labels));
    if (clocks.count == 0) {
        lv_obj_t *empty = wp_text_create(city_list);
        if (empty) lv_label_set_text(empty, "No city clocks. Tap + to add one.");
        return;
    }
    for (unsigned i = 0; i < clocks.count; i++) {
        lv_obj_t *card = clock_item_create(city_list, "--:--", clocks.entries[i].name);
        if (!card) continue;
        time_labels[i] = lv_obj_get_child_by_type(card, 0, &lv_label_class);
        lv_obj_set_clickable(card, true);
        lv_obj_set_scrollable(card, false);
        lv_obj_add_event_cb(card, choose_action, LV_EVENT_LONG_PRESSED, (void *)(uintptr_t)i);
    }
    refresh_times(NULL, NULL);
}

static void close_dialog(void)
{
    if (!overlay) return;
    lumia_keyboard_close();
    lv_obj_delete(overlay);
}

static void dismiss_dialog(lv_event_t *event)
{
    (void)event;
    close_dialog();
}

static void dismiss_on_backdrop(lv_event_t *event)
{
    if (lv_event_get_target_obj(event) == overlay) close_dialog();
}

static bool open_overlay(void)
{
    if (overlay) return false;
    overlay = lv_obj_create(lv_obj_get_screen(city_list));
    if (!overlay) return false;
    lv_obj_null_on_delete(&overlay);
    lv_obj_remove_style_all(overlay);
    lv_obj_set_size(overlay, lv_pct(100), lv_pct(100));
    lv_obj_center(overlay);
    lv_obj_set_style_bg_color(overlay, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(overlay, LV_OPA_50, 0);
    lv_obj_set_clickable(overlay, true);
    lv_obj_set_scrollable(overlay, false);
    lv_obj_add_event_cb(overlay, dismiss_on_backdrop, LV_EVENT_CLICKED, NULL);
    return true;
}

static bool bind_buttons(lv_obj_t *dialog, lv_event_cb_t primary, lv_event_cb_t secondary)
{
    lv_obj_t *save = dialog ? lv_obj_find_by_name(dialog, "save_button") : NULL;
    lv_obj_t *cancel = dialog ? lv_obj_find_by_name(dialog, "cancel_button") : NULL;
    if (!save || !cancel) {
        close_dialog();
        return false;
    }
    lv_obj_set_clickable(dialog, true);
    lv_obj_add_event_cb(save, primary, LV_EVENT_CLICKED, dialog);
    lv_obj_add_event_cb(cancel, secondary, LV_EVENT_CLICKED, dialog);
    return true;
}

static void show_message(lv_obj_t *dialog, const char *text)
{
    lv_obj_t *label = lv_obj_get_child_by_type(dialog, 1, &lv_label_class);
    if (!label) return;
    lv_obj_set_width(label, lv_pct(100));
    lv_label_set_text(label, text);
    lv_obj_set_hidden(label, !text[0]);
}

static void save_city(lv_event_t *event)
{
    lv_obj_t *dialog = lv_event_get_user_data(event);
    const char *name = lv_textarea_get_text(name_field);
    while (isspace((unsigned char)*name)) name++;
    size_t length = strlen(name);
    while (length && isspace((unsigned char)name[length - 1])) length--;
    unsigned offset = lv_dropdown_get_selected(offset_dropdown);
    if (!length || length >= CITY_NAME_SIZE || offset >= TAB5_CLOCK_OFFSET_COUNT) {
        show_message(dialog, !length ? "Enter a city name." : "Use a shorter city name.");
        return;
    }

    city_clocks_t *updated = lv_malloc(sizeof(*updated));
    if (!updated) {
        show_message(dialog, "Could not save the clock.");
        return;
    }
    *updated = clocks;
    city_clock_t city = { .offset = offset };
    memcpy(city.name, name, length);
    updated->entries[selected_city] = city;
    if (selected_city == updated->count) updated->count++;
    bool saved = save_clocks(updated);
    lv_free(updated);
    if (saved) {
        close_dialog();
        render_clocks();
    } else {
        show_message(dialog, "Could not save the clock.");
    }
}

static void open_editor(unsigned index)
{
    if (!open_overlay()) return;
    if (index == CITY_LIMIT) {
        lv_obj_t *notice = wp_dialog_text_create(overlay, "City clock limit",
            "Delete a clock before adding another.", "OK", "Cancel");
        bind_buttons(notice, dismiss_dialog, dismiss_dialog);
        return;
    }
    selected_city = index;
    bool editing = index < clocks.count;
    lv_obj_t *dialog = wp_dialog_clock_city_create(overlay, editing ? "Edit city clock" : "Add city clock",
                                                   "", "Save", "Cancel");
    if (!bind_buttons(dialog, save_city, dismiss_dialog)) return;
    name_field = lv_obj_get_child_by_type(dialog, 0, &lv_textarea_class);
    offset_dropdown = lv_obj_get_child_by_type(dialog, 0, &lv_dropdown_class);
    if (!name_field || !offset_dropdown ||
        lv_dropdown_get_option_count(offset_dropdown) != TAB5_CLOCK_OFFSET_COUNT) {
        close_dialog();
        return;
    }

    lv_dropdown_set_selected(offset_dropdown, editing ? clocks.entries[index].offset : TAB5_CLOCK_UTC_OFFSET_INDEX);
    lv_textarea_set_one_line(name_field, true);
    lv_textarea_set_max_length(name_field, CITY_NAME_SIZE - 1);
    if (editing) lv_textarea_set_text(name_field, clocks.entries[index].name);
    show_message(dialog, "");
    lv_obj_set_style_pad_row(dialog, 8, LV_PART_MAIN);
    lumia_keyboard_align_dialog(dialog);
}

static void add_city(lv_event_t *event)
{
    (void)event;
    open_editor(clocks.count);
}

static void edit_city(lv_event_t *event)
{
    (void)event;
    close_dialog();
    open_editor(selected_city);
}

static void delete_city(lv_event_t *event)
{
    lv_obj_t *dialog = lv_event_get_user_data(event);
    city_clocks_t *updated = lv_malloc(sizeof(*updated));
    if (!updated) {
        show_message(dialog, "Could not delete the clock.");
        return;
    }
    *updated = clocks;
    updated->count--;
    memmove(&updated->entries[selected_city], &updated->entries[selected_city + 1],
            (updated->count - selected_city) * sizeof(updated->entries[0]));
    memset(&updated->entries[updated->count], 0, sizeof(updated->entries[0]));
    bool saved = save_clocks(updated);
    lv_free(updated);
    if (saved) {
        close_dialog();
        render_clocks();
    } else {
        show_message(dialog, "Could not delete the clock.");
    }
}

static void confirm_delete(lv_event_t *event)
{
    (void)event;
    close_dialog();
    if (!open_overlay()) return;
    lv_obj_t *dialog = wp_dialog_text_create(overlay, "Delete city clock?",
                                              clocks.entries[selected_city].name, "Delete", "Cancel");
    if (bind_buttons(dialog, delete_city, dismiss_dialog)) {
        show_message(dialog, clocks.entries[selected_city].name);
    }
}

static void choose_action(lv_event_t *event)
{
    if (!open_overlay()) return;
    selected_city = (unsigned)(uintptr_t)lv_event_get_user_data(event);
    lv_obj_t *dialog = wp_dialog_text_create(overlay, "City clock",
                                              clocks.entries[selected_city].name, "Edit", "Delete");
    if (!bind_buttons(dialog, edit_city, confirm_delete)) return;
    show_message(dialog, clocks.entries[selected_city].name);
    lv_obj_t *cancel = wp_button_create(dialog, "Cancel", "none");
    if (cancel) {
        lv_obj_set_width(cancel, lv_pct(100));
        lv_obj_add_event_cb(cancel, dismiss_dialog, LV_EVENT_CLICKED, NULL);
    }
}

static void attach_clock_screen(lv_obj_t *screen)
{
    lv_obj_t *list = lv_obj_find_by_name(screen, "clock_view");
    lv_obj_t *add = lv_obj_find_by_name(screen, "add_button");
    if (!list || !add) return;
    city_list = list;
    lv_obj_set_scrollable(screen, false);
    lv_obj_set_scrollable(list, true);
    lv_obj_set_scroll_dir(list, LV_DIR_VER);
    lv_obj_set_clickable(add, true);
    lv_obj_add_event_cb(add, add_city, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(screen, dismiss_dialog, LV_EVENT_SCREEN_UNLOAD_START, NULL);
    render_clocks();
    lv_subject_add_observer_obj(sb_system_time, refresh_times, list, NULL);
}

esp_err_t tab5_city_clocks_start(void)
{
    lumia_app_screens_set_clock(attach_clock_screen);
    esp_err_t result = nvs_open("lumia", NVS_READWRITE, &storage);
    if (result != ESP_OK) return result;
    storage_ready = true;

    size_t size = sizeof(clocks);
    result = nvs_get_blob(storage, STORAGE_KEY, &clocks, &size);
    if (result == ESP_ERR_NVS_NOT_FOUND) return ESP_OK;
    bool valid = result == ESP_OK && size == sizeof(clocks) && clocks.count <= CITY_LIMIT;
    for (unsigned i = 0; valid && i < clocks.count; i++) {
        const city_clock_t *city = &clocks.entries[i];
        valid = city->name[0] && memchr(city->name, '\0', sizeof(city->name)) &&
                city->offset < TAB5_CLOCK_OFFSET_COUNT;
    }
    if (valid) return ESP_OK;
    memset(&clocks, 0, sizeof(clocks));
    return result == ESP_OK ? ESP_ERR_INVALID_RESPONSE : result;
}
