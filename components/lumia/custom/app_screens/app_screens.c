#include "app_screens.h"

#include "../keyboard/keyboard.h"
#include "../messages_screen/messages_screen.h"
#include "../espverse/espverse.h"
#include "../falling_keys/falling_keys.h"
#include "../puzzle_games/puzzle_games.h"

typedef struct {
    const char * id;
    lv_obj_t * (*create)(void);
    lumia_app_orientation_t orientation;
} app_screen_t;

static lumia_app_orientation_t orientation_policy;
static int32_t preferred_orientation;
static void (*attach_camera_preview)(lv_obj_t * screen, lv_obj_t * preview);
static void (*attach_clock)(lv_obj_t * screen);
static void (*attach_radio)(lv_obj_t * screen);
static void (*attach_weather)(lv_obj_t * screen);

void lumia_app_screens_set_camera_preview(void (*attach)(lv_obj_t * screen, lv_obj_t * preview))
{
    attach_camera_preview = attach;
}

void lumia_app_screens_set_clock(void (*attach)(lv_obj_t * screen))
{
    attach_clock = attach;
}

#if __has_include("../../screens/apps/screen_radio/screen_radio_gen.h")
static lv_obj_t * create_radio_screen(void)
{
    lv_obj_t * screen = screen_radio_create();
    if (screen && attach_radio) attach_radio(screen);
    return screen;
}
#endif

void lumia_app_screens_set_radio(void (*attach)(lv_obj_t * screen))
{
    attach_radio = attach;
}

#if __has_include("../../screens/apps/screen_clock/screen_clock_gen.h")
static lv_obj_t * create_clock_screen(void)
{
    lv_obj_t * screen = screen_clock_create();
    if (screen && attach_clock) attach_clock(screen);
    return screen;
}
#endif

#if __has_include("../../screens/apps/screen_camera/screen_camera_gen.h")
static lv_obj_t * create_camera_screen(void)
{
    lv_obj_t * screen = screen_camera_create();
    if (!screen || !attach_camera_preview) return screen;

    lv_obj_t * preview = lv_obj_get_child_by_name(screen, "camera_view");
    if (preview) attach_camera_preview(screen, preview);
    return screen;
}
#endif

#if __has_include("../../screens/apps/screen_phone/screen_phone_gen.h")
static void close_phone_dialog(lv_event_t *event)
{
    lv_obj_delete(lv_event_get_user_data(event));
}

static bool show_phone_info(lv_obj_t *screen)
{
    lv_obj_t *overlay = lv_obj_create(screen);
    if (!overlay) return false;
    lv_obj_remove_style_all(overlay);
    lv_obj_set_size(overlay, lv_pct(100), lv_pct(100));
    lv_obj_center(overlay);
    lv_obj_set_style_bg_color(overlay, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(overlay, LV_OPA_50, LV_PART_MAIN);
    lv_obj_set_clickable(overlay, true);
    lv_obj_set_scrollable(overlay, false);

    lv_obj_t *dialog = wp_dialog_text_create(overlay, "Device information",
                                             "Lumi5\nM5Stack Tab5", "Close", "");
    lv_obj_t *close = dialog ? lv_obj_find_by_name(dialog, "save_button") : NULL;
    lv_obj_t *cancel = dialog ? lv_obj_find_by_name(dialog, "cancel_button") : NULL;
    if (!close || !cancel) {
        lv_obj_delete(overlay);
        return false;
    }
    lv_obj_set_hidden(cancel, true);
    lv_obj_set_name(close, "close");
    lv_obj_set_width(close, lv_pct(100));
    lv_obj_add_event_cb(close, close_phone_dialog, LV_EVENT_CLICKED, overlay);
    return true;
}

static void phone_key_clicked(lv_event_t *event)
{
    lv_obj_t *key = lv_event_get_current_target_obj(event);
    lv_obj_t *label = lv_obj_get_child_by_type(key, 0, &lv_label_class);
    if (!label) return;
    const char *text = lv_label_get_text(label);
    if (!text[0] || text[1]) return;

    lv_obj_t *number = lv_event_get_user_data(event);
    lumia_keyboard_play_key_sound();
    lv_textarea_add_char(number, text[0]);
    if (lv_streq(lv_textarea_get_text(number), "*#06#") &&
        show_phone_info(lv_obj_get_screen(number))) {
        lv_textarea_set_text(number, "");
    }
}

static void phone_backspace_clicked(lv_event_t *event)
{
    lumia_keyboard_play_key_sound();
    lv_textarea_delete_char(lv_event_get_user_data(event));
}

static lv_obj_t *create_phone_screen(void)
{
    lv_obj_t *screen = screen_phone_create();
    if (!screen) return NULL;
    lv_obj_t *number_row = lv_obj_get_child(screen, 0);
    lv_obj_t *keypad_panel = lv_obj_get_child(screen, 1);
    if (!number_row || !keypad_panel) return screen;
    lv_obj_t *number = lv_obj_get_child_by_type(number_row, 0, &lv_textarea_class);
    lv_obj_t *backspace = lv_obj_get_child_by_type(number_row, 0, &lv_image_class);
    lv_obj_t *keypad = lv_obj_get_child(keypad_panel, 0);
    if (!number || !backspace || !keypad) return screen;

    lv_textarea_set_text(number, "");
    lv_textarea_set_one_line(number, true);
    lv_textarea_set_accepted_chars(number, "0123456789*#");
    lv_textarea_set_max_length(number, 32);
    lv_obj_set_clickable(number, false);
    lv_obj_set_click_focusable(number, false);
    lv_obj_add_event_cb(backspace, phone_backspace_clicked, LV_EVENT_CLICKED, number);

    for (uint32_t i = 0; i < lv_obj_get_child_count(keypad); i++) {
        lv_obj_t *key = lv_obj_get_child(keypad, i);
        lv_obj_set_clickable(key, true);
        lv_obj_add_event_cb(key, phone_key_clicked, LV_EVENT_CLICKED, number);
    }
    return screen;
}
#endif

void lumia_app_screens_set_weather(void (*attach)(lv_obj_t * screen))
{
    attach_weather = attach;
}

#if __has_include("../../screens/apps/screen_weather/screen_weather_gen.h")
static lv_obj_t * create_weather_screen(void)
{
    lv_obj_t * screen = screen_weather_create();
    if (screen && attach_weather) attach_weather(screen);
    return screen;
}
#endif

static const app_screen_t apps[] = {
    {.id = "screen_calendar", .create = screen_calendar_create},
    {.id = "screen_espverse", .create = lumia_espverse_create},

    /* Each new screen factory becomes available when its XML is exported. */
#if __has_include("../../screens/apps/screen_alarms/screen_alarms_gen.h")
    {.id = "screen_alarms", .create = screen_alarms_create},
#endif
#if __has_include("../../screens/apps/screen_calculator/screen_calculator_gen.h")
    {.id = "screen_calculator", .create = screen_calculator_create},
#endif
#if __has_include("../../screens/apps/screen_camera/screen_camera_gen.h")
    {.id = "screen_camera", .create = create_camera_screen},
#endif
#if __has_include("../../screens/apps/screen_contacts/screen_contacts_gen.h")
    {.id = "screen_contacts", .create = screen_contacts_create},
#endif
#if __has_include("../../screens/apps/screen_files/screen_files_gen.h")
    {.id = "screen_files", .create = screen_files_create},
#endif
#if __has_include("../../screens/apps/screen_level/screen_level_gen.h")
    {.id = "screen_level", .create = screen_level_create},
#endif
#if __has_include("../../screens/apps/screen_messages/screen_messages_gen.h")
    {.id = "screen_messages", .create = lumia_messages_screen_create},
#endif
#if __has_include("../../screens/apps/screen_music/screen_music_gen.h")
    {.id = "screen_music", .create = screen_music_create},
#endif
#if __has_include("../../screens/apps/screen_phone/screen_phone_gen.h")
    {.id = "screen_phone", .create = create_phone_screen},
#endif
#if __has_include("../../screens/apps/screen_photos/screen_photos_gen.h")
    {.id = "screen_photos", .create = screen_photos_create},
#endif
#if __has_include("../../screens/apps/screen_radio/screen_radio_gen.h")
    {.id = "screen_radio", .create = create_radio_screen},
#endif
#if __has_include("../../screens/apps/screen_recorder/screen_recorder_gen.h")
    {.id = "screen_recorder", .create = screen_recorder_create},
#endif
#if __has_include("../../screens/apps/screen_sound_meter/screen_sound_meter_gen.h")
    {.id = "screen_sound_meter", .create = screen_sound_meter_create},
#endif
#if __has_include("../../screens/apps/screen_stopwatch/screen_stopwatch_gen.h")
    {.id = "screen_stopwatch", .create = screen_stopwatch_create},
#endif
#if __has_include("../../screens/apps/screen_store/screen_store_gen.h")
    {.id = "screen_store", .create = screen_store_create},
#endif
#if __has_include("../../screens/apps/screen_timers/screen_timers_gen.h")
    {.id = "screen_timers", .create = screen_timers_create},
#endif
#if __has_include("../../screens/apps/screen_weather/screen_weather_gen.h")
    {.id = "screen_weather", .create = create_weather_screen},
#endif
#if __has_include("../../screens/apps/screen_clock/screen_clock_gen.h")
    {.id = "screen_clock", .create = create_clock_screen},
#endif
    {"screen_falling_keys", lumia_falling_keys_create, LUMIA_APP_ORIENTATION_PORTRAIT},
    {"screen_memory_cards", lumia_memory_cards_create, LUMIA_APP_ORIENTATION_PORTRAIT},
    {"screen_circuit_paths", lumia_circuit_paths_create, LUMIA_APP_ORIENTATION_PORTRAIT},
};

bool lumia_app_orientation_is_locked(void)
{
    return orientation_policy != LUMIA_APP_ORIENTATION_SYSTEM;
}

int32_t lumia_app_preferred_orientation(void)
{
    return lumia_app_orientation_is_locked() ?
           preferred_orientation : lv_subject_get_int(sb_system_orientation);
}

static int32_t app_orientation(void)
{
    if (orientation_policy == LUMIA_APP_ORIENTATION_SYSTEM) return preferred_orientation;
    return orientation_policy == LUMIA_APP_ORIENTATION_LANDSCAPE;
}

lumia_app_orientation_t lumia_app_set_orientation(lumia_app_orientation_t policy)
{
    lumia_app_orientation_t previous = orientation_policy;
    preferred_orientation = lumia_app_preferred_orientation();
    orientation_policy = policy;
    int32_t orientation = app_orientation();
    if (previous != policy && lumia_app_orientation_is_locked() &&
        lv_subject_get_int(sb_system_orientation) == orientation) {
        lumia_subject_system_orientation_change(orientation);
    } else {
        lv_subject_set_int(sb_system_orientation, orientation);
    }
    return previous;
}

bool lumia_app_accept_orientation(int32_t value)
{
    if (!lumia_app_orientation_is_locked() || value == app_orientation()) return true;
    lv_subject_set_int(sb_system_orientation, app_orientation());
    return false;
}

lv_obj_t * lumia_app_screen_create(const char * id)
{
    for (size_t i = 0; i < sizeof(apps) / sizeof(apps[0]); i++) {
        if (!lv_streq(apps[i].id, id)) continue;
        lumia_app_orientation_t previous = lumia_app_set_orientation(apps[i].orientation);
        lv_obj_t *screen = apps[i].create();
        if (!screen) lumia_app_set_orientation(previous);
        return screen;
    }
    return NULL;
}
