#pragma once

#include <stdbool.h>
#include "esp_err.h"

void tab5_nearby_chat_init(void);
bool tab5_nearby_chat_requested(void);

/* These run on the Wi-Fi worker, which owns ESP-Hosted and the Wi-Fi radio. */
bool tab5_nearby_chat_start(bool connected);
void tab5_nearby_chat_stop(void);
bool tab5_nearby_chat_poll(void);
void tab5_nearby_chat_radio_failed(esp_err_t reason);
void tab5_nearby_chat_wait_for_wifi(void);
void tab5_nearby_chat_channel_mismatch(unsigned channel);
