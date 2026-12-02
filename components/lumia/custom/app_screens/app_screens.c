#include "app_screens.h"

typedef struct {
    const char * id;
    lv_obj_t * (*create)(void);
} app_screen_t;

static void (*attach_camera_preview)(lv_obj_t * screen, lv_obj_t * preview);

void lumia_app_screens_set_camera_preview(void (*attach)(lv_obj_t * screen, lv_obj_t * preview))
{
    attach_camera_preview = attach;
}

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

static const app_screen_t apps[] = {
    {"screen_calendar", screen_calendar_create},

    /* Each new screen factory becomes available when its XML is exported. */
#if __has_include("../../screens/apps/screen_alarms/screen_alarms_gen.h")
    {"screen_alarms", screen_alarms_create},
#endif
#if __has_include("../../screens/apps/screen_calculator/screen_calculator_gen.h")
    {"screen_calculator", screen_calculator_create},
#endif
#if __has_include("../../screens/apps/screen_camera/screen_camera_gen.h")
    {"screen_camera", create_camera_screen},
#endif
#if __has_include("../../screens/apps/screen_contacts/screen_contacts_gen.h")
    {"screen_contacts", screen_contacts_create},
#endif
#if __has_include("../../screens/apps/screen_files/screen_files_gen.h")
    {"screen_files", screen_files_create},
#endif
#if __has_include("../../screens/apps/screen_level/screen_level_gen.h")
    {"screen_level", screen_level_create},
#endif
#if __has_include("../../screens/apps/screen_messages/screen_messages_gen.h")
    {"screen_messages", screen_messages_create},
#endif
#if __has_include("../../screens/apps/screen_music/screen_music_gen.h")
    {"screen_music", screen_music_create},
#endif
#if __has_include("../../screens/apps/screen_phone/screen_phone_gen.h")
    {"screen_phone", screen_phone_create},
#endif
#if __has_include("../../screens/apps/screen_photos/screen_photos_gen.h")
    {"screen_photos", screen_photos_create},
#endif
#if __has_include("../../screens/apps/screen_radio/screen_radio_gen.h")
    {"screen_radio", screen_radio_create},
#endif
#if __has_include("../../screens/apps/screen_recorder/screen_recorder_gen.h")
    {"screen_recorder", screen_recorder_create},
#endif
#if __has_include("../../screens/apps/screen_sound_meter/screen_sound_meter_gen.h")
    {"screen_sound_meter", screen_sound_meter_create},
#endif
#if __has_include("../../screens/apps/screen_stopwatch/screen_stopwatch_gen.h")
    {"screen_stopwatch", screen_stopwatch_create},
#endif
#if __has_include("../../screens/apps/screen_store/screen_store_gen.h")
    {"screen_store", screen_store_create},
#endif
#if __has_include("../../screens/apps/screen_timers/screen_timers_gen.h")
    {"screen_timers", screen_timers_create},
#endif
#if __has_include("../../screens/apps/screen_weather/screen_weather_gen.h")
    {"screen_weather", screen_weather_create},
#endif
};

lv_obj_t * lumia_app_screen_create(const char * id)
{
    for (size_t i = 0; i < sizeof(apps) / sizeof(apps[0]); i++) {
        if (lv_streq(apps[i].id, id)) return apps[i].create();
    }
    return NULL;
}
