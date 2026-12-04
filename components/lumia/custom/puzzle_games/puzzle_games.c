#include "puzzle_games.h"

static lv_obj_t * make_label(lv_obj_t * parent, const char * text, const lv_font_t * font)
{
    lv_obj_t * label = lv_label_create(parent);
    lv_label_set_text(label, text);
    lv_obj_set_width(label, lv_pct(100));
    lv_obj_set_style_text_font(label, font, LV_PART_MAIN);
    return label;
}

lv_obj_t * lumia_puzzle_create(const char * title, const char * instructions,
                              const char * action, lumia_puzzle_view_t * view)
{
    lv_obj_t * screen = lv_obj_create(NULL);
    if (!screen) return NULL;
    lv_obj_set_scrollable(screen, false);
    view->screen = screen;
    lv_obj_set_layout(screen, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_top(screen, 84, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(screen, 114, LV_PART_MAIN);
    lv_obj_set_style_pad_hor(screen, 24, LV_PART_MAIN);
    lv_obj_set_style_pad_row(screen, 16, LV_PART_MAIN);
    view->title = make_label(screen, title, font_inter_42);
    view->instructions = make_label(screen, instructions, font_inter_24);
    view->status = make_label(screen, "", font_inter_24);
    view->board = container_create(screen);
    lv_obj_set_width(view->board, lv_pct(100));
    lv_obj_set_flex_grow(view->board, 1);
    lv_obj_set_scrollable(view->board, false);
    view->action = wp_button_create(screen, action, "none");
    lv_obj_set_width(view->action, lv_pct(100));
    lv_obj_set_height(view->action, 72);
    view->action_label = lv_obj_get_child_by_type(view->action, 0, &lv_label_class);
    return screen;
}

void lumia_puzzle_apply_theme(lumia_puzzle_view_t * view, const lumia_game_palette_t * palette)
{
    lumia_game_fill(view->screen, palette->background);
    lv_obj_set_style_text_color(view->title, palette->text, LV_PART_MAIN);
    lv_obj_set_style_text_color(view->instructions, palette->muted, LV_PART_MAIN);
    lv_obj_set_style_text_color(view->status, palette->highlight, LV_PART_MAIN);
    lumia_game_button(view->action, view->action_label, palette);
}

void lumia_puzzle_grid(lv_obj_t * board, unsigned columns, unsigned rows, int32_t gap)
{
    static const int32_t tracks[][6] = {
        {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST},
        {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST},
        {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST},
    };
    lv_obj_set_grid_dsc_array(board, tracks[columns - 3], tracks[rows - 3]);
    lv_obj_set_style_pad_column(board, gap, LV_PART_MAIN);
    lv_obj_set_style_pad_row(board, gap, LV_PART_MAIN);
}

lv_obj_t * lumia_puzzle_cell(lv_obj_t * board, unsigned index, unsigned columns)
{
    lv_obj_t * cell = lv_button_create(board);
    if (!cell) return NULL;
    lv_obj_remove_style_all(cell);
    lv_obj_set_scrollable(cell, false);
    lv_obj_set_grid_cell(cell, LV_GRID_ALIGN_STRETCH, index % columns, 1,
                        LV_GRID_ALIGN_STRETCH, index / columns, 1);
    lv_obj_set_style_bg_opa(cell, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(cell, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(cell, 1, LV_PART_MAIN);
    return cell;
}
