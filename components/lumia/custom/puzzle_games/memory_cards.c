#include "puzzle_games.h"

enum { MAX_CARDS = 20, MISMATCH_MS = 700, NO_CARD = -1 };

typedef struct {
    lv_obj_t * button;
    lv_obj_t * label;
    uint8_t pair;
    bool matched;
} card_t;

typedef struct {
    lumia_puzzle_view_t view;
    lumia_game_palette_t palette;
    lv_timer_t * timer;
    card_t cards[MAX_CARDS];
    unsigned level;
    unsigned moves;
    unsigned matched;
    int first;
    int second;
    bool complete;
} memory_t;

static const uint8_t columns[] = {3, 4, 4};
static const uint8_t rows[] = {4, 4, 5};
static const char * const symbols[] = {"A", "B", "C", "D", "E", "F", "G", "H", "J", "K"};
enum { MEMORY_LEVELS = sizeof(columns) / sizeof(columns[0]) };

static void show_card(memory_t * game, card_t * card, bool face_up)
{
    if (!card->button || !card->label) return;
    const lumia_game_palette_t * palette = &game->palette;
    lv_color_t fill = face_up ? palette->accent : palette->surface;
    if (card->matched) fill = lv_color_mix(palette->accent, palette->surface, 115);
    lv_label_set_text_static(card->label, face_up ? symbols[card->pair] : "?");
    lv_obj_set_style_text_color(card->label, face_up ? lumia_game_contrast(fill) : palette->muted, LV_PART_MAIN);
    lumia_game_fill(card->button, fill);
    lv_obj_set_style_border_color(card->button, card->matched ? palette->accent : palette->border, LV_PART_MAIN);
}

static void memory_theme_changed(lv_observer_t * observer, lv_subject_t * subject)
{
    (void)subject;
    memory_t * game = lv_observer_get_user_data(observer);
    game->palette = lumia_game_palette();
    lumia_puzzle_apply_theme(&game->view, &game->palette);
    for (int i = 0; i < (int)lv_obj_get_child_count(game->view.board); i++) {
        card_t * card = &game->cards[i];
        show_card(game, card, card->matched || i == game->first || i == game->second);
    }
}

static void memory_progress(memory_t * game)
{
    unsigned total = columns[game->level] * rows[game->level] / 2;
    if (game->matched == total) {
        game->complete = true;
        lv_label_set_text_fmt(game->view.status, "Board cleared in %u moves", game->moves);
        lv_label_set_text(game->view.action_label,
                          game->level + 1 < MEMORY_LEVELS ? "Next board" : "Play again");
    } else {
        lv_label_set_text_fmt(game->view.status, "Pairs %u/%u    Moves %u", game->matched, total, game->moves);
    }
}

static void hide_mismatch(lv_timer_t * timer)
{
    memory_t * game = lv_timer_get_user_data(timer);
    lv_timer_pause(timer);
    show_card(game, &game->cards[game->first], false);
    show_card(game, &game->cards[game->second], false);
    game->first = game->second = NO_CARD;
}

static void flip_card(lv_event_t * event)
{
    memory_t * game = lv_event_get_user_data(event);
    int index = lv_obj_get_index(lv_event_get_current_target_obj(event));
    card_t * card = &game->cards[index];
    if (card->matched || index == game->first || game->second != NO_CARD) return;
    show_card(game, card, true);
    if (game->first == NO_CARD) {
        game->first = index;
        return;
    }

    game->moves++;
    card_t * first = &game->cards[game->first];
    if (card->pair == first->pair) {
        first->matched = card->matched = true;
        game->matched++;
        show_card(game, first, true);
        show_card(game, card, true);
        game->first = NO_CARD;
    } else {
        game->second = index;
        lv_timer_reset(game->timer);
        lv_timer_resume(game->timer);
    }
    memory_progress(game);
}

static void deal_cards(memory_t * game)
{
    lv_timer_pause(game->timer);
    lv_obj_clean(game->view.board);
    unsigned count = columns[game->level] * rows[game->level];
    uint8_t deck[MAX_CARDS];
    for (unsigned i = 0; i < count; i++) deck[i] = i / 2;
    for (unsigned i = count - 1; i > 0; i--) {
        unsigned j = lv_rand(0, i);
        uint8_t swap = deck[i];
        deck[i] = deck[j];
        deck[j] = swap;
    }
    game->first = game->second = NO_CARD;
    game->moves = game->matched = 0;
    game->complete = false;
    lv_label_set_text(game->view.action_label, "Reshuffle");
    lumia_puzzle_grid(game->view.board, columns[game->level], rows[game->level], 12);
    for (unsigned i = 0; i < count; i++) {
        card_t * card = &game->cards[i];
        *card = (card_t){.pair = deck[i]};
        card->button = lumia_puzzle_cell(game->view.board, i, columns[game->level]);
        if (!card->button) {
            lv_obj_clean(game->view.board);
            lv_label_set_text(game->view.status, "Could not deal the board. Tap Reshuffle to retry.");
            return;
        }
        card->label = lv_label_create(card->button);
        lv_obj_set_style_text_font(card->label, font_inter_42, LV_PART_MAIN);
        lv_obj_center(card->label);
        show_card(game, card, false);
        lv_obj_add_event_cb(card->button, flip_card, LV_EVENT_CLICKED, game);
    }
    memory_progress(game);
}

static void new_memory_board(lv_event_t * event)
{
    memory_t * game = lv_event_get_user_data(event);
    if (game->complete) game->level = (game->level + 1) % MEMORY_LEVELS;
    deal_cards(game);
}

static void memory_deleted(lv_event_t * event)
{
    memory_t * game = lv_event_get_user_data(event);
    if (game->timer) lv_timer_delete(game->timer);
    lv_free(game);
}

lv_obj_t * lumia_memory_cards_create(void)
{
    memory_t * game = lv_malloc_zeroed(sizeof(*game));
    if (!game) return NULL;
    lv_obj_t * screen = lumia_puzzle_create("Memory Cards", "Flip two cards to find a match.",
                                           "Reshuffle", &game->view);
    if (!screen || !lv_obj_add_event_cb(screen, memory_deleted, LV_EVENT_DELETE, game)) {
        if (screen) lv_obj_delete(screen);
        lv_free(game);
        return NULL;
    }
    game->timer = lv_timer_create(hide_mismatch, MISMATCH_MS, game);
    if (!game->timer) {
        lv_obj_delete(screen);
        return NULL;
    }
    lv_obj_add_event_cb(game->view.action, new_memory_board, LV_EVENT_CLICKED, game);
    lumia_game_watch_theme(screen, memory_theme_changed, game);
    deal_cards(game);
    return screen;
}
