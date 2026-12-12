#ifndef TAB5_HTTP_JSON_H
#define TAB5_HTTP_JSON_H

#include "cJSON.h"

/* Read a complete HTTPS JSON response into a bounded buffer. Caller deletes the result. */
cJSON *tab5_http_get_json(const char *url, int capacity, int timeout_ms);

#endif
