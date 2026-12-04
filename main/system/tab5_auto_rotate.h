#ifndef TAB5_AUTO_ROTATE_H
#define TAB5_AUTO_ROTATE_H

#include "esp_err.h"

/* Call with the display lock held after the UI subjects are initialized. */
esp_err_t tab5_auto_rotate_start(void);

#endif
