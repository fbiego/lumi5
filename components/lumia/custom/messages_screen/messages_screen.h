#ifndef LUMIA_MESSAGES_SCREEN_H
#define LUMIA_MESSAGES_SCREEN_H

#include "../../lumia.h"

lv_obj_t * lumia_messages_screen_create(void);
bool lumia_messages_close_thread(lv_obj_t * screen);
void lumia_messages_set_nearby_handler(void (*open)(bool), bool (*send)(const char *), size_t max_bytes);
void lumia_messages_nearby_status(const char * status, bool ready);
void lumia_messages_nearby_message(const char * text, bool received);

#endif
