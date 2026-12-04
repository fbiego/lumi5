#include "game_theme.h"

lumia_game_palette_t lumia_game_palette(void)
{
    bool dark = lv_subject_get_int(sb_system_theme) != 0;
    lumia_game_palette_t palette = {
        .background = lv_color_hex(dark ? 0x202020 : 0xf3f3f3),
        .surface = lv_color_hex(dark ? 0x2d2d2d : 0xffffff),
        .border = lv_color_hex(dark ? 0x555555 : 0xc4c4c4),
        .text = lv_color_hex(dark ? 0xffffff : 0x1a1a1a),
        .muted = lv_color_hex(dark ? 0xb8b8b8 : 0x595959),
        .accent = lv_subject_get_color(sb_system_theme_color),
    };
    int32_t contrast = LV_ABS((int32_t)lv_color_luminance(palette.accent) - lv_color_luminance(palette.surface));
    palette.highlight = contrast >= 120 ? palette.accent : lv_color_mix(palette.text, palette.accent, 153);
    return palette;
}

lv_color_t lumia_game_contrast(lv_color_t background)
{
    return lv_color_luminance(background) >= 145 ? lv_color_black() : lv_color_white();
}

void lumia_game_fill(lv_obj_t * obj, lv_color_t color)
{
    lv_obj_set_style_bg_color(obj, color, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN);
}

void lumia_game_button(lv_obj_t * button, lv_obj_t * label, const lumia_game_palette_t * palette)
{
    lumia_game_fill(button, palette->accent);
    lv_obj_set_style_bg_color(button, lv_color_mix(palette->background, palette->accent, 32), LV_STATE_PRESSED);
    lv_obj_set_style_radius(button, 0, LV_STATE_PRESSED);
    lv_obj_set_style_text_color(label, lumia_game_contrast(palette->accent), LV_PART_MAIN);
}

void lumia_game_watch_theme(lv_obj_t * screen, lv_observer_cb_t callback, void * data)
{
    lv_subject_add_observer_obj(sb_system_theme, callback, screen, data);
    lv_subject_add_observer_obj(sb_system_theme_color, callback, screen, data);
}
