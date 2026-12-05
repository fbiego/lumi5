#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"

esp_err_t tab5_sounds_start(void);
void tab5_sounds_play_boot(void);

/* Call from the playback task. A successful open must be paired with close. */
bool tab5_media_open(uint32_t rate, uint8_t channels);
bool tab5_media_write(void *pcm, size_t size, int volume);
void tab5_media_close(void);
