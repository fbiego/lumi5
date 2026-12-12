#ifndef LUMIA_NOTIFICATIONS_H
#define LUMIA_NOTIFICATIONS_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const void * icon;     /* Optional LVGL image source, valid while the notification is active. */
    const char * app_name;
    const char * title;
    const char * text;
    const char * time;     /* NULL uses the current system time. */
    const char * app_id;   /* Optional screen ID, e.g. "screen_settings". */
    const char * settings_section; /* Optional Settings destination, e.g. "updates". */
} lumia_notification_t;

/* Call on the LVGL thread or with its lock held after lumia_init().
 * Text is copied. Returns a notification ID, or zero if posting fails. */
uint32_t lumia_notification_post(const lumia_notification_t * notification);
bool lumia_notification_dismiss(uint32_t id);

/* Optional platform callback. It should enqueue playback without blocking LVGL. */
void lumia_notifications_set_sound_handler(void (*handler)(void));

#ifdef __cplusplus
}
#endif

#endif
