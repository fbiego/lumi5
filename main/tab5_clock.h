#pragma once

#include "esp_err.h"

/* Call after restoring preferences, with the LVGL port locked. */
esp_err_t tab5_clock_start(void);
