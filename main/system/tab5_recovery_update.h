#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"
#include "esp_partition.h"
#include "tab5_update.h"

const esp_partition_t *tab5_recovery_partition(void);
bool tab5_recovery_image_valid(const esp_partition_t *partition);
esp_err_t tab5_recovery_write_image(const esp_partition_t *partition, const uint8_t *image,
                                   size_t size, uint32_t build, tab5_update_progress_cb_t progress);
