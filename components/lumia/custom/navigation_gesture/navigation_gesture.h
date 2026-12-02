#ifndef LUMIA_NAVIGATION_GESTURE_H
#define LUMIA_NAVIGATION_GESTURE_H

#include "../../lumia.h"

void lumia_navigation_gesture_init(lv_obj_t * layer);
void lumia_navigation_set_sleep_handler(void (*handler)(void));

#endif
