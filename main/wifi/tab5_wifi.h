#pragma once

#include <stdbool.h>
#include "esp_err.h"
#include "lvgl.h"

enum { WIFI_NAME_SIZE = 33, WIFI_PASSWORD_SIZE = 65, WIFI_SCAN_LIMIT = 24 };

typedef struct {
    char name[WIFI_NAME_SIZE];
    bool open;
} tab5_wifi_network_t;

esp_err_t tab5_wifi_start(void);
bool tab5_wifi_scan(void);
bool tab5_wifi_select(const tab5_wifi_network_t *network);
bool tab5_wifi_connect_password(const tab5_wifi_network_t *network, const char *password);
/* Call outside the LVGL lock. The Wi-Fi worker serializes the SDIO operation. */
esp_err_t tab5_wifi_c6_call(esp_err_t (*run)(void *), void *arg, bool exclusive);
