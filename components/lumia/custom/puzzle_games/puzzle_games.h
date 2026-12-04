#ifndef LUMIA_PUZZLE_GAMES_H
#define LUMIA_PUZZLE_GAMES_H

#include "../game_theme/game_theme.h"

typedef struct {
    lv_obj_t * screen;
    lv_obj_t * title;
    lv_obj_t * instructions;
    lv_obj_t * board;
    lv_obj_t * status;
    lv_obj_t * action;
    lv_obj_t * action_label;
} lumia_puzzle_view_t;

lv_obj_t * lumia_puzzle_create(const char * title, const char * instructions,
                              const char * action, lumia_puzzle_view_t * view);
void lumia_puzzle_apply_theme(lumia_puzzle_view_t * view, const lumia_game_palette_t * palette);
void lumia_puzzle_grid(lv_obj_t * board, unsigned columns, unsigned rows, int32_t gap);
lv_obj_t * lumia_puzzle_cell(lv_obj_t * board, unsigned index, unsigned columns);

lv_obj_t * lumia_memory_cards_create(void);
lv_obj_t * lumia_circuit_paths_create(void);

#endif
