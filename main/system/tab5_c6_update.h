#pragma once

#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"

#define TAB5_C6_IMAGE_CAPACITY (1920 * 1024)

esp_err_t tab5_c6_installed_build(uint32_t *build);
esp_err_t tab5_c6_install(uint8_t *image, size_t size, uint32_t build);
