#ifndef LUMIA_WALLPAPER_H
#define LUMIA_WALLPAPER_H

#include "../../lumia.h"

void lumia_wallpaper_init(void);
void lumia_wallpaper_bind_selectors(lv_obj_t * personalization);
int32_t lumia_wallpaper_get_id(lv_subject_t * subject);
void lumia_wallpaper_set_id(lv_subject_t * subject, int32_t id);

#endif
