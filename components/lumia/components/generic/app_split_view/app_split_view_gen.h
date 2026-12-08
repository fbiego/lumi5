/**
 * @file app_split_view_gen.h
 */

#ifndef LVGL_PRO_APP_SPLIT_VIEW_GEN_H
#define LVGL_PRO_APP_SPLIT_VIEW_GEN_H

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

lv_obj_t * app_split_view_create(lv_obj_t * parent, int32_t detail_open);
/**
 * Set the `detail_open` property of a app_split_view, and notify everything bound to it.
 * @param obj       pointer to a app_split_view, or to any widget inside one
 * @param detail_open  the new value
 */
void app_split_view_set_detail_open(lv_obj_t * obj, int32_t detail_open);

/**
 * Get the current `detail_open` property of a app_split_view.
 * @param obj       pointer to a app_split_view, or to any widget inside one
 * @return          the current value, or 0 if `obj` is not in a app_split_view
 */
int32_t app_split_view_get_detail_open(lv_obj_t * obj);
lv_obj_t * app_split_view_get_app_main(lv_obj_t *parent);
lv_obj_t * app_split_view_get_app_detail(lv_obj_t *parent);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_APP_SPLIT_VIEW_GEN_H*/