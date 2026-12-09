#ifndef LUMIA_M5BURNER_H
#define LUMIA_M5BURNER_H

#include "../../lumia.h"

enum {
    LUMIA_M5BURNER_PAGE_SIZE = 20,
    LUMIA_M5BURNER_TRENDING_SIZE = 10,
    LUMIA_M5BURNER_PROJECT_SIZE = 10,
};

typedef enum {
    LUMIA_M5BURNER_FIRMWARE_TOTAL,
    LUMIA_M5BURNER_DEVELOPER_TOTAL,
    LUMIA_M5BURNER_DEVELOPERS,
    LUMIA_M5BURNER_TRENDING,
    LUMIA_M5BURNER_PROJECTS,
    LUMIA_M5BURNER_FBIEGO_PROJECTS,
    LUMIA_M5BURNER_REQUEST_COUNT,
} lumia_m5burner_request_t;

static inline bool lumia_m5burner_is_project_request(lumia_m5burner_request_t request)
{
    return request == LUMIA_M5BURNER_PROJECTS || request == LUMIA_M5BURNER_FBIEGO_PROJECTS;
}

typedef enum {
    LUMIA_M5BURNER_SORT_DEFAULT,
    LUMIA_M5BURNER_SORT_LIKES,
    LUMIA_M5BURNER_SORT_DOWNLOADS,
} lumia_m5burner_sort_t;

typedef struct {
    char nickname[97];
    char website[193];
    int32_t firmware;
    int32_t likes;
    int32_t downloads;
} lumia_m5burner_developer_t;

typedef struct {
    char firmware[129];
    char developer[97];
} lumia_m5burner_trending_t;

typedef struct {
    char firmware[129];
    char description[321];
    char categories[257];
    char developer[97];
    char version[49];
    int32_t downloads;
    int32_t likes;
    int32_t comments;
} lumia_m5burner_project_t;

typedef struct {
    int32_t total;
    uint32_t count;
    const void * rows; /* The row type follows the request. */
} lumia_m5burner_result_t;

/* Submit without blocking LVGL. Complete on the LVGL thread or under its lock.
 * A NULL result signals failure. Result storage remains owned by the caller. */
void lumia_m5burner_set_provider(bool (*submit)(lumia_m5burner_request_t request,
                                                lumia_m5burner_sort_t sort, uint32_t ticket));
void lumia_m5burner_complete(uint32_t ticket, const lumia_m5burner_result_t * result);
lv_obj_t * lumia_m5burner_create(void);
bool lumia_m5burner_close_detail(lv_obj_t * screen);

#endif
