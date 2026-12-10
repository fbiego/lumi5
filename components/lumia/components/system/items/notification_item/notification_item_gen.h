/**
 * @file notification_item_gen.h
 */

#ifndef LVGL_PRO_NOTIFICATION_ITEM_GEN_H
#define LVGL_PRO_NOTIFICATION_ITEM_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * notification_item_create(lv_obj_t * parent, const void * icon, const char * app, const char * title, const char * text, const char * time);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_NOTIFICATION_ITEM_GEN_H*/