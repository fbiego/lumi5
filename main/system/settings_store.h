#pragma once

#include "esp_err.h"
#include "lvgl.h"

/* Call after lumia_init() with the LVGL port locked, before creating Home. */
esp_err_t settings_store_start(void);
void settings_store_bind_language(lv_obj_t *dropdown);
/* Call with the LVGL port locked before an orderly reboot or shutdown. */
esp_err_t settings_store_flush(void);
