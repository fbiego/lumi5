#ifndef LUMIA_SETTINGS_SCREEN_H
#define LUMIA_SETTINGS_SCREEN_H

#include "../../lumia.h"

lv_obj_t * lumia_settings_screen_create(void);
bool lumia_settings_has_section(const char * id);
bool lumia_settings_select_section(lv_obj_t * screen, const char * id);
bool lumia_settings_close_panel(lv_obj_t * screen);
void lumia_settings_set_time_view_handler(void (*handler)(lv_obj_t *content));
void lumia_settings_set_wifi_view_handler(void (*handler)(lv_obj_t *list));
void lumia_settings_set_accounts_view_handler(void (*handler)(lv_obj_t *content));
void lumia_settings_set_update_view_handlers(void (*updates)(lv_obj_t *content),
                                             void (*about)(lv_obj_t *content));

#endif
