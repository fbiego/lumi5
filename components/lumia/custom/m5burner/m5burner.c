#include "m5burner.h"

typedef struct {
    lv_obj_t * screen;
    lv_obj_t * split;
    lv_obj_t * totals[2];
    lv_obj_t * total_spinners[2];
    lv_obj_t * list;
    lv_obj_t * dropdown;
    uint32_t tickets[LUMIA_M5BURNER_REQUEST_COUNT];
    lumia_m5burner_request_t category;
    lumia_m5burner_request_t requested_category;
    lumia_m5burner_sort_t requested_sort;
    bool list_loaded;
} burner_view_t;

static burner_view_t * active;
static uint32_t next_ticket;
static bool (*provider)(lumia_m5burner_request_t request, lumia_m5burner_sort_t sort, uint32_t ticket);

void lumia_m5burner_set_provider(bool (*submit)(lumia_m5burner_request_t, lumia_m5burner_sort_t, uint32_t))
{
    provider = submit;
}

static bool submit_request(burner_view_t * view, lumia_m5burner_request_t request,
                           lumia_m5burner_sort_t sort)
{
    if (++next_ticket == 0) ++next_ticket;
    if (!provider || !provider(request, sort, next_ticket)) return false;
    view->tickets[request] = next_ticket;
    return true;
}

static void load_total(burner_view_t * view, lumia_m5burner_request_t request)
{
    if (view->tickets[request]) return;
    lv_obj_t * label = view->totals[request];
    bool loading = submit_request(view, request, LUMIA_M5BURNER_SORT_DEFAULT);
    lv_obj_t * spinner = loading ? wp_spinner_create(lv_obj_get_parent(label)) : NULL;
    view->total_spinners[request] = spinner;
    if (spinner) {
        lv_obj_set_size(spinner, 48, 48);
        lv_obj_move_to_index(spinner, 0);
    } else {
        lv_label_set_text(label, loading ? "Loading" : "Retry");
    }
    lv_obj_set_hidden(label, spinner != NULL);
    lv_obj_set_clickable(label, !loading);
}

static void retry_total(lv_event_t * e)
{
    burner_view_t * view = lv_event_get_user_data(e);
    load_total(view, lv_event_get_current_target_obj(e) == view->totals[0] ?
               LUMIA_M5BURNER_FIRMWARE_TOTAL : LUMIA_M5BURNER_DEVELOPER_TOTAL);
}

static void load_list(burner_view_t * view);

static void retry_list(lv_event_t * e)
{
    load_list(lv_event_get_user_data(e));
}

static void list_status(burner_view_t * view, const char * text, bool retry)
{
    lv_obj_t * label = wp_text_create(view->list);
    if (!label) return;
    lv_label_set_text(label, text);
    if (retry) {
        lv_obj_set_clickable(label, true);
        lv_obj_add_event_cb(label, retry_list, LV_EVENT_CLICKED, view);
    }
}

static void load_list(burner_view_t * view)
{
    if (view->tickets[view->requested_category]) return;
    view->list_loaded = false;
    view->requested_category = view->category;
    view->requested_sort = (lumia_m5burner_sort_t)lv_dropdown_get_selected(view->dropdown);
    lv_obj_clean(view->list);
    lv_obj_scroll_to_y(view->list, 0, LV_ANIM_OFF);
    if (!submit_request(view, view->requested_category, view->requested_sort)) {
        list_status(view, "Could not load results. Tap to retry.", true);
        return;
    }
    lv_obj_t * spinner = wp_spinner_create(view->list);
    if (spinner) lv_obj_set_size(spinner, 64, 64);
}

void lumia_m5burner_complete(uint32_t ticket, const lumia_m5burner_result_t * result)
{
    burner_view_t * view = active;
    if (!view || !ticket) return;
    unsigned request = 0;
    while (request < LUMIA_M5BURNER_REQUEST_COUNT && view->tickets[request] != ticket) request++;
    if (request == LUMIA_M5BURNER_REQUEST_COUNT) return;
    view->tickets[request] = 0;

    if (request <= LUMIA_M5BURNER_DEVELOPER_TOTAL) {
        lv_obj_t * label = view->totals[request];
        if (result) lv_label_set_text_fmt(label, "%ld", (long)result->total);
        else lv_label_set_text(label, "Retry");
        if (view->total_spinners[request]) {
            lv_obj_delete(view->total_spinners[request]);
            view->total_spinners[request] = NULL;
        }
        lv_obj_set_hidden(label, false);
        lv_obj_set_clickable(label, !result);
        return;
    }

    if (request != view->category ||
        lv_dropdown_get_selected(view->dropdown) != (uint32_t)view->requested_sort) {
        load_list(view);
        return;
    }

    lv_obj_clean(view->list);
    if (!result) {
        list_status(view, "Could not load results. Tap to retry.", true);
        return;
    }

    view->list_loaded = true;
    if (result->count == 0) list_status(view, "No results found.", false);
    for (uint32_t i = 0; i < result->count; i++) {
        if (request == LUMIA_M5BURNER_TRENDING) {
            const lumia_m5burner_trending_t * rows = result->rows;
            m5_trending_item_create(view->list, (int32_t)i + 1, rows[i].firmware, rows[i].developer);
        } else if (lumia_m5burner_is_project_request((lumia_m5burner_request_t)request)) {
            const lumia_m5burner_project_t * rows = result->rows;
            const lumia_m5burner_project_t * row = &rows[i];
            m5_project_item_create(view->list, row->comments, row->likes, row->downloads, row->firmware,
                                   row->description, row->categories, row->developer, row->version);
        } else {
            const lumia_m5burner_developer_t * rows = result->rows;
            const lumia_m5burner_developer_t * row = &rows[i];
            lv_obj_t * card = m5_dev_item_create(view->list, (int32_t)i + 1, row->firmware,
                                                row->likes, row->downloads, row->nickname, row->website);
            if (!card) break;
            for (unsigned field = 0; field < 2; field++) {
                lv_obj_t * label = lv_obj_get_child_by_type(card, field, &lv_label_class);
                if (!label) continue;
                lv_obj_set_width(label, lv_pct(100));
                lv_label_set_long_mode(label, LV_LABEL_LONG_MODE_DOTS);
                if (field == 1 && !row->website[0]) lv_obj_set_hidden(label, true);
            }
        }
    }
}

static void open_category(lv_event_t * e)
{
    burner_view_t * view = lv_event_get_user_data(e);
    unsigned index = lv_obj_get_index(lv_event_get_current_target_obj(e)) - 3;
    lumia_m5burner_request_t category = LUMIA_M5BURNER_DEVELOPERS + index;
    static const char project_options[] = "Latest\nLikes\nDownloads";
    static const char * const options[] = {
        "Firmware\nLikes\nDownloads",
        "Weekly\nAll Time",
        project_options,
        project_options,
    };

    app_split_view_set_detail_open(view->split, 1);
    if (view->category != category) {
        view->category = category;
        view->list_loaded = false;
        lv_dropdown_set_options_static(view->dropdown, options[index]);
        lv_dropdown_set_selected(view->dropdown, 0);
    }
    if (!view->list_loaded) load_list(view);
}

static void orientation_changed(lv_observer_t * observer, lv_subject_t * subject)
{
    burner_view_t * view = lv_observer_get_user_data(observer);
    if (lv_subject_get_int(subject) == 1 && !view->list_loaded) load_list(view);
}

bool lumia_m5burner_close_detail(lv_obj_t * screen)
{
    if (!active || active->screen != screen || lv_subject_get_int(sb_system_orientation) == 1 ||
        !app_split_view_get_detail_open(active->split)) return false;
    app_split_view_set_detail_open(active->split, 0);
    return true;
}

static void close_category(lv_event_t * e)
{
    burner_view_t * view = lv_event_get_user_data(e);
    lumia_m5burner_close_detail(view->screen);
}

static void screen_deleted(lv_event_t * e)
{
    burner_view_t * view = lv_event_get_user_data(e);
    if (active == view) active = NULL;
    lv_free(view);
}

lv_obj_t * lumia_m5burner_create(void)
{
    lv_obj_t * screen = screen_m5burner_create();
    if (!screen) return NULL;
    lv_obj_t * split = lv_obj_get_child(screen, 0);
    lv_obj_t * main = split ? app_split_view_get_app_main(split) : NULL;
    lv_obj_t * detail = split ? app_split_view_get_app_detail(split) : NULL;
    if (!main || !detail) return screen;

    /* Reuse the existing export's cards, category rows, and dropdown. */
    lv_obj_t * main_body = lv_obj_get_child(main, 1);
    lv_obj_t * detail_body = lv_obj_get_child(detail, 1);
    lv_obj_t * header = lv_obj_get_child(detail, 0);
    if (!main_body || !detail_body || !header) return screen;
    lv_obj_t * totals = lv_obj_get_child(main_body, 1);
    lv_obj_t * developers = lv_obj_get_child(main_body, 3);
    lv_obj_t * sort_row = lv_obj_get_child(detail_body, 0);
    lv_obj_t * dropdown = sort_row ? lv_obj_get_child_by_type(sort_row, 0, &lv_dropdown_class) : NULL;
    if (!totals || !developers || !dropdown || lv_obj_get_child_count(totals) != 2) return screen;
    lv_obj_t * firmware = lv_obj_get_child(lv_obj_get_child(totals, 0), 0);
    lv_obj_t * developer_total = lv_obj_get_child(lv_obj_get_child(totals, 1), 0);
    if (!firmware || !developer_total) return screen;

    burner_view_t * view = lv_malloc(sizeof(*view));
    if (!view) return screen;
    lv_obj_t * list = column_create(detail_body);
    if (!list) {
        lv_free(view);
        return screen;
    }
    *view = (burner_view_t){.screen = screen, .split = split, .dropdown = dropdown, .list = list,
                           .totals = {firmware, developer_total},
                           .category = LUMIA_M5BURNER_DEVELOPERS,
                           .requested_category = LUMIA_M5BURNER_DEVELOPERS};
    if (!lv_obj_add_event_cb(screen, screen_deleted, LV_EVENT_DELETE, view)) {
        lv_obj_delete(list);
        lv_free(view);
        return screen;
    }
    active = view;

    // Keep the sort row and live list. The other children are Editor preview cards.
    lv_obj_move_to_index(view->list, 1);
    while (lv_obj_get_child_count(detail_body) > 2) lv_obj_delete(lv_obj_get_child(detail_body, -1));
    lv_obj_set_width(view->list, lv_pct(100));
    lv_obj_set_flex_grow(view->list, 1);
    lv_obj_set_scroll_dir(view->list, LV_DIR_VER);
    lv_obj_set_scrollable(view->list, true);
    lv_obj_set_scrollable(detail_body, false);
    lv_obj_set_style_flex_cross_place(view->list, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN);

    lv_obj_t * back = lv_obj_get_child_by_type(header, 1, &lv_image_class);
    if (back) lv_obj_add_event_cb(back, close_category, LV_EVENT_CLICKED, view);
    lv_obj_add_event_cb(dropdown, retry_list, LV_EVENT_VALUE_CHANGED, view);
    uint32_t list_categories = LUMIA_M5BURNER_REQUEST_COUNT - LUMIA_M5BURNER_DEVELOPERS;
    for (uint32_t i = 3; i < 3 + list_categories && i < lv_obj_get_child_count(main_body); i++) {
        lv_obj_t * category = lv_obj_get_child(main_body, i);
        lv_obj_set_clickable(category, true);
        lv_obj_add_event_cb(category, open_category, LV_EVENT_CLICKED, view);
    }

    for (unsigned i = 0; i < 2; i++) {
        lv_obj_t * label = view->totals[i];
        lv_obj_set_style_flex_cross_place(lv_obj_get_parent(label), LV_FLEX_ALIGN_CENTER, LV_PART_MAIN);
        lv_obj_add_event_cb(label, retry_total, LV_EVENT_CLICKED, view);
        load_total(view, (lumia_m5burner_request_t)i);
    }

    lv_subject_add_observer_obj(sb_system_orientation, orientation_changed, split, view);
    return screen;
}
