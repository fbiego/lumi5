#pragma once

#include "esp_err.h"

/* Call after settings storage has initialized NVS, with the LVGL port locked. */
esp_err_t tab5_screen_lock_start(void);
