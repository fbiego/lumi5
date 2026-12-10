/**
 * @file lumia.h
 */

#ifndef LVGL_PRO_LUMIA_H
#define LVGL_PRO_LUMIA_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      DEFINES
 *********************/

/* Target(s) select at startup: one or more LUMIA_TARGET_* values OR-ed together. */
#ifndef LUMIA_COMPILE_TARGET
#define LUMIA_COMPILE_TARGET LUMIA_TARGET_ALL
#endif

/*********************
 *      INCLUDES
 *********************/

#include "lumia_gen.h"
#include "custom/notifications/notifications.h"
#include "custom/subjects/subjects.h"

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    const lv_image_dsc_t * portrait;
    const lv_image_dsc_t * landscape;
} lumia_wallpaper_pair_t;

/**********************
 * GLOBAL VARIABLES
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Initialize the component library
 */
void lumia_init(const char * asset_path);

/**
 * Get the selected Home wallpaper's descriptors in both orientations.
 * Both fields are NULL for None or an unrecognized wallpaper.
 * Call after lumia_init() from the LVGL thread or while holding its lock.
 */
lumia_wallpaper_pair_t lumia_get_homescreen_wallpaper_pair(void);

/**
 * Get the selected Lock Screen wallpaper's descriptors in both orientations.
 * Both fields are NULL for None or an unrecognized wallpaper.
 * Call after lumia_init() from the LVGL thread or while holding its lock.
 */
lumia_wallpaper_pair_t lumia_get_lockscreen_wallpaper_pair(void);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_LUMIA_H*/
