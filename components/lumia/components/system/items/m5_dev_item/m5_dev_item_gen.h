/**
 * @file m5_dev_item_gen.h
 */

#ifndef LVGL_PRO_M5_DEV_ITEM_GEN_H
#define LVGL_PRO_M5_DEV_ITEM_GEN_H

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

lv_obj_t * m5_dev_item_create(lv_obj_t * parent, int32_t ranking, int32_t firmware, int32_t likes, int32_t downloads, const char * nickname, const char * website);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_M5_DEV_ITEM_GEN_H*/