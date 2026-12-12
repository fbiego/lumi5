#pragma once

#include <stdbool.h>
#include <stddef.h>

typedef void (*tab5_update_progress_cb_t)(size_t completed, size_t total);

/* Called from the LVGL task or with the display locked. */
void tab5_update_init(void);
void tab5_update_check(void);
void tab5_update_install(void);
bool tab5_update_installing(void);
