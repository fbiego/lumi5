#include "puzzle_games.h"

#include <string.h>

enum { SMALL_SIDE = 4, LARGE_SIDE = 5, MAX_TILES = LARGE_SIDE * LARGE_SIDE, SOURCE = 0 };
enum { NORTH, EAST, SOUTH, WEST, DIRECTIONS };

typedef struct {
    lv_obj_t * button;
    uint8_t mask;
    bool lamp;
    bool powered;
} circuit_tile_t;

typedef struct {
    lumia_puzzle_view_t view;
    lumia_game_palette_t palette;
    circuit_tile_t tiles[MAX_TILES];
    unsigned side;
    unsigned lamps;
    unsigned turns;
    bool complete;
} circuit_t;

static const int8_t dx[] = {0, 1, 0, -1};
static const int8_t dy[] = {-1, 0, 1, 0};

static int neighbor(unsigned index, unsigned direction, int side)
{
    int x = (int)(index % side) + dx[direction];
    int y = (int)(index / side) + dy[direction];
    return x >= 0 && x < side && y >= 0 && y < side ? y * side + x : -1;
}

static unsigned opposite(unsigned direction)
{
    return (direction + 2) % DIRECTIONS;
}

static uint8_t rotate_mask(uint8_t mask)
{
    return ((mask << 1) | (mask >> 3)) & 0x0f;
}

static unsigned trace_power(circuit_t * game)
{
    unsigned count = game->side * game->side;
    for (unsigned i = 0; i < count; i++) game->tiles[i].powered = false;
    unsigned queue[MAX_TILES] = {SOURCE};
    unsigned end = 1;
    unsigned lit = 0;
    game->tiles[SOURCE].powered = true;
    for (unsigned i = 0; i < end; i++) {
        unsigned index = queue[i];
        const circuit_tile_t * tile = &game->tiles[index];
        lit += tile->lamp;
        for (unsigned direction = 0; direction < DIRECTIONS; direction++) {
            if (!(tile->mask & (1u << direction))) continue;
            int next = neighbor(index, direction, game->side);
            if (next < 0) continue;
            circuit_tile_t * adjacent = &game->tiles[next];
            if (adjacent->powered || !(adjacent->mask & (1u << opposite(direction)))) continue;
            adjacent->powered = true;
            queue[end++] = next;
        }
    }
    return lit;
}

static void generate_circuit(circuit_t * game)
{
    unsigned stack[MAX_TILES] = {SOURCE};
    bool visited[MAX_TILES] = {true};
    unsigned depth = 1;
    memset(game->tiles, 0, sizeof(game->tiles));

    /* Carve a connected circuit first, then scramble the tile orientations. */
    while (depth) {
        unsigned index = stack[depth - 1];
        unsigned choices[DIRECTIONS];
        unsigned count = 0;
        for (unsigned direction = 0; direction < DIRECTIONS; direction++) {
            int next = neighbor(index, direction, game->side);
            if (next >= 0 && !visited[next]) choices[count++] = direction;
        }
        if (!count) {
            depth--;
            continue;
        }
        unsigned direction = choices[lv_rand(0, count - 1)];
        unsigned next = neighbor(index, direction, game->side);
        game->tiles[index].mask |= 1u << direction;
        game->tiles[next].mask |= 1u << opposite(direction);
        visited[next] = true;
        stack[depth++] = next;
    }

    uint8_t source_mask = game->tiles[SOURCE].mask;
    game->lamps = 0;
    for (unsigned i = 0; i < game->side * game->side; i++) {
        circuit_tile_t * tile = &game->tiles[i];
        tile->lamp = i != SOURCE && (tile->mask & (tile->mask - 1)) == 0;
        game->lamps += tile->lamp;
        for (unsigned turns = lv_rand(0, 3); turns; turns--) tile->mask = rotate_mask(tile->mask);
    }
    if (trace_power(game) == game->lamps) {
        // Turning the corner source halfway points every connector off the board.
        game->tiles[SOURCE].mask = rotate_mask(rotate_mask(source_mask));
    }
}

static void draw_patch(lv_layer_t * layer, const lv_area_t * area, lv_color_t color)
{
    lv_draw_rect_dsc_t style;
    lv_draw_rect_dsc_init(&style);
    style.bg_color = color;
    style.bg_opa = LV_OPA_COVER;
    style.radius = 0;
    lv_draw_rect(layer, &style, area);
}

static void draw_circuit_tile(lv_event_t * event)
{
    circuit_t * game = lv_event_get_user_data(event);
    lv_obj_t * button = lv_event_get_current_target_obj(event);
    unsigned index = lv_obj_get_index(button);
    const circuit_tile_t * tile = &game->tiles[index];
    lv_area_t bounds;
    lv_obj_get_coords(button, &bounds);
    int32_t x = (bounds.x1 + bounds.x2) / 2;
    int32_t y = (bounds.y1 + bounds.y2) / 2;
    const lumia_game_palette_t * palette = &game->palette;
    lv_color_t wire_color = tile->powered ? palette->highlight : palette->border;
    const lv_area_t wires[] = {
        {x - 6, bounds.y1, x + 6, y},
        {x, y - 6, bounds.x2, y + 6},
        {x - 6, y, x + 6, bounds.y2},
        {bounds.x1, y - 6, x, y + 6},
    };
    lv_layer_t * layer = lv_event_get_layer(event);
    for (unsigned direction = 0; direction < DIRECTIONS; direction++) {
        if (tile->mask & (1u << direction)) draw_patch(layer, &wires[direction], wire_color);
    }

    int32_t half_side = index == SOURCE ? 21 : tile->lamp ? 18 : 8;
    lv_area_t node = {x - half_side, y - half_side, x + half_side, y + half_side};
    lv_color_t node_color = index == SOURCE ? palette->accent : wire_color;
    draw_patch(layer, &node, node_color);
    if (index == SOURCE) {
        lv_color_t symbol = lumia_game_contrast(node_color);
        lv_area_t horizontal = {x - 12, y - 3, x + 12, y + 3};
        lv_area_t vertical = {x - 3, y - 12, x + 3, y + 12};
        draw_patch(layer, &horizontal, symbol);
        draw_patch(layer, &vertical, symbol);
    } else if (tile->lamp) {
        lv_area_t center = {x - 9, y - 9, x + 9, y + 9};
        draw_patch(layer, &center, tile->powered ? lumia_game_contrast(node_color) : palette->surface);
    }
}

static void show_circuit(circuit_t * game)
{
    unsigned lit = trace_power(game);
    game->complete = lit == game->lamps;
    if (game->complete) {
        lv_label_set_text_fmt(game->view.status, "All lamps lit in %u turns", game->turns);
    } else {
        lv_label_set_text_fmt(game->view.status, "Lamps %u/%u    Turns %u", lit, game->lamps, game->turns);
    }
    lv_label_set_text(game->view.action_label,
                      game->complete ? "Next puzzle" : "New puzzle");
    for (unsigned i = 0; i < game->side * game->side; i++) {
        if (game->tiles[i].button) lv_obj_invalidate(game->tiles[i].button);
    }
}

static void rotate_tile(lv_event_t * event)
{
    circuit_t * game = lv_event_get_user_data(event);
    if (game->complete) return;
    unsigned index = lv_obj_get_index(lv_event_get_current_target_obj(event));
    game->tiles[index].mask = rotate_mask(game->tiles[index].mask);
    game->turns++;
    show_circuit(game);
}

static void style_circuit_tile(lv_obj_t * button, const lumia_game_palette_t * palette)
{
    lumia_game_fill(button, palette->surface);
    lv_obj_set_style_border_color(button, palette->border, LV_PART_MAIN);
    lv_obj_set_style_bg_color(button, lv_color_mix(palette->accent, palette->surface, 36), LV_STATE_PRESSED);
    lv_obj_invalidate(button);
}

static void circuit_theme_changed(lv_observer_t * observer, lv_subject_t * subject)
{
    (void)subject;
    circuit_t * game = lv_observer_get_user_data(observer);
    game->palette = lumia_game_palette();
    lumia_puzzle_apply_theme(&game->view, &game->palette);
    for (unsigned i = 0; i < lv_obj_get_child_count(game->view.board); i++) {
        style_circuit_tile(game->tiles[i].button, &game->palette);
    }
}

static void make_circuit_board(circuit_t * game)
{
    lv_obj_clean(game->view.board);
    game->turns = 0;
    game->complete = false;
    generate_circuit(game);
    lv_label_set_text(game->view.action_label, "New puzzle");
    lumia_puzzle_grid(game->view.board, game->side, game->side, 3);
    for (unsigned i = 0; i < game->side * game->side; i++) {
        lv_obj_t * button = lumia_puzzle_cell(game->view.board, i, game->side);
        if (!button) {
            lv_obj_clean(game->view.board);
            lv_label_set_text(game->view.status, "Could not create the board. Tap New puzzle to retry.");
            return;
        }
        game->tiles[i].button = button;
        style_circuit_tile(button, &game->palette);
        lv_obj_add_event_cb(button, draw_circuit_tile, LV_EVENT_DRAW_MAIN, game);
        lv_obj_add_event_cb(button, rotate_tile, LV_EVENT_CLICKED, game);
    }
    show_circuit(game);
}

static void new_circuit(lv_event_t * event)
{
    circuit_t * game = lv_event_get_user_data(event);
    if (game->complete) game->side = game->side == SMALL_SIDE ? LARGE_SIDE : SMALL_SIDE;
    make_circuit_board(game);
}

static void circuit_deleted(lv_event_t * event)
{
    lv_free(lv_event_get_user_data(event));
}

lv_obj_t * lumia_circuit_paths_create(void)
{
    circuit_t * game = lv_malloc_zeroed(sizeof(*game));
    if (!game) return NULL;
    lv_obj_t * screen = lumia_puzzle_create("Circuit Paths", "Rotate tiles to connect the + to every lamp.",
                                           "New puzzle", &game->view);
    if (!screen || !lv_obj_add_event_cb(screen, circuit_deleted, LV_EVENT_DELETE, game)) {
        if (screen) lv_obj_delete(screen);
        lv_free(game);
        return NULL;
    }
    game->side = SMALL_SIDE;
    lv_obj_add_event_cb(game->view.action, new_circuit, LV_EVENT_CLICKED, game);
    lumia_game_watch_theme(screen, circuit_theme_changed, game);
    make_circuit_board(game);
    return screen;
}
