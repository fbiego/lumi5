#include "home_screen.h"

#include "../app_screens/app_screens.h"
#include "../keyboard/keyboard.h"
#include "../messages_screen/messages_screen.h"
#include "../m5burner/m5burner.h"
#include "../settings_screen/settings_screen.h"
#include "../status_overlay/status_overlay.h"

enum {
    HOME_TILES,
    HOME_APPS,
    HOME_PAGE_COUNT,
};

static lv_obj_t * home_screen;
static lv_obj_t * settings_screen;
static struct {
    bool valid;
    uint32_t page;
    int32_t scroll_y[HOME_PAGE_COUNT];
} home_return;

static lv_obj_t * home_page_view(lv_obj_t * tileview, uint32_t page)
{
    return lv_obj_get_child(lv_obj_get_child(tileview, page), 0);
}

static bool show_home_tiles(lv_obj_t * tileview)
{
    if (!tileview) return false;
    lv_obj_t * tile_home = lv_obj_get_child(tileview, HOME_TILES);
    if (!tile_home || lv_tileview_get_tile_active(tileview) == tile_home) return false;
    lv_tileview_set_tile(tileview, tile_home, LV_ANIM_ON);
    return true;
}

static void home_resolution_changed_cb(lv_event_t * e)
{
    lv_obj_t * tileview = lv_event_get_user_data(e);
    lv_obj_t * selected = lv_tileview_get_tile_active(tileview);

    /* The tiles resize with the display, but the scroll offset is in pixels. */
    lv_obj_update_layout(tileview);
    if (selected) lv_tileview_set_tile(tileview, selected, LV_ANIM_OFF);

    for (uint32_t page = 0; page < HOME_PAGE_COUNT; page++) {
        lv_obj_t * view = home_page_view(tileview, page);
        int32_t scroll_y = lv_obj_get_scroll_y(view);
        int32_t max_scroll = LV_MAX(0, scroll_y + lv_obj_get_scroll_bottom(view));
        lv_obj_scroll_to_y(view, LV_CLAMP(0, scroll_y, max_scroll), LV_ANIM_OFF);
    }
}

static void home_tileview_deleted_cb(lv_event_t * e)
{
    lv_obj_t * tileview = lv_event_get_current_target_obj(e);
    lv_display_remove_event_cb_with_user_data(lv_obj_get_display(tileview),
                                              home_resolution_changed_cb, tileview);
}

static void replace_screen(lv_obj_t * screen)
{
    if (screen) {
        lv_screen_load_anim(screen, LV_SCREEN_LOAD_ANIM_NONE, 0, 0, true);
    }
}

static lv_obj_t * create_system_screen(lv_obj_t * (*create)(void))
{
    lumia_app_orientation_t previous = lumia_app_set_orientation(LUMIA_APP_ORIENTATION_SYSTEM);
    lv_obj_t * screen = create();
    if (!screen) lumia_app_set_orientation(previous);
    return screen;
}

static void remember_home_position(lv_obj_t * launcher)
{
    if (!home_screen || lv_screen_active() != home_screen) return;

    home_return.valid = false;
    lv_obj_t * tileview = lv_obj_get_child_by_type(home_screen, 0, &lv_tileview_class);
    if (!tileview) return;

    lv_obj_t * apps_tile = lv_obj_get_child(tileview, HOME_APPS);
    lv_obj_t * origin_tile = lv_tileview_get_tile_active(tileview);
    if (launcher && lv_obj_get_screen(launcher) == home_screen) {
        origin_tile = lv_obj_get_parent(lv_obj_get_parent(launcher));
    }
    home_return.page = origin_tile == apps_tile ? HOME_APPS : HOME_TILES;
    for (uint32_t page = 0; page < HOME_PAGE_COUNT; page++) {
        home_return.scroll_y[page] = lv_obj_get_scroll_y(home_page_view(tileview, page));
    }
    home_return.valid = true;
}

bool lumia_open_app(const char * app, lv_obj_t * launcher)
{
    if (!app) return false;
    bool is_settings = lv_streq(app, "screen_settings");
    if (is_settings && settings_screen && lv_screen_active() == settings_screen) return true;

    remember_home_position(launcher);
    lv_obj_t * screen = is_settings ? create_system_screen(lumia_settings_screen_create) :
                                     lumia_app_screen_create(app);
    if (!screen) return false;

    lumia_keyboard_close();
    if (is_settings) {
        settings_screen = screen;
        lv_obj_null_on_delete(&settings_screen);
    }
    replace_screen(screen);
    return true;
}

void lumia_open_settings(lv_obj_t * launcher)
{
    lumia_open_app("screen_settings", launcher);
}

bool lumia_open_settings_section(const char * section)
{
    return lumia_settings_has_section(section) && lumia_open_app("screen_settings", NULL) &&
           lumia_settings_select_section(settings_screen, section);
}

void app_launch_event_cb(lv_event_t * e)
{
    const char * app = lv_event_get_user_data(e);
    lv_obj_t * entry = lv_event_get_current_target_obj(e);
    if (!app || lv_obj_get_screen(entry) != home_screen || lv_screen_active() != home_screen) return;

    lumia_open_app(app, entry);
}

void lumia_back_button_cb(lv_event_t * e)
{
    (void)e;
    if (lumia_keyboard_close()) return;

    lv_obj_t * current = lv_screen_active();
    if (!current) return;
    if (current == home_screen) {
        show_home_tiles(lv_obj_get_child_by_type(current, 0, &lv_tileview_class));
        return;
    }
    if (current == settings_screen && lumia_settings_close_panel(current)) return;
    if (lumia_messages_close_thread(current)) return;
    if (lumia_m5burner_close_detail(current)) return;

    lv_obj_t * home = create_system_screen(screen_home_create);
    if (!home) return;
    replace_screen(home);

    if (home_return.valid) {
        lv_obj_t * tileview = lv_obj_get_child_by_type(home, 0, &lv_tileview_class);
        lv_obj_update_layout(tileview);
        for (uint32_t page = 0; page < HOME_PAGE_COUNT; page++) {
            lv_obj_scroll_to_y(home_page_view(tileview, page), home_return.scroll_y[page], LV_ANIM_OFF);
        }
        lv_tileview_set_tile_by_index(tileview, home_return.page, 0, LV_ANIM_OFF);
        home_return.valid = false;
    }
}

void lumia_home_button_cb(lv_event_t * e)
{
    (void)e;
    if (lv_screen_active() != home_screen) {
        lv_obj_t * home = create_system_screen(screen_home_create);
        if (!home) return;
        home_return.valid = false;
        replace_screen(home);
        return;
    }

    lv_obj_t * tv = lv_obj_get_child_by_type(home_screen, 0, &lv_tileview_class);
    if (!tv || show_home_tiles(tv)) return;

    lv_obj_scroll_to_y(home_page_view(tv, HOME_TILES), 0, LV_ANIM_ON);
}

void on_home_screen_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * home = lv_event_get_target(e);
    if (code == LV_EVENT_DELETE && home == home_screen) home_screen = NULL;
    if (code != LV_EVENT_SCREEN_LOAD_START) return;

    home_screen = home;

#ifdef LV_EDITOR_PREVIEW
    lumia_status_overlay_init();
#endif

    if (lv_obj_get_child_by_type(home, 0, &lv_tileview_class)) return;

    lv_obj_t * tv = lv_tileview_create(home);
    lv_obj_set_style_bg_opa(tv, 0, 0);
    lv_obj_set_style_bg_opa(tv, 0, LV_PART_SCROLLBAR);
    lv_obj_set_style_bg_opa(tv, 0, LV_PART_SCROLLBAR | LV_STATE_SCROLLED);

    lv_obj_t * tile_home = lv_tileview_add_tile(tv, HOME_TILES, 0, LV_DIR_RIGHT);
    home_view_create(tile_home);

    lv_obj_t * tile_apps = lv_tileview_add_tile(tv, HOME_APPS, 0, LV_DIR_LEFT);
    lv_obj_t * apps = apps_view_create(tile_apps);
    if (apps) {
        lv_obj_t * circuit = app_list_item_create(apps, icon_microchip, "Circuit Paths", "screen_circuit_paths");
        if (circuit) lv_obj_move_to_index(circuit, 4);
        lv_obj_t * game = app_list_item_create(apps, icon_piano, "Falling Keys", "screen_falling_keys");
        if (game) lv_obj_move_to_index(game, 7);
        lv_obj_t * memory = app_list_item_create(apps, icon_brainstorm, "Memory Cards", "screen_memory_cards");
        if (memory) lv_obj_move_to_index(memory, 10);
    }

    lv_tileview_set_tile(tv, tile_home, LV_ANIM_OFF);
    lv_display_add_event_cb(lv_obj_get_display(tv), home_resolution_changed_cb,
                            LV_EVENT_RESOLUTION_CHANGED, tv);
    lv_obj_add_event_cb(tv, home_tileview_deleted_cb, LV_EVENT_DELETE, NULL);
}
