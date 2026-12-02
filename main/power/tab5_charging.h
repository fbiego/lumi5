#pragma once

#include <stdbool.h>

#include "esp_err.h"

esp_err_t tab5_charging_enable(void);
bool tab5_charging_is_active(void);
esp_err_t tab5_request_poweroff(void);
