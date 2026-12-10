#ifndef LUMIA_HOME_SCREEN_H
#define LUMIA_HOME_SCREEN_H

#include "../../lumia.h"

void lumia_open_settings(lv_obj_t * launcher);
bool lumia_open_settings_section(const char * section);
bool lumia_open_app(const char * app, lv_obj_t * launcher);
void lumia_home_button_cb(lv_event_t * e);
void lumia_back_button_cb(lv_event_t * e);

#endif
