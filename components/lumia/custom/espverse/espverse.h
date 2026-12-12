#ifndef LUMIA_ESPVERSE_H
#define LUMIA_ESPVERSE_H

#include "../../lumia.h"

enum { LUMIA_ESPVERSE_PAGE_SIZE = 25 };

typedef enum {
    LUMIA_ESPVERSE_OVERVIEW,
    LUMIA_ESPVERSE_PROJECTS,
    LUMIA_ESPVERSE_BOARDS,
    LUMIA_ESPVERSE_MANUFACTURERS,
} lumia_espverse_request_t;

typedef struct {
    char name[128];
    char description[320];
    uint32_t count;
} lumia_espverse_item_t;

typedef struct {
    uint32_t projects;
    uint32_t flashes;
    uint32_t boards;
    uint32_t manufacturers;
    lumia_espverse_item_t * items;
    uint32_t item_count;
    bool has_more;
} lumia_espverse_result_t;

/* Submit asynchronously. Complete under the LVGL lock. The caller owns the result. */
void lumia_espverse_set_provider(bool (*submit)(lumia_espverse_request_t request,
                                               uint32_t offset, uint32_t ticket));
void lumia_espverse_complete(uint32_t ticket, const lumia_espverse_result_t * result);
lv_obj_t * lumia_espverse_create(void);
bool lumia_espverse_close_detail(lv_obj_t * screen);

#endif
