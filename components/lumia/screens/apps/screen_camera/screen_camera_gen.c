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

static lv_style_t * screen_camera_style_base_light_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_camera_style_base_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_camera_style_camera_cont_land_ref; /* set in create(), read by a binding callback */
static void screen_camera_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_camera_lv_obj_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void screen_camera_camera_view_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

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
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_base_light, 0);
        screen_camera_style_base_light_ref = &style_base_light;
        lv_subject_add_observer_obj(sb_system_theme, screen_camera_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_add_style(lv_obj_0, &style_base_dark, 0);
        screen_camera_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, screen_camera_lv_obj_0_style_enabled_cb_2, lv_obj_0, NULL);
        lv_obj_t * camera_view = container_create(lv_obj_0);
        lv_obj_set_name(camera_view, "camera_view");
        lv_obj_set_scrollable(camera_view, false);
        lv_obj_add_style(camera_view, &style_camera_cont, 0);
        lv_obj_add_style(camera_view, &style_camera_cont_land, 0);
        screen_camera_style_camera_cont_land_ref = &style_camera_cont_land;
        lv_subject_add_observer_obj(sb_system_orientation, screen_camera_camera_view_style_enabled_cb, camera_view, NULL);
        lv_obj_t * a1_image_0 = a1_image_create(camera_view);
        lv_image_set_src(a1_image_0, icon_camera);
        lv_obj_set_align(a1_image_0, LV_ALIGN_CENTER);

        lv_obj_t * lv_label_0 = lv_label_create(camera_view);
        lv_label_set_translation_tag(lv_label_0, "preview_unavailable");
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

static void screen_camera_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_camera_style_base_light_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void screen_camera_lv_obj_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_camera_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

static void screen_camera_camera_view_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_camera_style_camera_cont_land_ref, 0, lv_subject_get_int(sb_system_orientation) == 1);
}

