#ifndef LUMIA_STATUS_OVERLAY_H
#define LUMIA_STATUS_OVERLAY_H

#include <stdbool.h>

void lumia_status_overlay_init(void);
void lumia_status_overlay_close(void);
bool lumia_status_overlay_lock(bool animated, void (*ready)(void));

#endif
