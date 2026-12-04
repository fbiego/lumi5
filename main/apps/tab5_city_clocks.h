#pragma once

#include "esp_err.h"

/* Call after settings storage has initialized NVS, with the LVGL port locked. */
esp_err_t tab5_city_clocks_start(void);
