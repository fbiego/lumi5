#ifndef LUMIA_SETTINGS_SCREEN_H
#define LUMIA_SETTINGS_SCREEN_H

#include "../../lumia.h"

lv_obj_t * lumia_settings_screen_create(void);
bool lumia_settings_close_panel(lv_obj_t * screen);
void lumia_settings_set_manual_time_callback(lv_event_cb_t callback);

#endif
