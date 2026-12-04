#ifndef LUMIA_LOCKSCREEN_H
#define LUMIA_LOCKSCREEN_H

#include "../../lumia.h"

bool lumia_lockscreen_show(lv_obj_t * status_bar, bool animated, void (*ready)(void));
bool lumia_lockscreen_is_visible(void);
void lumia_lockscreen_set_sound_handler(void (*handler)(bool locked));
void lumia_lockscreen_set_sleep_handler(void (*handler)(void));
void lumia_lockscreen_set_pin_validator(bool (*validator)(const char *pin));

#endif
