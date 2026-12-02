#pragma once

#include <stdbool.h>

#include "esp_err.h"

esp_err_t tab5_battery_start(bool charger_enabled);

/* Read under the LVGL port lock. USB-only power is inferred from battery current. */
bool tab5_battery_has_external_power(void);
