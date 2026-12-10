/**
 * @file lumia.c
 */

/*********************
 *      INCLUDES
 *********************/
 
#include "lumia.h"
#include "custom/status_overlay/status_overlay.h"
#include "custom/wallpaper/wallpaper.h"


/*********************
 *      DEFINES
 *********************/


/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void theme_color_subject_observer_cb(lv_observer_t * observer, lv_subject_t * subject);
static void navfollow_subject_observer_cb(lv_observer_t * observer, lv_subject_t * subject);

static void lockscreen_observer_cb(lv_observer_t * observer, lv_subject_t * subject);
static void expand_checker_observer_cb(lv_observer_t * observer, lv_subject_t * subject);

static void screen_res_cb(lv_event_t *e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lumia_init(const char * asset_path)
{
    LV_LOG("Initializing custom C code using LVGL v%d.%d.%d", LVGL_VERSION_MAJOR, LVGL_VERSION_MINOR, LVGL_VERSION_PATCH);

    lumia_init_gen(asset_path);

    lumia_subject_set_notification_count(0);
    lumia_subjects_init();
#ifndef LV_EDITOR_PREVIEW
    lumia_status_overlay_init();
#endif
    lv_subject_add_observer(sb_system_theme_color, theme_color_subject_observer_cb, NULL);
    lv_subject_add_observer(sb_system_theme, navfollow_subject_observer_cb, NULL);
    lv_subject_add_observer(sb_navbar_follow_theme, navfollow_subject_observer_cb, NULL);

    lumia_wallpaper_init();

    lv_subject_add_observer(sb_system_orientation, expand_checker_observer_cb, NULL);
    lv_subject_add_observer(sb_navbar_visible, expand_checker_observer_cb, NULL);
    lv_subject_add_observer(sb_status_view_visible, expand_checker_observer_cb, NULL);
    lv_subject_add_observer(sb_lockscreen_visible, lockscreen_observer_cb, NULL);

#if defined(LV_EDITOR_PREVIEW)
    lv_display_t *disp = lv_display_get_default();
    if (disp) {
        lv_display_add_event_cb(disp, screen_res_cb, LV_EVENT_RESOLUTION_CHANGED, NULL);
        lv_display_send_event(disp, LV_EVENT_RESOLUTION_CHANGED, NULL);
    }
#endif
}

void theme_color_event_cb(lv_event_t * e)
{
    lv_obj_t * swatch = lv_event_get_current_target_obj(e);
    lumia_subject_set_system_theme_color(lv_obj_get_style_bg_color(swatch, LV_PART_MAIN));
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void theme_color_subject_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    int32_t follow = lumia_subject_get_navbar_follow_theme();

    if (follow) {
        lumia_subject_set_navbar_theme_color(lumia_subject_get_system_theme_color());
    }
}

static void navfollow_subject_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    int32_t follow = lumia_subject_get_navbar_follow_theme();

    if (follow) {
        lumia_subject_set_navbar_theme_color(lumia_subject_get_system_theme_color());
    } else {
        lumia_subject_set_navbar_theme_color(lumia_subject_get_system_theme() ? lv_color_hex(0x000000) : lv_color_hex(0x8c8c8c));
    }
}

static void expand_checker_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    lumia_subject_set_system_pad_right(lumia_subject_get_system_orientation() && lumia_subject_get_navbar_visible() && !lumia_subject_get_status_view_visible());

    lumia_subject_set_system_pad_bottom(!lumia_subject_get_system_orientation() && lumia_subject_get_navbar_visible() && !lumia_subject_get_status_view_visible());

    lumia_subject_set_home_tile_expand(lumia_subject_get_system_orientation() && !lumia_subject_get_navbar_visible());
}

static void lockscreen_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    if (lumia_subject_get_lockscreen_visible()) {
        lumia_subject_set_system_pad_right(0);
        lumia_subject_set_system_pad_bottom(0);
    } else {
        lumia_subject_set_system_pad_right(lumia_subject_get_system_orientation() && lumia_subject_get_navbar_visible() && !lumia_subject_get_status_view_visible());

        lumia_subject_set_system_pad_bottom(!lumia_subject_get_system_orientation() && lumia_subject_get_navbar_visible() && !lumia_subject_get_status_view_visible());
    }
}

static void screen_res_cb(lv_event_t *e)
{
    lv_display_t * disp = lv_event_get_target(e);
    int32_t w = lv_display_get_original_horizontal_resolution(disp);
    int32_t h = lv_display_get_original_vertical_resolution(disp);

    lumia_subject_set_system_orientation(w == 1280 && h == 720);
}
