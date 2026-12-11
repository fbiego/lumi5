#pragma once

#include <stdbool.h>

/* Called from the LVGL task or with the display locked. */
void tab5_update_init(void);
void tab5_update_check(void);
void tab5_update_check_c6(bool from_card);
void tab5_update_install(void);
bool tab5_update_installing(void);
