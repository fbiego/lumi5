#include "tab5_wifi_ui.h"

#include <stdio.h>
#include <string.h>

#include "custom/keyboard/keyboard.h"
#include "lumia.h"

static lv_obj_t *scan_list;
static lv_obj_t *status_label;
static lv_obj_t *password_overlay;
static tab5_wifi_network_t networks[WIFI_SCAN_LIMIT];
static tab5_wifi_network_t password_network;
static unsigned network_count;
static char status_text[96] = "Scan for nearby networks.";

static void network_selected(lv_event_t *event)
{
    const tab5_wifi_network_t *network = lv_event_get_user_data(event);
    if (!tab5_wifi_select(network)) tab5_wifi_ui_status("Wi-Fi is busy. Try again.");
}

static void network_edit_password(lv_event_t *event)
{
    tab5_wifi_ui_password(lv_event_get_user_data(event));
}

static void render_networks(void)
{
    if (!scan_list) return;
    lv_obj_clean(scan_list);
    status_label = wp_text_create(scan_list);
    if (status_label) {
        lv_obj_null_on_delete(&status_label);
        lv_obj_set_width(status_label, lv_pct(100));
        lv_label_set_text(status_label, status_text);
    }
    for (unsigned i = 0; i < network_count; i++) {
        lv_obj_t *item = wifi_tem_create(scan_list, networks[i].name, networks[i].open);
        if (item) {
            lv_obj_set_clickable(item, true);
            lv_obj_add_event_cb(item, network_selected, LV_EVENT_SHORT_CLICKED, &networks[i]);
            if (!networks[i].open) {
                lv_obj_add_event_cb(item, network_edit_password, LV_EVENT_LONG_PRESSED, &networks[i]);
            }
        }
    }
}

void tab5_wifi_ui_attach(lv_obj_t *list)
{
    scan_list = list;
    lv_obj_null_on_delete(&scan_list);
    render_networks();
}

void tab5_wifi_ui_status(const char *status)
{
    snprintf(status_text, sizeof(status_text), "%s", status);
    if (status_label) lv_label_set_text(status_label, status_text);
}

void tab5_wifi_ui_results(const tab5_wifi_network_t *results, unsigned count)
{
    network_count = LV_MIN(count, WIFI_SCAN_LIMIT);
    if (network_count) memcpy(networks, results, network_count * sizeof(networks[0]));
    render_networks();
}

static void close_password(void)
{
    lumia_keyboard_close();
    lv_obj_delete(password_overlay);
}

static void cancel_password(lv_event_t *event)
{
    (void)event;
    close_password();
}

static void show_password_changed(lv_event_t *event)
{
    lv_obj_t *checkbox = lv_event_get_current_target_obj(event);
    lv_obj_t *field = lv_event_get_user_data(event);
    lv_textarea_set_password_mode(field, !lv_obj_has_state(checkbox, LV_STATE_CHECKED));
}

static void submit_password(lv_event_t *event)
{
    lv_obj_t *field = lv_event_get_user_data(event);
    const char *password = lv_textarea_get_text(field);
    lv_obj_t *description = lv_obj_get_child_by_type(lv_obj_get_parent(field), 1, &lv_label_class);
    if (!password[0] || strlen(password) >= WIFI_PASSWORD_SIZE) {
        if (description) lv_label_set_text(description, "Enter a password of 1 to 64 bytes.");
    } else if (tab5_wifi_connect_password(&password_network, password)) {
        close_password();
    } else if (description) {
        lv_label_set_text(description, "Wi-Fi is busy. Try again.");
    }
}

void tab5_wifi_ui_password(const tab5_wifi_network_t *network)
{
    if (!scan_list || !lv_obj_is_visible(scan_list) || password_overlay) return;
    password_overlay = lv_obj_create(lv_obj_get_screen(scan_list));
    if (!password_overlay) return;
    lv_obj_null_on_delete(&password_overlay);
    lv_obj_remove_style_all(password_overlay);
    lv_obj_set_size(password_overlay, lv_pct(100), lv_pct(100));
    lv_obj_center(password_overlay);
    lv_obj_set_style_bg_color(password_overlay, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(password_overlay, LV_OPA_50, 0);
    lv_obj_set_clickable(password_overlay, true);
    lv_obj_set_scrollable(password_overlay, false);

    lv_obj_t *dialog = wp_dialog_text_input_create(password_overlay, "Wi-Fi password",
                                                   network->name, true);
    lv_obj_t *field = dialog ? lv_obj_get_child_by_type(dialog, 0, &lv_textarea_class) : NULL;
    lv_obj_t *show_password = dialog ? lv_obj_get_child_by_type(dialog, 0, &lv_checkbox_class) : NULL;
    lv_obj_t *save = dialog ? lv_obj_find_by_name(dialog, "save_button") : NULL;
    lv_obj_t *cancel = dialog ? lv_obj_find_by_name(dialog, "cancel_button") : NULL;
    if (!field || !save || !cancel) {
        close_password();
        return;
    }

    lumia_keyboard_align_dialog(dialog);
    password_network = *network;
    lv_textarea_set_one_line(field, true);
    lv_textarea_set_max_length(field, WIFI_PASSWORD_SIZE - 1);
    lv_textarea_set_placeholder_text(field, "Password");
    lv_obj_add_event_cb(save, submit_password, LV_EVENT_CLICKED, field);
    lv_obj_add_event_cb(cancel, cancel_password, LV_EVENT_CLICKED, NULL);
    if (show_password) {
        lv_obj_add_event_cb(show_password, show_password_changed, LV_EVENT_VALUE_CHANGED, field);
    }
}
