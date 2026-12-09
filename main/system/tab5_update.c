#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#include "bsp/esp-bsp.h"
#include "cJSON.h"
#include "custom/settings_screen/settings_screen.h"
#include "esp_crt_bundle.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lumia.h"
#include "settings_store.h"
#include "tab5_recovery_client.h"
#include "tab5_update.h"

#define METADATA_CAPACITY 4096
#define AUTO_CHECK_INTERVAL_MS (6 * 60 * 60 * 1000)

typedef struct {
    char version[32];
    uint32_t build;
    uint32_t size;
    char notes[513];
    char url[TAB5_RECOVERY_LOCATION_SIZE];
} release_t;

static const char *TAG = "tab5_update";
static release_t available_release;
static bool available;
static bool checking;
static bool installing;
static const char *status;
static lv_obj_t *status_label;
static lv_obj_t *check_button;
static lv_obj_t *install_button;

static bool release_image_url(const char *file, char *url, size_t capacity)
{
    const char *metadata_url = LUMI5_UPDATE_URL;
    const char *last_slash = strrchr(metadata_url, '/');
    size_t length = strlen(file);
    if (strncmp(metadata_url, "https://", sizeof("https://") - 1) != 0 ||
        !last_slash || last_slash <= metadata_url + sizeof("https://") - 1 ||
        !last_slash[1] || strpbrk(metadata_url, "?#") ||
        length <= 4 || file[0] == '.' || strcmp(file + length - 4, ".bin") != 0 ||
        strspn(file, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.-") != length) {
        return false;
    }

    size_t directory_length = last_slash - metadata_url + 1;
    if (directory_length + length >= capacity) return false;
    memcpy(url, metadata_url, directory_length);
    memcpy(url + directory_length, file, length + 1);
    return true;
}

static bool json_uint32(const cJSON *item, uint32_t max, uint32_t *value)
{
    if (!cJSON_IsNumber(item)) return false;
    double number = item->valuedouble;
    if (!(number >= 0 && number <= max) || number != (uint32_t)number) return false;
    *value = (uint32_t)number;
    return true;
}

static esp_err_t parse_release(const char *body, size_t length, release_t *release, bool *newer)
{
    cJSON *json = cJSON_ParseWithLengthOpts(body, length + 1, NULL, true);
    const cJSON *file = cJSON_GetObjectItemCaseSensitive(json, "file");
    const cJSON *size = cJSON_GetObjectItemCaseSensitive(json, "size");
    const cJSON *version = cJSON_GetObjectItemCaseSensitive(json, "version");
    const cJSON *build = cJSON_GetObjectItemCaseSensitive(json, "build");
    const cJSON *notes = cJSON_GetObjectItemCaseSensitive(json, "notes");
    const esp_partition_t *slot = tab5_recovery_app_partition();
    bool valid = cJSON_IsObject(json) && cJSON_IsString(file) && cJSON_IsString(version) &&
                 strlen(version->valuestring) < sizeof(release->version) &&
                 json_uint32(build, UINT32_MAX, &release->build) &&
                 slot && json_uint32(size, slot->size, &release->size) && release->size > 0 &&
                 cJSON_IsString(notes) && strlen(notes->valuestring) < sizeof(release->notes) &&
                 release_image_url(file->valuestring, release->url, sizeof(release->url));
    if (valid) {
        strcpy(release->version, version->valuestring);
        strcpy(release->notes, notes->valuestring);
        *newer = release->build > LUMI5_BUILD;
    }
    cJSON_Delete(json);
    return valid ? ESP_OK : ESP_ERR_INVALID_RESPONSE;
}

static esp_err_t fetch_release(release_t *release, bool *newer)
{
    const esp_http_client_config_t config = {
        .url = LUMI5_UPDATE_URL,
        .transport_type = HTTP_TRANSPORT_OVER_SSL,
        .crt_bundle_attach = esp_crt_bundle_attach,
        .timeout_ms = 10000,
        .disable_auto_redirect = true,
    };
    if (strncmp(config.url, "https://", sizeof("https://") - 1) != 0) return ESP_ERR_INVALID_ARG;
    esp_http_client_handle_t client = esp_http_client_init(&config);
    char *body = malloc(METADATA_CAPACITY);
    esp_err_t result = ESP_ERR_NO_MEM;
    if (client && body) {
        result = esp_http_client_set_header(client, "Cache-Control", "no-cache");
        if (result == ESP_OK) result = esp_http_client_open(client, 0);
        if (result == ESP_OK) {
            int64_t length = esp_http_client_fetch_headers(client);
            if (length < 0 || length >= METADATA_CAPACITY || esp_http_client_get_status_code(client) != 200) {
                ESP_LOGW(TAG, "Metadata response HTTP %d, length %" PRId64,
                         esp_http_client_get_status_code(client), length);
                result = ESP_ERR_INVALID_RESPONSE;
            } else {
                int bytes = esp_http_client_read_response(client, body, METADATA_CAPACITY);
                if (bytes <= 0 || bytes == METADATA_CAPACITY || (length > 0 && bytes != length) ||
                    !esp_http_client_is_complete_data_received(client) || memchr(body, '\0', bytes)) {
                    result = ESP_ERR_INVALID_RESPONSE;
                } else {
                    body[bytes] = '\0';
                    result = parse_release(body, bytes, release, newer);
                }
            }
        }
    }
    if (client) esp_http_client_cleanup(client);
    free(body);
    return result;
}

static bool wifi_connected(void)
{
    return lv_subject_get_int(sb_wifi_connected) != 0;
}

static void refresh_update_view(void)
{
    if (status_label) {
        lv_obj_set_hidden(status_label, !status && !available);
        if (status) {
            lv_label_set_text(status_label, status);
        } else if (available) {
            lv_label_set_text_fmt(status_label,
                                  "Update available.\nv%s (build %" PRIu32 ") · %" PRIu32 " bytes\n%s",
                                  available_release.version, available_release.build,
                                  available_release.size, available_release.notes);
        }
    }
    if (check_button) lv_obj_set_state(check_button, LV_STATE_DISABLED, checking || installing);
    if (install_button) lv_obj_set_hidden(install_button, !available || installing);
}

static void bind_updates_view(lv_obj_t *content)
{
    status_label = lv_obj_get_child_by_name(content, "wp_text_0");
    check_button = lv_obj_get_child_by_name(content, "wp_button_0");
    install_button = lv_obj_get_child_by_name(content, "wp_button_1");
    if (status_label) lv_obj_null_on_delete(&status_label);
    if (check_button) lv_obj_null_on_delete(&check_button);
    if (install_button) lv_obj_null_on_delete(&install_button);
    refresh_update_view();
}

static void bind_about_view(lv_obj_t *content)
{
    lv_obj_t *software = lv_obj_get_child_by_name(content, "column_1");
    if (!software) return;
    lv_obj_t *version = lv_obj_get_child_by_name(software, "wp_text_1");
    lv_obj_t *build = lv_obj_get_child_by_name(software, "wp_text_2");
    if (version) lv_label_set_text(version, "Firmware version: v" LUMI5_VERSION);
    if (build) lv_label_set_text_fmt(build, "Build version: %u", (unsigned)LUMI5_BUILD);
}

static void check_task(void *arg)
{
    (void)arg;
    release_t release;
    bool newer = false;
    esp_err_t result = fetch_release(&release, &newer);
    if (result != ESP_OK) ESP_LOGW(TAG, "Update check failed (%s)", esp_err_to_name(result));

    if (bsp_display_lock(0)) {
        checking = false;
        available = result == ESP_OK && newer;
        if (available) available_release = release;
        status = result != ESP_OK ? "Could not check for updates. Try again." :
                 available ? NULL : "Lumi5 is up to date.";
        refresh_update_view();
        bsp_display_unlock();
    }
    vTaskDelete(NULL);
}

void tab5_update_check(void)
{
    if (checking || installing) return;
    if (!wifi_connected()) {
        status = "Connect to Wi-Fi to check for updates.";
    } else {
        available = false;
        checking = true;
        status = "Checking for updates…";
        if (xTaskCreate(check_task, "update_check", 8192, NULL, 3, NULL) != pdPASS) {
            checking = false;
            status = "Could not start the update check. Try again.";
        }
    }
    refresh_update_view();
}

static void install_task(void *arg)
{
    (void)arg;
    esp_err_t result = tab5_recovery_reboot_update(TAB5_RECOVERY_HTTPS, available_release.url);
    ESP_LOGW(TAG, "Could not start Recovery update (%s)", esp_err_to_name(result));
    if (bsp_display_lock(0)) {
        installing = false;
        status = "Could not start Recovery. Try again.";
        refresh_update_view();
        bsp_display_unlock();
    }
    vTaskDelete(NULL);
}

void tab5_update_install(void)
{
    if (!available || checking || installing) return;
    if (!wifi_connected()) {
        status = "Connect to Wi-Fi to install the update.";
    } else if (settings_store_flush() != ESP_OK) {
        status = "Could not save settings. Try again.";
    } else {
        installing = true;
        status = "Restarting into Recovery to install the update…";
        if (xTaskCreate(install_task, "update_install", 5120, NULL, 3, NULL) != pdPASS) {
            installing = false;
            status = "Could not start Recovery. Try again.";
        }
    }
    refresh_update_view();
}

static void check_automatically(void)
{
    if (lv_subject_get_int(sb_preview_automatic_update_checks) && wifi_connected()) tab5_update_check();
}

static void update_preference_changed(lv_observer_t *observer, lv_subject_t *subject)
{
    (void)observer;
    (void)subject;
    check_automatically();
}

static void automatic_check_timer(lv_timer_t *timer)
{
    (void)timer;
    check_automatically();
}

void tab5_update_init(void)
{
    lumia_settings_set_update_view_handlers(bind_updates_view, bind_about_view);
    lv_subject_add_observer(sb_preview_automatic_update_checks, update_preference_changed, NULL);
    lv_subject_add_observer(sb_wifi_connected, update_preference_changed, NULL);
    lv_timer_create(automatic_check_timer, AUTO_CHECK_INTERVAL_MS, NULL);
}
