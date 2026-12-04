/**
 * @file wp_dialog_clock_city_gen.h
 */

#ifndef LVGL_PRO_WP_DIALOG_CLOCK_CITY_GEN_H
#define LVGL_PRO_WP_DIALOG_CLOCK_CITY_GEN_H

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

lv_obj_t * wp_dialog_clock_city_create(lv_obj_t * parent, const char * title, const char * text, const char * confirm_text, const char * cancel_text);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_WP_DIALOG_CLOCK_CITY_GEN_H*/