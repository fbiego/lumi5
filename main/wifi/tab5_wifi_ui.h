#pragma once

#include "tab5_wifi.h"

void tab5_wifi_ui_attach(lv_obj_t *list);
void tab5_wifi_ui_status(const char *status);
void tab5_wifi_ui_results(const tab5_wifi_network_t *networks, unsigned count);
void tab5_wifi_ui_password(const tab5_wifi_network_t *network);
