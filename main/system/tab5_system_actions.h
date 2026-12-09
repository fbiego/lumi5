#pragma once

#include <stdbool.h>

void tab5_system_action_request(bool shutdown);
void tab5_system_recovery_request(void);
bool tab5_system_action_pending(void);
