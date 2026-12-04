/**
 * @file wd_keyboard_private_gen.h
 *
 */

#ifndef LVGL_PRO_WD_KEYBOARD_PRIVATE_GEN_H
#define LVGL_PRO_WD_KEYBOARD_PRIVATE_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl_private.h"
#else
    #include "lvgl_private/lvgl_private.h"
#endif
#include "wd_keyboard.h"

/*********************
 *      DEFINES
 *********************/

#ifndef WD_KEYBOARD_USER_DATA
#define WD_KEYBOARD_USER_DATA
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_keyboard_t obj;  /* Base widget to extend */
    WD_KEYBOARD_USER_DATA
} wd_keyboard_t;

extern const lv_obj_class_t wd_keyboard_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if defined(LV_USE_XML) && LV_USE_XML
    void wd_keyboard_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_WD_KEYBOARD_PRIVATE_GEN_H*/