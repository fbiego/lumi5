#include "settings_screen.h"

#include "../keyboard/keyboard.h"
#include "../notifications/notifications_ui.h"
#include "../wallpaper/wallpaper.h"

typedef struct {
    const char * id;
    const char * title;
    const void * const * icon;
    lv_obj_t * (*create)(lv_obj_t * parent);
} settings_section_t;

static void (*time_view_handler)(lv_obj_t *content);
static void (*wifi_view_handler)(lv_obj_t *list);
static void (*accounts_view_handler)(lv_obj_t *content);
static void (*updates_view_handler)(lv_obj_t *content);
static void (*about_view_handler)(lv_obj_t *content);

void lumia_settings_set_update_view_handlers(void (*updates)(lv_obj_t *content),
                                             void (*about)(lv_obj_t *content))
{
    updates_view_handler = updates;
    about_view_handler = about;
}

void lumia_settings_set_accounts_view_handler(void (*handler)(lv_obj_t *content))
{
    accounts_view_handler = handler;
}

void lumia_settings_set_wifi_view_handler(void (*handler)(lv_obj_t *list))
{
    wifi_view_handler = handler;
}

void lumia_settings_set_time_view_handler(void (*handler)(lv_obj_t *content))
{
    time_view_handler = handler;
}

static const settings_section_t sections[] = {
    {"system", "System", &icon_settings_system, settings_system_create},
    {"personalization", "Personalization", &icon_settings_personalization, settings_personalization_create},
    /* The detail factories are available after the LVGL Pro XML export. */
#if __has_include("../../components/system/views/settings/settings_devices/settings_devices_gen.h")
    {"devices", "Devices", &icon_settings_devices, settings_devices_create},
    {"connectivity", "Connectivity", &icon_settings_connectivity, settings_connectivity_create},
    {"apps", "Apps", &icon_settings_apps, settings_apps_create},
    {"notifications", "Notifications", &img_notification, lumia_notification_settings_create},
    {"time", "Time & Language", &icon_settings_time, settings_time_create},
    {"accounts", "Accounts", &icon_settings_accounts, settings_accounts_create},
    {"updates", "Updates", &icon_settings_updates, settings_updates_create},
    {"about", "About", &icon_settings_about, settings_about_create},
#endif
};

static const settings_section_t * settings_section_find(const char * id)
{
    if (!id) return NULL;
    for (unsigned i = 0; i < sizeof(sections) / sizeof(sections[0]); i++) {
        if (lv_streq(id, sections[i].id)) return &sections[i];
    }
    return NULL;
}

bool lumia_settings_has_section(const char * id)
{
    return settings_section_find(id) != NULL;
}

static const void * settings_row_icon(lv_obj_t * row)
{
    lv_obj_t * image = lv_obj_get_child_by_type(row, 0, &lv_image_class);
    return image ? lv_image_get_src(image) : NULL;
}

static const settings_section_t * settings_section_for_row(lv_obj_t * row, const char * id)
{
    if (id && !lv_streq(id, "none")) return settings_section_find(id);
    const void * icon = settings_row_icon(row);
    if (!icon) return NULL;
    for (unsigned i = 0; i < sizeof(sections) / sizeof(sections[0]); i++) {
        if (*sections[i].icon == icon) return &sections[i];
    }
    return NULL;
}

static void settings_panel_back_cb(lv_event_t * e)
{
    lv_obj_t * panel = lv_event_get_user_data(e);
    lumia_keyboard_close();
    lv_obj_set_hidden(panel, true);
}

bool lumia_settings_close_panel(lv_obj_t * screen)
{
    lv_obj_t * panel = lv_obj_get_child_by_name(screen, "panel_view");
    if (!panel || lv_obj_is_hidden(panel)) return false;

    lv_obj_set_hidden(panel, true);
    return true;
}

static void settings_panel_show(lv_obj_t * panel, const settings_section_t * section)
{
    if (lv_obj_get_user_data(panel) != section) {
        lv_obj_clean(panel);
        lv_obj_t * title = settings_title_create(panel, *section->icon, section->title);
        lv_obj_t * back = lv_obj_get_child_by_name(title, "settings_back_button");
        if (back) lv_obj_add_event_cb(back, settings_panel_back_cb, LV_EVENT_CLICKED, panel);
        lv_obj_t * content = section->create(panel);
        if (content && section->create == settings_personalization_create) {
            lumia_wallpaper_bind_selectors(content);
        }
        if (content && time_view_handler && lv_streq(section->id, "time")) {
            time_view_handler(content);
        }
        if (content && accounts_view_handler && lv_streq(section->id, "accounts")) {
            accounts_view_handler(content);
        }
        if (content && updates_view_handler && lv_streq(section->id, "updates")) {
            updates_view_handler(content);
        }
        if (content && about_view_handler && lv_streq(section->id, "about")) {
            about_view_handler(content);
        }
        if (content && wifi_view_handler) {
            lv_obj_t *list = lv_obj_find_by_name(content, "wifi_scan_list");
            if (list) wifi_view_handler(list);
        }
        lv_obj_set_user_data(panel, (void *)section);
        lv_obj_scroll_to_y(panel, 0, LV_ANIM_OFF);
    }
    lv_obj_set_hidden(panel, false);
}

static void settings_orientation_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    lv_obj_t * panel = lv_observer_get_target(observer);
    if (lv_subject_get_int(subject) == 1) {
        const settings_section_t * selected = lv_obj_get_user_data(panel);
        settings_panel_show(panel, selected ? selected : &sections[0]);
    } else {
        if (lv_obj_get_screen(panel) == lv_screen_active()) lumia_keyboard_close();
        lv_obj_set_hidden(panel, true);
    }
}

static bool settings_select(lv_obj_t * screen, const settings_section_t * section)
{
    if (!screen || !section) return false;
    lv_obj_t * panel = lv_obj_get_child_by_name(screen, "panel_view");
    if (!panel) return false;
    lumia_keyboard_close();
    settings_panel_show(panel, section);

    lv_obj_t * main = lv_obj_get_child_by_name(screen, "main_view");
    lv_obj_t * list = lv_obj_get_child(main, -1);
    for (uint32_t i = 0; i < lv_obj_get_child_count(list); i++) {
        lv_obj_t * item = lv_obj_get_child(list, i);
        lv_obj_set_state(item, LV_STATE_CHECKED, settings_row_icon(item) == *section->icon);
    }
    return true;
}

bool lumia_settings_select_section(lv_obj_t * screen, const char * id)
{
    return settings_select(screen, settings_section_find(id));
}

void settings_view_event_cb(lv_event_t * e)
{
    lv_obj_t * row = lv_event_get_current_target_obj(e);
    const settings_section_t * section = settings_section_for_row(row, lv_event_get_user_data(e));
    settings_select(lv_obj_get_screen(row), section);
}

lv_obj_t * lumia_settings_screen_create(void)
{
    lv_obj_t * screen = screen_settings_create();
    if (!screen) return NULL;

    lv_obj_t * main = lv_obj_get_child_by_name(screen, "main_view");
    lv_obj_t * panel = lv_obj_get_child_by_name(screen, "panel_view");
    lv_obj_t * list = lv_obj_get_child(main, -1);
    for (uint32_t i = 0; i < lv_obj_get_child_count(list); i++) {
        lv_obj_set_checkable(lv_obj_get_child(list, i), true);
    }

    lv_obj_set_hidden(panel, true);
    lv_obj_clean(panel);
    lv_subject_add_observer_obj(sb_system_orientation, settings_orientation_cb, panel, NULL);
    return screen;
}
