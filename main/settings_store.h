#pragma once

#include "esp_err.h"

/* Call after lumia_init() with the LVGL port locked, before creating Home. */
esp_err_t settings_store_start(void);
