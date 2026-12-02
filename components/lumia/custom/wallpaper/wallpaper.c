#include "wallpaper.h"

typedef struct {
    int32_t id;
    const void * const * preview;
    const void * const * portrait;
    const void * const * landscape;
} wallpaper_t;

/* IDs are stored in NVS. Keep them stable when reordering or removing options. */
static const wallpaper_t wallpapers[] = {
    {1, &img_lvgl_preview, &img_lvgl_portrait, &img_lvgl_landscape},
    {2, &img_windows_10_dark_preview, &img_windows_10_dark_portrait, &img_windows_10_dark_landscape},
    {3, &img_night_camp_preview, &img_night_camp_portrait, &img_night_camp_landscape},
    {4, &img_backpack_preview, &img_backpack_portrait, &img_backpack_landscape},
    {5, &img_islands_preview, &img_islands_portrait, &img_islands_landscape},
};

static const void * wallpaper_image(const wallpaper_t * wallpaper, bool landscape)
{
    return landscape ? *wallpaper->landscape : *wallpaper->portrait;
}

static const wallpaper_t * wallpaper_for_image(const void * current)
{
    for (unsigned i = 0; current && i < sizeof(wallpapers) / sizeof(wallpapers[0]); i++) {
        const wallpaper_t * wallpaper = &wallpapers[i];
        if (current == *wallpaper->portrait || current == *wallpaper->landscape) return wallpaper;
    }
    return NULL;
}

static lumia_wallpaper_pair_t wallpaper_pair_for(const void * current)
{
    const wallpaper_t * wallpaper = wallpaper_for_image(current);
    return wallpaper ? (lumia_wallpaper_pair_t){*wallpaper->portrait, *wallpaper->landscape}
                     : (lumia_wallpaper_pair_t){0};
}

int32_t lumia_wallpaper_get_id(lv_subject_t * subject)
{
    const void * image = lv_subject_get_pointer(subject);
    if (!image) return 0;
    const wallpaper_t * wallpaper = wallpaper_for_image(image);
    return wallpaper ? wallpaper->id : -1;
}

void lumia_wallpaper_set_id(lv_subject_t * subject, int32_t id)
{
    if (id == 0) {
        lv_subject_set_pointer(subject, NULL);
        return;
    }

    for (unsigned i = 0; i < sizeof(wallpapers) / sizeof(wallpapers[0]); i++) {
        const wallpaper_t * wallpaper = &wallpapers[i];
        if (id == wallpaper->id) {
            bool landscape = lumia_subject_get_system_orientation() != 0;
            lv_subject_set_pointer(subject, (void *)wallpaper_image(wallpaper, landscape));
            return;
        }
    }
}

lumia_wallpaper_pair_t lumia_get_homescreen_wallpaper_pair(void)
{
    return wallpaper_pair_for(lv_subject_get_pointer(&sb_homescreen_wallpaper));
}

lumia_wallpaper_pair_t lumia_get_lockscreen_wallpaper_pair(void)
{
    return wallpaper_pair_for(lv_subject_get_pointer(&sb_lockscreen_wallpaper));
}

static void wallpaper_update_orientation(lv_subject_t * wallpaper_subject, bool landscape)
{
    lumia_wallpaper_pair_t pair = wallpaper_pair_for(lv_subject_get_pointer(wallpaper_subject));
    const lv_image_dsc_t * image = landscape ? pair.landscape : pair.portrait;
    if (image) lv_subject_set_pointer(wallpaper_subject, (void *)image);
}

static void wallpaper_orientation_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    (void)observer;
    bool landscape = lv_subject_get_int(subject) != 0;
    wallpaper_update_orientation(&sb_homescreen_wallpaper, landscape);
    wallpaper_update_orientation(&sb_lockscreen_wallpaper, landscape);
}

static const void * wallpaper_option_preview(lv_obj_t * option)
{
    return lv_obj_check_type(option, &lv_image_class) ? lv_image_get_src(option) : NULL;
}

static const wallpaper_t * wallpaper_for_preview(const void * preview)
{
    for (unsigned i = 0; i < sizeof(wallpapers) / sizeof(wallpapers[0]); i++) {
        if (preview == *wallpapers[i].preview) return &wallpapers[i];
    }
    return NULL;
}

static void wallpaper_option_cb(lv_event_t * e)
{
    lv_subject_t * subject = lv_event_get_user_data(e);
    const void * preview = wallpaper_option_preview(lv_event_get_current_target_obj(e));
    if (!preview) {
        lv_subject_set_pointer(subject, NULL);
        return;
    }

    const wallpaper_t * wallpaper = wallpaper_for_preview(preview);
    if (wallpaper) {
        bool landscape = lumia_subject_get_system_orientation() != 0;
        lv_subject_set_pointer(subject, (void *)wallpaper_image(wallpaper, landscape));
    }
}

static void wallpaper_selector_sync(lv_observer_t * observer, lv_subject_t * subject)
{
    lv_obj_t * selector = lv_observer_get_target_obj(observer);
    const void * selected = lv_subject_get_pointer(subject);
    for (uint32_t i = 0; i < lv_obj_get_child_count(selector); i++) {
        lv_obj_t * option = lv_obj_get_child(selector, i);
        const void * preview = wallpaper_option_preview(option);
        bool checked = !preview && !selected;
        if (preview && selected) {
            const wallpaper_t * wallpaper = wallpaper_for_preview(preview);
            checked = wallpaper && (selected == *wallpaper->portrait || selected == *wallpaper->landscape);
        }
        lv_obj_set_state(option, LV_STATE_CHECKED, checked);
    }
}

void lumia_wallpaper_init(void)
{
    lv_subject_add_observer(&sb_system_orientation, wallpaper_orientation_cb, NULL);
}

static void wallpaper_selector_bind(lv_obj_t * selector, lv_subject_t * subject)
{
    if (!selector) return;

    for (uint32_t i = 0; i < lv_obj_get_child_count(selector); i++) {
        lv_obj_t * option = lv_obj_get_child(selector, i);
        lv_obj_add_event_cb(option, wallpaper_option_cb, LV_EVENT_CLICKED, subject);
    }
    lv_subject_add_observer_obj(subject, wallpaper_selector_sync, selector, NULL);
}

void lumia_wallpaper_bind_selectors(lv_obj_t * personalization)
{
    wallpaper_selector_bind(lv_obj_get_child_by_name(personalization, "homescreen_bg_selector"),
                            &sb_homescreen_wallpaper);
    wallpaper_selector_bind(lv_obj_get_child_by_name(personalization, "lockscreen_bg_selector"),
                            &sb_lockscreen_wallpaper);
}
