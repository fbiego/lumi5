#ifndef LUMIA_FALLING_KEYS_H
#define LUMIA_FALLING_KEYS_H

#include "../../lumia.h"

lv_obj_t * lumia_falling_keys_create(void);
void lumia_falling_keys_set_note_handler(void (*handler)(unsigned lane));

#endif
