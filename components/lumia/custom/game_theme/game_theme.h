#ifndef LUMIA_GAME_THEME_H
#define LUMIA_GAME_THEME_H

#include "../../lumia.h"

typedef struct {
    lv_color_t background;
    lv_color_t surface;
    lv_color_t border;
    lv_color_t text;
    lv_color_t muted;
    lv_color_t accent;
    lv_color_t highlight;
} lumia_game_palette_t;

lumia_game_palette_t lumia_game_palette(void);
lv_color_t lumia_game_contrast(lv_color_t background);
void lumia_game_fill(lv_obj_t * obj, lv_color_t color);
void lumia_game_button(lv_obj_t * button, lv_obj_t * label, const lumia_game_palette_t * palette);
void lumia_game_watch_theme(lv_obj_t * screen, lv_observer_cb_t callback, void * data);

#endif
