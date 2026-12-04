#pragma once

#include <stddef.h>

#include "esp_err.h"

enum {
    TAB5_CLOCK_UTC_OFFSET_INDEX = 14,
    TAB5_CLOCK_OFFSET_COUNT = 38,
};

/* Call after restoring preferences, with the LVGL port locked. */
esp_err_t tab5_clock_start(void);
void tab5_clock_request_sync(void);
void tab5_clock_format_offset(unsigned offset, char *text, size_t size);
