/**
 * @file screen_camera_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_camera_gen.h"
#include "../../../lumia.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_camera_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_camera_cont;
    static lv_style_t style_camera_cont_land;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_camera_cont);
        lv_style_init(&style_camera_cont_land);

        lv_style_set_width(&style_camera_cont, 720);
        lv_style_set_height(&style_camera_cont, 1080);
        lv_style_set_bg_color(&style_camera_cont, lv_color_hex(0x161616));
        lv_style_set_bg_opa(&style_camera_cont, 255);
        lv_style_set_pad_all(&style_camera_cont, 36);
        lv_style_set_text_font(&style_camera_cont, font_inter_36);
        lv_style_set_align(&style_camera_cont, LV_ALIGN_CENTER);
        lv_style_set_width(&style_camera_cont_land, 1080);
        lv_style_set_height(&style_camera_cont_land, 720);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_camera_#");
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_bind_style(lv_obj_0, &style_base_light, 0, &sb_system_theme, 0);
        lv_obj_bind_style(lv_obj_0, &style_base_dark, 0, &sb_system_theme, 1);
        lv_obj_t * camera_view = container_create(lv_obj_0);
        lv_obj_set_name(camera_view, "camera_view");
        lv_obj_set_flag(camera_view, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(camera_view, &style_camera_cont, 0);
        lv_obj_bind_style(camera_view, &style_camera_cont_land, 0, &sb_system_orientation, 1);
        lv_obj_t * a1_image_0 = a1_image_create(camera_view);
        lv_image_set_src(a1_image_0, icon_camera);
        lv_obj_set_align(a1_image_0, LV_ALIGN_CENTER);

        lv_obj_t * lv_label_0 = lv_label_create(camera_view);
        lv_label_set_text(lv_label_0, "Preview unavailable");
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_LEFT);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

