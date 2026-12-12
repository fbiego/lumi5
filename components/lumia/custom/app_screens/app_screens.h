#ifndef LUMIA_APP_SCREENS_H
#define LUMIA_APP_SCREENS_H

#include "../../lumia.h"

typedef enum {
    LUMIA_APP_ORIENTATION_SYSTEM,
    LUMIA_APP_ORIENTATION_PORTRAIT,
    LUMIA_APP_ORIENTATION_LANDSCAPE,
} lumia_app_orientation_t;

lv_obj_t * lumia_app_screen_create(const char * id);
lumia_app_orientation_t lumia_app_set_orientation(lumia_app_orientation_t policy);
int32_t lumia_app_preferred_orientation(void);
bool lumia_app_orientation_is_locked(void);
bool lumia_app_accept_orientation(int32_t value);
void lumia_app_screens_set_camera_preview(void (*attach)(lv_obj_t * screen, lv_obj_t * preview));
void lumia_app_screens_set_clock(void (*attach)(lv_obj_t * screen));
void lumia_app_screens_set_radio(void (*attach)(lv_obj_t * screen));
void lumia_app_screens_set_weather(void (*attach)(lv_obj_t * screen));

#endif
