#ifndef LUMIA_KEYBOARD_H
#define LUMIA_KEYBOARD_H

#include "../../lumia.h"

void lumia_keyboard_init(lv_obj_t * layer);
void lumia_keyboard_open(lv_obj_t * field);
void lumia_keyboard_align_dialog(lv_obj_t * dialog);
bool lumia_keyboard_close(void);
void lumia_keyboard_set_key_sound_handler(void (*handler)(void));
void lumia_keyboard_play_key_sound(void);

#endif
