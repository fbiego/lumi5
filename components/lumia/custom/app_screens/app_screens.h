#ifndef LUMIA_APP_SCREENS_H
#define LUMIA_APP_SCREENS_H

#include "../../lumia.h"

lv_obj_t * lumia_app_screen_create(const char * id);
void lumia_app_screens_set_camera_preview(void (*attach)(lv_obj_t * screen, lv_obj_t * preview));

#endif
