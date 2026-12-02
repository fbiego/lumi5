#include "../../lumia.h"

static void free_keymap_cb(lv_event_t * e)
{
    lv_free(lv_event_get_user_data(e));
}

/* Used in place of lv_buttonmatrix_set_map by the affected LVGL Pro exports. */
void lumia_buttonmatrix_set_map(lv_obj_t * matrix, const char * const map[])
{
    size_t count = 0;
    bool has_escaped_newline = false;
    while (map[count] && map[count][0]) {
        if (lv_streq(map[count], "\\n")) has_escaped_newline = true;
        count++;
    }

    if (!has_escaped_newline) {
        lv_buttonmatrix_set_map(matrix, map);
        return;
    }

    const char ** normalized = lv_malloc((count + 1) * sizeof(*normalized));
    if (!normalized) {
        lv_buttonmatrix_set_map(matrix, map);
        return;
    }

    for (size_t i = 0; i < count; i++) {
        normalized[i] = lv_streq(map[i], "\\n") ? "\n" : map[i];
    }
    normalized[count] = map[count];

    /* LVGL borrows the map array. Keep it alive with the widget. */
    if (!lv_obj_add_event_cb(matrix, free_keymap_cb, LV_EVENT_DELETE, normalized)) {
        lv_free(normalized);
        lv_buttonmatrix_set_map(matrix, map);
        return;
    }
    lv_buttonmatrix_set_map(matrix, normalized);
}
