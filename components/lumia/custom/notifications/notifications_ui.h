#ifndef LUMIA_NOTIFICATIONS_UI_H
#define LUMIA_NOTIFICATIONS_UI_H

#include "../../lumia.h"

void lumia_notifications_attach(lv_obj_t * list);
void lumia_notification_hide_banner(void);
lv_obj_t * lumia_notification_settings_create(lv_obj_t * parent);

#endif
