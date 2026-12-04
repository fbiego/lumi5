#include "falling_keys.h"
#include "../game_theme/game_theme.h"

enum {
    LANE_COUNT = 4,
    TILE_COUNT = 8,
    TIMER_MS = 33,
    TILE_HEIGHT = 300,
    TILE_SPACING = TILE_HEIGHT + 40,
    START_SPEED = 240,
    SPEED_PER_POINT = 5,
    SPEED_RAMP_POINTS = 50,
    HIT_LINE_PERCENT = 76,
    HIT_TOLERANCE = 34,
    PIXEL_SCALE = 1000,
};

typedef enum { READY, PLAYING, PAUSED, FINISHED } game_state_t;

typedef struct {
    lv_obj_t * obj;
    int32_t y_scaled;
    unsigned lane;
    bool hit;
} tile_t;

typedef struct {
    lv_obj_t * title;
    lv_obj_t * board;
    lv_obj_t * dividers[LANE_COUNT - 1];
    lv_obj_t * hit_line;
    lv_obj_t * score_label;
    lv_obj_t * best_label;
    lv_obj_t * menu;
    lv_obj_t * message;
    lv_obj_t * action;
    lv_obj_t * action_label;
    lv_timer_t * timer;
    tile_t tiles[TILE_COUNT];
    game_state_t state;
    uint32_t last_tick;
    unsigned score;
    int32_t lane_width;
    int32_t board_height;
} game_t;

static unsigned best_score;
static void (*note_handler)(unsigned lane);

void lumia_falling_keys_set_note_handler(void (*handler)(unsigned lane))
{
    note_handler = handler;
}

static void falling_keys_theme_changed(lv_observer_t * observer, lv_subject_t * subject)
{
    (void)subject;
    game_t * game = lv_observer_get_user_data(observer);
    lv_obj_t * screen = lv_observer_get_target_obj(observer);
    lumia_game_palette_t palette = lumia_game_palette();
    lumia_game_fill(screen, palette.background);
    lumia_game_fill(game->board, palette.surface);
    lumia_game_fill(game->menu, palette.surface);
    lv_obj_set_style_bg_opa(game->menu, LV_OPA_90, LV_PART_MAIN);
    lv_obj_set_style_text_color(game->title, palette.text, LV_PART_MAIN);
    lv_obj_set_style_text_color(game->score_label, palette.highlight, LV_PART_MAIN);
    lv_obj_set_style_text_color(game->best_label, palette.muted, LV_PART_MAIN);
    lv_obj_set_style_text_color(game->message, palette.text, LV_PART_MAIN);
    lumia_game_button(game->action, game->action_label, &palette);
    for (unsigned i = 0; i < LANE_COUNT - 1; i++) lumia_game_fill(game->dividers[i], palette.border);
    lumia_game_fill(game->hit_line, palette.muted);
    for (unsigned i = 0; i < TILE_COUNT; i++) {
        lv_obj_t * tile = game->tiles[i].obj;
        lumia_game_fill(tile, palette.accent);
        lv_obj_set_style_border_color(tile, palette.highlight, LV_PART_MAIN);
    }
}

static void update_scores(game_t * game)
{
    lv_label_set_text_fmt(game->score_label, "Score  %u", game->score);
    lv_label_set_text_fmt(game->best_label, "Best  %u", best_score);
}

static void position_tile(const game_t * game, tile_t * tile)
{
    int32_t y = tile->y_scaled / PIXEL_SCALE;
    bool hidden = tile->hit || y <= -TILE_HEIGHT || y >= game->board_height;
    if (!hidden) lv_obj_set_y(tile->obj, y);
    lv_obj_set_hidden(tile->obj, hidden);
}

static void spawn_tile(game_t * game, tile_t * tile, int32_t y_scaled)
{
    tile->lane = lv_rand(0, LANE_COUNT - 1);
    tile->hit = false;
    tile->y_scaled = y_scaled;
    lv_obj_set_x(tile->obj, tile->lane * game->lane_width + 8);
    position_tile(game, tile);
}

static void show_menu(game_t * game, game_state_t state, const char * message, const char * action)
{
    game->state = state;
    lv_timer_pause(game->timer);
    lv_label_set_text(game->message, message);
    lv_label_set_text(game->action_label, action);
    lv_obj_set_hidden(game->menu, false);
}

static void step_game(lv_timer_t * timer)
{
    game_t * game = lv_timer_get_user_data(timer);
    uint32_t now = lv_tick_get();
    uint32_t elapsed = LV_MIN(lv_tick_diff(now, game->last_tick), 100);
    game->last_tick = now;
    int32_t distance = (START_SPEED + LV_MIN(game->score, SPEED_RAMP_POINTS) * SPEED_PER_POINT) * elapsed;
    int32_t top = game->board_height * PIXEL_SCALE;
    for (unsigned i = 0; i < TILE_COUNT; i++) {
        game->tiles[i].y_scaled += distance;
        top = LV_MIN(top, game->tiles[i].y_scaled);
    }
    for (unsigned i = 0; i < TILE_COUNT; i++) {
        tile_t * tile = &game->tiles[i];
        if (tile->y_scaled >= game->board_height * PIXEL_SCALE) {
            if (!tile->hit) {
                show_menu(game, FINISHED, "A key slipped past.", "Play again");
                return;
            }
            top -= TILE_SPACING * PIXEL_SCALE;
            spawn_tile(game, tile, top);
        } else {
            position_tile(game, tile);
        }
    }
}

static void play_clicked(lv_event_t * event)
{
    game_t * game = lv_event_get_user_data(event);
    if (game->state != PAUSED) {
        lv_obj_update_layout(game->board);
        game->lane_width = lv_obj_get_width(game->board) / LANE_COUNT;
        game->board_height = lv_obj_get_height(game->board);
        if (game->lane_width <= 16 || game->board_height < TILE_HEIGHT) return;
        game->score = 0;
        update_scores(game);
        int32_t y = game->board_height * 55 / 100;
        for (unsigned i = 0; i < TILE_COUNT; i++) {
            lv_obj_set_size(game->tiles[i].obj, game->lane_width - 16, TILE_HEIGHT);
            spawn_tile(game, &game->tiles[i], y * PIXEL_SCALE);
            y -= TILE_SPACING;
        }
    }
    game->state = PLAYING;
    game->last_tick = lv_tick_get();
    lv_obj_set_hidden(game->menu, true);
    lv_timer_reset(game->timer);
    lv_timer_resume(game->timer);
}

static void board_pressed(lv_event_t * event)
{
    game_t * game = lv_event_get_user_data(event);
    lv_indev_t * input = lv_event_get_indev(event);
    if (game->state != PLAYING || !input || lv_indev_get_type(input) != LV_INDEV_TYPE_POINTER) return;

    lv_point_t point;
    lv_indev_get_point(input, &point);
    lv_area_t area;
    lv_obj_get_coords(game->board, &area);
    int32_t x = point.x - area.x1;
    int32_t y = point.y - area.y1;
    unsigned lane = LV_MIN(x / game->lane_width, LANE_COUNT - 1);
    for (unsigned i = 0; i < TILE_COUNT; i++) {
        tile_t * tile = &game->tiles[i];
        int32_t top = tile->y_scaled / PIXEL_SCALE;
        if (tile->hit || tile->lane != lane || y < top || y >= top + TILE_HEIGHT) continue;

        tile->hit = true;
        lv_obj_set_hidden(tile->obj, true);
        int32_t line = game->board_height * HIT_LINE_PERCENT / 100;
        game->score += LV_ABS(top + TILE_HEIGHT / 2 - line) <= HIT_TOLERANCE ? 2 : 1;
        best_score = LV_MAX(best_score, game->score);
        update_scores(game);
        if (note_handler) note_handler(lane);
        return;
    }
    show_menu(game, FINISHED, "Tap a falling key to score.", "Play again");
}

static void pause_when_covered(lv_observer_t * observer, lv_subject_t * subject)
{
    game_t * game = lv_observer_get_user_data(observer);
    if (game->state == PLAYING && lv_subject_get_int(subject)) show_menu(game, PAUSED, "Paused", "Resume");
}

static void game_deleted(lv_event_t * event)
{
    game_t * game = lv_event_get_user_data(event);
    if (game->timer) lv_timer_delete(game->timer);
    lv_free(game);
}

static lv_obj_t * make_label(lv_obj_t * parent, const char * text, const lv_font_t * font)
{
    lv_obj_t * label = lv_label_create(parent);
    lv_label_set_text(label, text);
    lv_obj_set_style_text_font(label, font, LV_PART_MAIN);
    return label;
}

static void build_board(game_t * game, lv_obj_t * screen)
{
    game->board = lv_obj_create(screen);
    lv_obj_remove_style_all(game->board);
    lv_obj_set_width(game->board, lv_pct(100));
    lv_obj_set_flex_grow(game->board, 1);
    lv_obj_set_scrollable(game->board, false);
    lv_obj_set_clickable(game->board, true);
    lv_obj_add_event_cb(game->board, board_pressed, LV_EVENT_PRESSED, game);

    for (int32_t i = 1; i < LANE_COUNT; i++) {
        lv_obj_t * line = lv_obj_create(game->board);
        game->dividers[i - 1] = line;
        lv_obj_remove_style_all(line);
        lv_obj_set_size(line, 2, lv_pct(100));
        lv_obj_set_x(line, lv_pct(i * 100 / LANE_COUNT));
        lv_obj_set_clickable(line, false);
    }
    lv_obj_t * hit_line = lv_obj_create(game->board);
    game->hit_line = hit_line;
    lv_obj_remove_style_all(hit_line);
    lv_obj_set_size(hit_line, lv_pct(100), 3);
    lv_obj_set_y(hit_line, lv_pct(HIT_LINE_PERCENT));
    lv_obj_set_clickable(hit_line, false);

    for (unsigned i = 0; i < TILE_COUNT; i++) {
        lv_obj_t * tile = lv_obj_create(game->board);
        game->tiles[i].obj = tile;
        lv_obj_remove_style_all(tile);
        lv_obj_set_clickable(tile, false);
        lv_obj_set_scrollable(tile, false);
        lv_obj_set_style_border_width(tile, 1, LV_PART_MAIN);
        lv_obj_set_hidden(tile, true);
    }
}

static void build_menu(game_t * game)
{
    game->menu = column_create(game->board);
    lv_obj_set_size(game->menu, lv_pct(100), lv_pct(100));
    lv_obj_set_scrollable(game->menu, false);
    lv_obj_set_clickable(game->menu, true);
    lv_obj_set_flex_align(game->menu, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    game->message = make_label(game->menu, "Tap falling keys. Hit the line for a bonus.",
                               font_inter_24);
    lv_obj_set_width(game->message, lv_pct(88));
    lv_obj_set_style_text_align(game->message, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

    lv_obj_t * button = lv_button_create(game->menu);
    game->action = button;
    lv_obj_remove_style_all(button);
    lv_obj_set_size(button, 280, 84);
    game->action_label = make_label(button, "Play", font_inter_36);
    lv_obj_center(game->action_label);
    lv_obj_add_event_cb(button, play_clicked, LV_EVENT_CLICKED, game);
}

lv_obj_t * lumia_falling_keys_create(void)
{
    game_t * game = lv_malloc_zeroed(sizeof(*game));
    if (!game) return NULL;
    lv_obj_t * screen = lv_obj_create(NULL);
    if (!screen || !lv_obj_add_event_cb(screen, game_deleted, LV_EVENT_DELETE, game)) {
        if (screen) lv_obj_delete(screen);
        lv_free(game);
        return NULL;
    }
    game->timer = lv_timer_create(step_game, TIMER_MS, game);
    if (!game->timer) {
        lv_obj_delete(screen);
        return NULL;
    }
    lv_timer_pause(game->timer);
    game->state = READY;

    lv_obj_set_scrollable(screen, false);
    lv_obj_set_layout(screen, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_top(screen, 82, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(screen, 112, LV_PART_MAIN);
    lv_obj_set_style_pad_hor(screen, 24, LV_PART_MAIN);
    lv_obj_set_style_pad_row(screen, 16, LV_PART_MAIN);
    game->title = make_label(screen, "Falling Keys", font_inter_42);

    lv_obj_t * score_row = row_create(screen);
    lv_obj_set_width(score_row, lv_pct(100));
    lv_obj_set_flex_align(score_row, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    game->score_label = make_label(score_row, "", font_inter_24);
    game->best_label = make_label(score_row, "", font_inter_24);
    update_scores(game);
    build_board(game, screen);
    build_menu(game);
    lumia_game_watch_theme(screen, falling_keys_theme_changed, game);
    lv_subject_add_observer_obj(sb_lockscreen_visible, pause_when_covered, screen, game);
    lv_subject_add_observer_obj(sb_status_view_visible, pause_when_covered, screen, game);
    return screen;
}
