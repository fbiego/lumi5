#include "espverse.h"

#include <inttypes.h>


typedef struct {
    lv_obj_t * screen;
    lv_obj_t * split;
    lv_obj_t * totals[4];
    lv_obj_t * overview_status;
    lv_obj_t * categories[3];
    lv_obj_t * title;
    lv_obj_t * list;
    lv_obj_t * previous;
    lv_obj_t * next;
    lv_obj_t * page_number;
    lumia_espverse_request_t category;
    uint32_t overview_ticket;
    uint32_t list_ticket;
    uint32_t offset;
    bool page_loaded;
} espverse_view_t;

static const char * const category_names[] = {"Projects", "Boards", "Manufacturers"};
static espverse_view_t * active;
static uint32_t next_ticket;
static bool (*provider)(lumia_espverse_request_t request, uint32_t offset, uint32_t ticket);

void lumia_espverse_set_provider(bool (*submit)(lumia_espverse_request_t, uint32_t, uint32_t))
{
    provider = submit;
}

static uint32_t submit_request(lumia_espverse_request_t request, uint32_t offset)
{
    if (++next_ticket == 0) ++next_ticket;
    return provider && provider(request, offset, next_ticket) ? next_ticket : 0;
}

static void overview_status(espverse_view_t * view, const char * text, bool retry)
{
    lv_obj_set_hidden(view->overview_status, !text);
    lv_obj_set_clickable(view->overview_status, retry);
    if (text) lv_label_set_text(view->overview_status, text);
}

static void load_overview(espverse_view_t * view)
{
    if (view->overview_ticket) return;
    view->overview_ticket = submit_request(LUMIA_ESPVERSE_OVERVIEW, 0);
    if (view->overview_ticket) overview_status(view, "Loading totals…", false);
    else overview_status(view, "Could not load totals. Tap to retry.", true);
}

static void load_page(espverse_view_t * view);

static void retry_page(lv_event_t * e)
{
    load_page(lv_event_get_user_data(e));
}

static void list_status(espverse_view_t * view, const char * text, bool retry)
{
    lv_obj_t * label = wp_text_create(view->list);
    if (!label) return;
    lv_label_set_text(label, text);
    if (retry) {
        lv_obj_set_clickable(label, true);
        lv_obj_add_event_cb(label, retry_page, LV_EVENT_CLICKED, view);
    }
}

static void load_page(espverse_view_t * view)
{
    view->page_loaded = false;
    lv_obj_clean(view->list);
    lv_obj_scroll_to_y(view->list, 0, LV_ANIM_OFF);
    lv_label_set_text(view->title, category_names[view->category - LUMIA_ESPVERSE_PROJECTS]);
    lv_label_set_text_fmt(view->page_number, "%" PRIu32, view->offset / LUMIA_ESPVERSE_PAGE_SIZE + 1);

    view->list_ticket = submit_request(view->category, view->offset);
    lv_obj_set_disabled(view->previous, view->list_ticket != 0 || view->offset == 0);
    lv_obj_set_disabled(view->next, true);
    if (view->list_ticket) list_status(view, "Loading…", false);
    else list_status(view, "Could not load results. Tap to retry.", true);
}

static void add_item(espverse_view_t * view, const lumia_espverse_item_t * item)
{
    lv_obj_t * card = column_create(view->list);
    if (!card) return;
    lv_obj_set_width(card, lv_pct(100));
    lv_obj_set_style_pad_row(card, 4, LV_PART_MAIN);
    lv_obj_set_scrollable(card, false);

    lv_obj_t * name = wp_title_create(card);
    if (name) lv_label_set_text(name, item->name);
    if (item->description[0]) {
        lv_obj_t * description = wp_text_create(card);
        if (description) lv_label_set_text(description, item->description);
    }

    if (view->category == LUMIA_ESPVERSE_BOARDS) return;
    lv_obj_t * count = wp_text_create(card);
    if (count) {
        const char * unit = view->category == LUMIA_ESPVERSE_PROJECTS
            ? (item->count == 1 ? "flash" : "flashes")
            : (item->count == 1 ? "board" : "boards");
        lv_label_set_text_fmt(count, "%" PRIu32 " %s", item->count, unit);
    }
}

void lumia_espverse_complete(uint32_t ticket, const lumia_espverse_result_t * result)
{
    espverse_view_t * view = active;
    if (!view || !ticket) return;
    if (ticket == view->overview_ticket) {
        view->overview_ticket = 0;
        if (!result) {
            overview_status(view, "Could not load totals. Tap to retry.", true);
            return;
        }
        const uint32_t totals[] = {result->projects, result->flashes, result->boards, result->manufacturers};
        for (unsigned i = 0; i < sizeof(totals) / sizeof(totals[0]); i++) {
            lv_label_set_text_fmt(view->totals[i], "%" PRIu32, totals[i]);
        }
        overview_status(view, NULL, false);
        return;
    }

    if (ticket != view->list_ticket) return;
    view->list_ticket = 0;
    lv_obj_clean(view->list);
    lv_obj_set_disabled(view->previous, view->offset == 0);
    lv_obj_set_disabled(view->next, !result || !result->has_more);
    if (!result) {
        list_status(view, "Could not load results. Tap to retry.", true);
        return;
    }
    view->page_loaded = true;
    if (!result->item_count) list_status(view, "No results found.", false);
    for (uint32_t i = 0; i < result->item_count; i++) {
        add_item(view, &result->items[i]);
    }
}

static void retry_overview(lv_event_t * e)
{
    load_overview(lv_event_get_user_data(e));
}

static void open_category(lv_event_t * e)
{
    espverse_view_t * view = lv_event_get_user_data(e);
    lv_obj_t * button = lv_event_get_current_target_obj(e);
    for (unsigned i = 0; i < sizeof(view->categories) / sizeof(view->categories[0]); i++) {
        if (view->categories[i] != button) continue;
        lumia_espverse_request_t category = LUMIA_ESPVERSE_PROJECTS + i;
        app_split_view_set_detail_open(view->split, 1);
        if (view->category != category) {
            view->category = category;
            view->offset = 0;
            load_page(view);
        } else if (!view->page_loaded && !view->list_ticket) {
            load_page(view);
        }
        return;
    }
}

static void turn_page(lv_event_t * e)
{
    espverse_view_t * view = lv_event_get_user_data(e);
    lv_obj_t * button = lv_event_get_current_target_obj(e);
    if (lv_obj_has_state(button, LV_STATE_DISABLED)) return;
    if (button == view->previous) view->offset -= LUMIA_ESPVERSE_PAGE_SIZE;
    else view->offset += LUMIA_ESPVERSE_PAGE_SIZE;
    load_page(view);
}

static void orientation_changed(lv_observer_t * observer, lv_subject_t * subject)
{
    espverse_view_t * view = lv_observer_get_user_data(observer);
    if (lv_subject_get_int(subject) == 1 && !view->page_loaded && !view->list_ticket) load_page(view);
}

bool lumia_espverse_close_detail(lv_obj_t * screen)
{
    if (!active || active->screen != screen || lv_subject_get_int(sb_system_orientation) == 1 ||
        !app_split_view_get_detail_open(active->split)) return false;
    app_split_view_set_detail_open(active->split, 0);
    return true;
}

static void close_category(lv_event_t * e)
{
    espverse_view_t * view = lv_event_get_user_data(e);
    lumia_espverse_close_detail(view->screen);
}

static void screen_deleted(lv_event_t * e)
{
    espverse_view_t * view = lv_event_get_user_data(e);
    if (active == view) active = NULL;
    lv_free(view);
}

lv_obj_t * lumia_espverse_create(void)
{
    lv_obj_t * screen = screen_espverse_create();
    if (!screen) return NULL;

    espverse_view_t widgets = {
        .screen = screen,
        .split = lv_obj_find_by_name(screen, "stats_split"),
        .totals = {
            lv_obj_find_by_name(screen, "total_projects"),
            lv_obj_find_by_name(screen, "total_flashes"),
            lv_obj_find_by_name(screen, "total_boards"),
            lv_obj_find_by_name(screen, "total_manufacturers"),
        },
        .overview_status = lv_obj_find_by_name(screen, "overview_status"),
        .categories = {
            lv_obj_find_by_name(screen, "browse_projects"),
            lv_obj_find_by_name(screen, "browse_boards"),
            lv_obj_find_by_name(screen, "browse_manufacturers"),
        },
        .title = lv_obj_find_by_name(screen, "category_title"),
        .list = lv_obj_find_by_name(screen, "stats_list"),
        .previous = lv_obj_find_by_name(screen, "previous_page"),
        .next = lv_obj_find_by_name(screen, "next_page"),
        .page_number = lv_obj_find_by_name(screen, "page_number"),
        .category = LUMIA_ESPVERSE_PROJECTS,
    };
    if (!widgets.split || !widgets.overview_status || !widgets.title || !widgets.list ||
        !widgets.previous || !widgets.next || !widgets.page_number) return screen;
    for (unsigned i = 0; i < sizeof(widgets.totals) / sizeof(widgets.totals[0]); i++) {
        if (!widgets.totals[i]) return screen;
    }
    for (unsigned i = 0; i < sizeof(widgets.categories) / sizeof(widgets.categories[0]); i++) {
        if (!widgets.categories[i]) return screen;
    }

    espverse_view_t * view = lv_malloc(sizeof(*view));
    if (!view) return screen;
    *view = widgets;
    if (!lv_obj_add_event_cb(screen, screen_deleted, LV_EVENT_DELETE, view)) {
        lv_free(view);
        return screen;
    }
    active = view;

    lv_obj_t * back = lv_obj_find_by_name(screen, "stats_back");
    if (back) lv_obj_add_event_cb(back, close_category, LV_EVENT_CLICKED, view);
    lv_obj_add_event_cb(view->overview_status, retry_overview, LV_EVENT_CLICKED, view);
    lv_obj_add_event_cb(view->previous, turn_page, LV_EVENT_CLICKED, view);
    lv_obj_add_event_cb(view->next, turn_page, LV_EVENT_CLICKED, view);
    for (unsigned i = 0; i < sizeof(view->categories) / sizeof(view->categories[0]); i++) {
        lv_obj_add_event_cb(view->categories[i], open_category, LV_EVENT_CLICKED, view);
    }

    load_overview(view);
    lv_subject_add_observer_obj(sb_system_orientation, orientation_changed, view->split, view);
    return screen;
}
