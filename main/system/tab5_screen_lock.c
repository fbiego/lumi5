#include "tab5_screen_lock.h"

#include <string.h>

#include "custom/keyboard/keyboard.h"
#include "custom/lockscreen/lockscreen.h"
#include "custom/settings_screen/settings_screen.h"
#include "esp_random.h"
#include "mbedtls/constant_time.h"
#include "mbedtls/platform_util.h"
#include "mbedtls/sha256.h"
#include "nvs.h"

enum { PIN_LENGTH = 4, PIN_SALT_LENGTH = 16, PIN_HASH_LENGTH = 32 };

typedef struct {
    uint8_t salt[PIN_SALT_LENGTH];
    uint8_t hash[PIN_HASH_LENGTH];
} pin_record_t;

static const char *PIN_KEY = "lock_pin_v1";
static nvs_handle_t storage;
static pin_record_t credential;
static bool credential_valid;
static bool lock_enabled;
static bool storage_ready;
static lv_obj_t *account_switch;
static lv_obj_t *pin_overlay;

static bool valid_pin(const char *pin)
{
    return strlen(pin) == PIN_LENGTH && strspn(pin, "0123456789") == PIN_LENGTH;
}

static bool hash_pin(const char *pin, const uint8_t *salt, uint8_t *hash)
{
    uint8_t input[PIN_SALT_LENGTH + PIN_LENGTH];
    memcpy(input, salt, PIN_SALT_LENGTH);
    memcpy(input + PIN_SALT_LENGTH, pin, PIN_LENGTH);
    int result = mbedtls_sha256(input, sizeof(input), hash, 0);
    mbedtls_platform_zeroize(input, sizeof(input));
    return result == 0;
}

static bool verify_pin(const char *pin)
{
    if (!credential_valid || !valid_pin(pin)) return false;
    uint8_t hash[PIN_HASH_LENGTH];
    bool matches = hash_pin(pin, credential.salt, hash) &&
                   mbedtls_ct_memcmp(hash, credential.hash, sizeof(hash)) == 0;
    mbedtls_platform_zeroize(hash, sizeof(hash));
    return matches;
}

static void apply_enabled(bool enabled)
{
    lock_enabled = enabled;
    lumia_lockscreen_set_pin_validator(enabled ? verify_pin : NULL);
    lv_subject_set_int(sb_screen_lock, enabled);
    if (account_switch) lv_obj_set_state(account_switch, LV_STATE_CHECKED, enabled);
}

static esp_err_t store_pin(const char *pin)
{
    pin_record_t record;
    esp_fill_random(record.salt, sizeof(record.salt));
    if (!hash_pin(pin, record.salt, record.hash)) return ESP_FAIL;
    esp_err_t result = nvs_set_blob(storage, PIN_KEY, &record, sizeof(record));
    if (result == ESP_OK) result = nvs_commit(storage);
    if (result == ESP_OK) {
        credential = record;
        credential_valid = true;
        apply_enabled(true);
    }
    return result;
}

static esp_err_t remove_pin(void)
{
    esp_err_t result = nvs_erase_key(storage, PIN_KEY);
    if (result == ESP_OK) result = nvs_commit(storage);
    if (result == ESP_OK) {
        mbedtls_platform_zeroize(&credential, sizeof(credential));
        credential_valid = false;
        apply_enabled(false);
    }
    return result;
}

static void close_pin_dialog(void)
{
    if (!pin_overlay) return;
    lumia_keyboard_close();
    lv_obj_delete(pin_overlay);
}

static void cancel_pin_dialog(lv_event_t *event)
{
    (void)event;
    close_pin_dialog();
}

static void pin_dialog_deleted(lv_event_t *event)
{
    lv_obj_t *overlay = lv_event_get_current_target_obj(event);
    lv_obj_remove_event_cb(lv_obj_get_screen(overlay), cancel_pin_dialog);
}

static void submit_pin(lv_event_t *event)
{
    lv_obj_t *field = lv_event_get_user_data(event);
    lv_obj_t *description = lv_obj_get_child_by_type(lv_obj_get_parent(field), 1, &lv_label_class);
    const char *pin = lv_textarea_get_text(field);
    const char *error = "Could not save the setting. Try again.";
    if (!valid_pin(pin)) {
        error = "Enter exactly four digits.";
    } else if (lock_enabled && !verify_pin(pin)) {
        error = "Incorrect PIN. Try again.";
        lv_textarea_set_text(field, "");
    } else {
        esp_err_t result = lock_enabled ? remove_pin() : store_pin(pin);
        if (result == ESP_OK) {
            lv_textarea_set_text(field, "");
            close_pin_dialog();
            return;
        }
    }
    if (description) lv_label_set_text(description, error);
    lumia_keyboard_open(field);
}

static void screen_lock_changed(lv_event_t *event)
{
    lv_obj_t *toggle = lv_event_get_current_target_obj(event);
    lv_obj_set_state(toggle, LV_STATE_CHECKED, lock_enabled);
    if (!storage_ready || pin_overlay) return;

    lv_obj_t *screen = lv_obj_get_screen(toggle);
    pin_overlay = lv_obj_create(screen);
    if (!pin_overlay) return;
    lv_obj_null_on_delete(&pin_overlay);
    lv_obj_add_event_cb(pin_overlay, pin_dialog_deleted, LV_EVENT_DELETE, NULL);
    lv_obj_add_event_cb(screen, cancel_pin_dialog, LV_EVENT_SCREEN_UNLOAD_START, NULL);
    lv_obj_remove_style_all(pin_overlay);
    lv_obj_set_size(pin_overlay, lv_pct(100), lv_pct(100));
    lv_obj_center(pin_overlay);
    lv_obj_set_style_bg_color(pin_overlay, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(pin_overlay, LV_OPA_50, 0);
    lv_obj_set_clickable(pin_overlay, true);
    lv_obj_set_scrollable(pin_overlay, false);

    lv_obj_t *dialog = wp_dialog_text_input_create(pin_overlay,
        lock_enabled ? "Disable screen lock" : "Enable screen lock",
        lock_enabled ? "Enter your current PIN." : "Choose a four-digit PIN.", true);
    lv_obj_t *field = dialog ? lv_obj_get_child_by_type(dialog, 0, &lv_textarea_class) : NULL;
    lv_obj_t *save = dialog ? lv_obj_find_by_name(dialog, "save_button") : NULL;
    lv_obj_t *cancel = dialog ? lv_obj_find_by_name(dialog, "cancel_button") : NULL;
    if (!field || !save || !cancel) {
        close_pin_dialog();
        return;
    }

    lumia_keyboard_align_dialog(dialog);
    lv_obj_set_style_pad_row(dialog, 12, LV_PART_MAIN);
    lv_obj_t *show_password = lv_obj_get_child_by_type(dialog, 0, &lv_checkbox_class);
    if (show_password) lv_obj_set_hidden(show_password, true);
    lv_textarea_set_one_line(field, true);
    lv_textarea_set_accepted_chars(field, "0123456789");
    lv_textarea_set_max_length(field, PIN_LENGTH);
    lv_textarea_set_password_show_time(field, 0);
    lv_textarea_set_placeholder_text(field, "PIN");
    lv_obj_add_event_cb(save, submit_pin, LV_EVENT_CLICKED, field);
    lv_obj_add_event_cb(field, submit_pin, LV_EVENT_READY, field);
    lv_obj_add_event_cb(cancel, cancel_pin_dialog, LV_EVENT_CLICKED, NULL);
    lumia_keyboard_open(field);
}

static void attach_accounts_view(lv_obj_t *content)
{
    for (uint32_t i = 0; i < lv_obj_get_child_count(content); i++) {
        lv_obj_t *row = lv_obj_get_child(content, i);
        lv_obj_t *toggle = lv_obj_get_child_by_type(row, 0, &lv_switch_class);
        lv_obj_t *label = lv_obj_get_child_by_type(row, 0, &lv_label_class);
        if (!toggle || !label || !lv_streq(lv_label_get_text(label), "Enable screen lock")) continue;
        account_switch = toggle;
        lv_obj_null_on_delete(&account_switch);
        lv_obj_set_state(toggle, LV_STATE_CHECKED, lock_enabled);
        lv_obj_set_state(toggle, LV_STATE_DISABLED, !storage_ready);
        lv_obj_add_event_cb(toggle, screen_lock_changed, LV_EVENT_VALUE_CHANGED, NULL);
        return;
    }
}

static void lockscreen_visibility_changed(lv_observer_t *observer, lv_subject_t *subject)
{
    (void)observer;
    if (lv_subject_get_int(subject)) close_pin_dialog();
}

esp_err_t tab5_screen_lock_start(void)
{
    lumia_settings_set_accounts_view_handler(attach_accounts_view);
    lv_subject_add_observer(sb_lockscreen_visible, lockscreen_visibility_changed, NULL);

    esp_err_t result = nvs_open("lumia", NVS_READWRITE, &storage);
    if (result != ESP_OK) return result;
    storage_ready = true;
    size_t size = sizeof(credential);
    result = nvs_get_blob(storage, PIN_KEY, &credential, &size);
    if (result == ESP_ERR_NVS_NOT_FOUND) return ESP_OK;

    credential_valid = result == ESP_OK && size == sizeof(credential);
    apply_enabled(true);
    return result != ESP_OK || credential_valid ? result : ESP_ERR_INVALID_SIZE;
}
