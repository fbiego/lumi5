#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bsp/esp-bsp.h"
#include "cJSON.h"
#include "custom/settings_screen/settings_screen.h"
#include "esp_crt_bundle.h"
#include "esp_heap_caps.h"
#include "esp_http_client.h"
#include "esp_image_format.h"
#include "esp_log.h"
#include "esp_vfs_fat.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lumia.h"
#include "mbedtls/sha256.h"
#include "sd_pwr_ctrl_by_on_chip_ldo.h"
#include "settings_store.h"
#include "tab5_c6_update.h"
#include "tab5_recovery_client.h"
#include "tab5_recovery_update.h"
#include "tab5_system_actions.h"
#include "tab5_update.h"

#define METADATA_CAPACITY 4096
#define AUTO_CHECK_INTERVAL_MS (6 * 60 * 60 * 1000)
#define C6_IMAGE_FILE "c6.bin"
#define C6_CARD_MANIFEST "c6.json"

typedef enum { UPDATE_LUMI5, UPDATE_RECOVERY, UPDATE_C6_ONLINE, UPDATE_C6_CARD } update_target_t;
typedef enum { CHECK_SYSTEM, CHECK_AUTOMATIC, CHECK_C6_ONLINE, CHECK_C6_CARD } update_check_t;

typedef struct {
    update_target_t target;
    char version[32];
    uint32_t build;
    uint32_t size;
    char notes[513];
    char url[TAB5_RECOVERY_LOCATION_SIZE];
    uint8_t sha256[ESP_IMAGE_HASH_LEN];
} release_t;

static const char *TAG = "tab5_update";
static release_t available_release;
static uint32_t update_notification_id;
static uint32_t last_notified_build[2];
static bool available;
static bool checking;
static bool installing;
static const char *status;
static lv_obj_t *status_label;
static lv_obj_t *check_button;
static lv_obj_t *check_c6_online;
static lv_obj_t *check_c6_card;
static lv_obj_t *install_button;
static lv_obj_t *recovery_version_label;
static lv_obj_t *radio_version_label;
static bool reading_radio_version;

static bool is_c6(update_target_t target)
{
    return target == UPDATE_C6_ONLINE || target == UPDATE_C6_CARD;
}

static bool release_image_url(const char *metadata_url, const char *file, char *url, size_t capacity)
{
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

static int hex_digit(char digit)
{
    if (digit >= '0' && digit <= '9') return digit - '0';
    if (digit >= 'a' && digit <= 'f') return digit - 'a' + 10;
    if (digit >= 'A' && digit <= 'F') return digit - 'A' + 10;
    return -1;
}

static bool parse_sha256(const cJSON *value, uint8_t digest[ESP_IMAGE_HASH_LEN])
{
    if (!cJSON_IsString(value) || strlen(value->valuestring) != 2 * ESP_IMAGE_HASH_LEN) return false;
    for (size_t i = 0; i < ESP_IMAGE_HASH_LEN; i++) {
        int high = hex_digit(value->valuestring[2 * i]);
        int low = hex_digit(value->valuestring[2 * i + 1]);
        if (high < 0 || low < 0) return false;
        digest[i] = (high << 4) | low;
    }
    return true;
}

static esp_err_t parse_release(const char *body, size_t length, const char *metadata_url,
                               uint32_t capacity, release_t *release)
{
    cJSON *json = cJSON_ParseWithLengthOpts(body, length + 1, NULL, true);
    const cJSON *file = cJSON_GetObjectItemCaseSensitive(json, "file");
    const cJSON *size = cJSON_GetObjectItemCaseSensitive(json, "size");
    const cJSON *version = cJSON_GetObjectItemCaseSensitive(json, "version");
    const cJSON *build = cJSON_GetObjectItemCaseSensitive(json, "build");
    const cJSON *notes = cJSON_GetObjectItemCaseSensitive(json, "notes");
    bool valid = cJSON_IsObject(json) && cJSON_IsString(file) &&
                 json_uint32(build, UINT32_MAX, &release->build) &&
                 json_uint32(size, capacity, &release->size) && release->size > 0;
    if (valid && is_c6(release->target)) valid = strcmp(file->valuestring, C6_IMAGE_FILE) == 0;
    if (valid && metadata_url) {
        valid = release_image_url(metadata_url, file->valuestring, release->url, sizeof(release->url));
    }
    if (valid && release->target != UPDATE_LUMI5) {
        valid = release->build > 0 && parse_sha256(cJSON_GetObjectItemCaseSensitive(json, "sha256"),
                                                   release->sha256);
    } else if (valid) {
        valid = cJSON_IsString(version) && strlen(version->valuestring) < sizeof(release->version) &&
                cJSON_IsString(notes) && strlen(notes->valuestring) < sizeof(release->notes);
        if (valid) {
            strcpy(release->version, version->valuestring);
            strcpy(release->notes, notes->valuestring);
        }
    }
    cJSON_Delete(json);
    return valid ? ESP_OK : ESP_ERR_INVALID_RESPONSE;
}

static esp_err_t download(const char *url, void *body, size_t capacity, int *bytes)
{
    const esp_http_client_config_t config = {
        .url = url,
        .transport_type = HTTP_TRANSPORT_OVER_SSL,
        .crt_bundle_attach = esp_crt_bundle_attach,
        .timeout_ms = 10000,
        .disable_auto_redirect = true,
    };
    if (strncmp(config.url, "https://", sizeof("https://") - 1) != 0) return ESP_ERR_INVALID_ARG;
    esp_http_client_handle_t client = esp_http_client_init(&config);
    if (!client) return ESP_ERR_NO_MEM;
    esp_err_t result = esp_http_client_set_header(client, "Cache-Control", "no-cache");
    if (result == ESP_OK) result = esp_http_client_open(client, 0);
    if (result == ESP_OK) {
        int64_t length = esp_http_client_fetch_headers(client);
        int status_code = esp_http_client_get_status_code(client);
        if (length >= 0 && status_code == 404) {
            result = ESP_ERR_NOT_FOUND;
        } else if (length < 0 || length >= (int64_t)capacity || status_code != 200) {
            ESP_LOGW(TAG, "Download response HTTP %d, length %" PRId64, status_code, length);
            result = ESP_ERR_INVALID_RESPONSE;
        } else {
            int received = esp_http_client_read_response(client, body, capacity);
            if (received <= 0 || (size_t)received == capacity || (length > 0 && received != length) ||
                !esp_http_client_is_complete_data_received(client)) {
                result = ESP_ERR_INVALID_RESPONSE;
            } else {
                *bytes = received;
            }
        }
    }
    esp_http_client_cleanup(client);
    return result;
}

static esp_err_t read_sd_file(const char *path, void *buffer, size_t capacity, int *bytes)
{
    const sd_pwr_ctrl_ldo_config_t power_config = { .ldo_chan_id = 4 };
    sd_pwr_ctrl_handle_t power;
    esp_err_t result = sd_pwr_ctrl_new_on_chip_ldo(&power_config, &power);
    if (result != ESP_OK) return result;
    sdmmc_host_t host;
    sdmmc_slot_config_t slot;
    bsp_sdcard_get_sdmmc_host(SDMMC_HOST_SLOT_0, &host);
    bsp_sdcard_sdmmc_get_slot(SDMMC_HOST_SLOT_0, &slot);
    host.pwr_ctrl_handle = power;
    const esp_vfs_fat_sdmmc_mount_config_t mount = { .max_files = 1, .format_if_mount_failed = false };
    sdmmc_card_t *card;
    result = esp_vfs_fat_sdmmc_mount(BSP_SD_MOUNT_POINT, &host, &slot, &mount, &card);
    if (result != ESP_OK) {
        sd_pwr_ctrl_del_on_chip_ldo(power);
        return result;
    }
    FILE *file = fopen(path, "rb");
    if (!file) {
        result = errno == ENOENT ? ESP_ERR_NOT_FOUND : ESP_FAIL;
    } else {
        size_t count = fread(buffer, 1, capacity, file);
        if (ferror(file)) result = ESP_FAIL;
        else if (!count || count >= capacity) result = ESP_ERR_INVALID_SIZE;
        else *bytes = (int)count;
        fclose(file);
    }
    esp_vfs_fat_sdcard_unmount(BSP_SD_MOUNT_POINT, card);
    sd_pwr_ctrl_del_on_chip_ldo(power);
    return result;
}

static esp_err_t fetch_release(const char *metadata_url, uint32_t capacity, release_t *release)
{
    char *body = malloc(METADATA_CAPACITY);
    if (!body) return ESP_ERR_NO_MEM;
    int bytes;
    esp_err_t result = metadata_url ? download(metadata_url, body, METADATA_CAPACITY, &bytes) :
                       read_sd_file(BSP_SD_MOUNT_POINT "/" C6_CARD_MANIFEST, body, METADATA_CAPACITY, &bytes);
    if (result == ESP_OK) {
        if (memchr(body, '\0', bytes)) {
            result = ESP_ERR_INVALID_RESPONSE;
        } else {
            body[bytes] = '\0';
            result = parse_release(body, bytes, metadata_url, capacity, release);
        }
    }
    free(body);
    return result;
}

static esp_err_t find_update(update_check_t request, release_t *release, bool *newer)
{
    if (request == CHECK_C6_ONLINE || request == CHECK_C6_CARD) {
        release->target = request == CHECK_C6_CARD ? UPDATE_C6_CARD : UPDATE_C6_ONLINE;
        const char *url = request == CHECK_C6_CARD ? NULL : TAB5_C6_UPDATE_URL;
        esp_err_t result = fetch_release(url, TAB5_C6_IMAGE_CAPACITY, release);
        if (result != ESP_OK) return result;
        uint32_t installed;
        result = tab5_c6_installed_build(&installed);
        if (result == ESP_OK) *newer = release->build > installed;
        return result;
    }

    const esp_partition_t *recovery = tab5_recovery_partition();
    const esp_partition_t *lumi5 = tab5_recovery_app_partition();
    if (!recovery || !lumi5) return ESP_ERR_INVALID_STATE;

    release->target = UPDATE_RECOVERY;
    esp_err_t result = fetch_release(TAB5_RECOVERY_UPDATE_URL, recovery->size, release);
    if (result == ESP_OK) {
        uint32_t current_build;
        if (tab5_recovery_get_build_number(&current_build) != ESP_OK ||
            release->build > current_build || !tab5_recovery_image_valid(recovery)) {
            *newer = true;
            return ESP_OK;
        }
    } else if (result != ESP_ERR_NOT_FOUND) {
        return result;
    }

    release->target = UPDATE_LUMI5;
    result = fetch_release(LUMI5_UPDATE_URL, lumi5->size, release);
    if (result == ESP_OK) *newer = release->build > LUMI5_BUILD;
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
        } else if (available && available_release.target == UPDATE_RECOVERY) {
            lv_label_set_text_fmt(status_label, "Recovery update available.\nBuild %" PRIu32 " - %" PRIu32 " bytes",
                                  available_release.build, available_release.size);
        } else if (available && is_c6(available_release.target)) {
            lv_label_set_text_fmt(status_label, "Wi-Fi radio update available.\nC6 build %" PRIu32
                                  " - %" PRIu32 " bytes", available_release.build, available_release.size);
        } else if (available) {
            lv_label_set_text_fmt(status_label,
                                  "Update available.\nv%s (build %" PRIu32 ") - %" PRIu32 " bytes\n%s",
                                  available_release.version, available_release.build,
                                  available_release.size, available_release.notes);
        }
    }
    if (check_button) lv_obj_set_state(check_button, LV_STATE_DISABLED, checking || installing);
    if (check_c6_online) lv_obj_set_state(check_c6_online, LV_STATE_DISABLED, checking || installing);
    if (check_c6_card) lv_obj_set_state(check_c6_card, LV_STATE_DISABLED, checking || installing);
    if (install_button) lv_obj_set_hidden(install_button, !available || installing);
}

static void bind_updates_view(lv_obj_t *content)
{
    status_label = lv_obj_find_by_name(content, "status_label");
    check_button = lv_obj_find_by_name(content, "check_button");
    install_button = lv_obj_find_by_name(content, "install_button");
    if (status_label) lv_obj_null_on_delete(&status_label);
    if (check_button) lv_obj_null_on_delete(&check_button);
    if (install_button) lv_obj_null_on_delete(&install_button);
    if (status_label) {
        check_c6_online = wp_button_create(content, "Check for Wi-Fi firmware", "check_c6_online");
        check_c6_card = wp_button_create(content, "Check microSD for C6 update", "check_c6_card");
        if (check_c6_online) {
            lv_obj_set_width(check_c6_online, LV_SIZE_CONTENT);
            lv_obj_move_to_index(check_c6_online, lv_obj_get_index(status_label));
            lv_obj_null_on_delete(&check_c6_online);
        }
        if (check_c6_card) {
            lv_obj_set_width(check_c6_card, LV_SIZE_CONTENT);
            lv_obj_move_to_index(check_c6_card, lv_obj_get_index(status_label));
            lv_obj_null_on_delete(&check_c6_card);
        }
    }
    refresh_update_view();
}

static void refresh_recovery_version(void)
{
    if (!recovery_version_label) return;
    uint32_t build;
    if (tab5_recovery_get_build_number(&build) == ESP_OK) {
        lv_label_set_text_fmt(recovery_version_label, "Recovery build: %" PRIu32, build);
    } else {
        lv_label_set_text(recovery_version_label, "Recovery build: Unknown");
    }
}

static void read_about_radio_version(void *arg)
{
    (void)arg;
    uint32_t build = 0;
    esp_err_t result = tab5_c6_installed_build(&build);
    if (bsp_display_lock(0)) {
        reading_radio_version = false;
        if (radio_version_label) {
            if (result == ESP_OK && build) {
                lv_label_set_text_fmt(radio_version_label, "C6 radio build: %" PRIu32, build);
            } else {
                lv_label_set_text(radio_version_label, result == ESP_OK ?
                                  "C6 radio build: Unversioned" : "C6 radio build: Unavailable");
            }
        }
        bsp_display_unlock();
    }
    vTaskDelete(NULL);
}

static void bind_about_view(lv_obj_t *content)
{
    lv_obj_t *version = lv_obj_find_by_name(content, "firmware_version");
    lv_obj_t *build = lv_obj_find_by_name(content, "build_version");
    if (version) lv_label_set_text(version, "Firmware version: v" LUMI5_VERSION);
    if (build) lv_label_set_text_fmt(build, "Build version: %u", (unsigned)LUMI5_BUILD);
    recovery_version_label = lv_obj_find_by_name(content, "recovery_version");
    if (recovery_version_label) lv_obj_null_on_delete(&recovery_version_label);
    refresh_recovery_version();
    radio_version_label = lv_obj_find_by_name(content, "radio_version");
    if (radio_version_label) {
        lv_obj_null_on_delete(&radio_version_label);
        lv_label_set_text(radio_version_label, "C6 radio build: Checking…");
        if (!reading_radio_version) {
            reading_radio_version = xTaskCreate(read_about_radio_version, "c6_about", 3072,
                                                NULL, 3, NULL) == pdPASS;
            if (!reading_radio_version) lv_label_set_text(radio_version_label, "C6 radio build: Unavailable");
        }
    }
}

static void clear_update_notification(void)
{
    uint32_t id = update_notification_id;
    update_notification_id = 0;
    if (id) lumia_notification_dismiss(id);
}

static void notify_available_update(const release_t *release)
{
    uint32_t *last_build = &last_notified_build[release->target];
    if (release->build <= *last_build) return;

    char message[96];
    if (release->target == UPDATE_RECOVERY) {
        snprintf(message, sizeof(message), "Recovery build %" PRIu32 " is ready to install.", release->build);
    } else {
        snprintf(message, sizeof(message), "Lumi5 v%s is ready to install.", release->version);
    }
    const lumia_notification_t notification = {
        .icon = icon_app_settings,
        .app_name = "Settings",
        .title = "System update available",
        .text = message,
        .settings_section = "updates",
    };
    uint32_t id = lumia_notification_post(&notification);
    if (!id) return;

    *last_build = release->build;
    clear_update_notification();
    update_notification_id = id;
}

static void check_task(void *arg)
{
    update_check_t request = (uintptr_t)arg;
    bool c6 = request == CHECK_C6_ONLINE || request == CHECK_C6_CARD;
    release_t release;
    bool newer = false;
    esp_err_t result = find_update(request, &release, &newer);
    if (result != ESP_OK) ESP_LOGW(TAG, "Update check failed (%s)", esp_err_to_name(result));

    if (bsp_display_lock(0)) {
        checking = false;
        available = result == ESP_OK && newer;
        if (available) available_release = release;
        if (result == ESP_OK) {
            status = available ? NULL : c6 ? "Wi-Fi radio firmware is up to date." : "Lumi5 is up to date.";
        } else if (c6 && result == ESP_ERR_NOT_FOUND) {
            status = request == CHECK_C6_CARD ? "Copy c6.json and c6.bin to the microSD card." :
                     "No Wi-Fi radio release is published.";
        } else if (c6 && result == ESP_ERR_INVALID_VERSION) {
            status = "C6 firmware 1.2.0 requires the C6 USB-TTL downloader.";
        } else if (c6 && result == ESP_ERR_NOT_SUPPORTED) {
            status = "The installed C6 firmware uses an unsupported OTA protocol.";
        } else {
            status = c6 ? "Could not check the C6 update. See the serial log." :
                     "Could not check for updates. Try again.";
        }
        refresh_update_view();
        if (available && request == CHECK_AUTOMATIC && lv_subject_get_int(sb_preview_automatic_update_checks)) {
            notify_available_update(&available_release);
        } else if (!c6 && result == ESP_OK && !available) {
            clear_update_notification();
        }
        bsp_display_unlock();
    }
    vTaskDelete(NULL);
}

static void start_update_check(update_check_t request)
{
    if (checking || installing) return;
    if (request == CHECK_AUTOMATIC && available && is_c6(available_release.target)) return;
    if (request != CHECK_C6_CARD && !wifi_connected()) {
        status = "Connect to Wi-Fi to check for updates.";
    } else {
        available = false;
        checking = true;
        status = request == CHECK_C6_CARD ? "Checking the microSD card for C6 firmware…" : "Checking for updates…";
        if (xTaskCreate(check_task, "update_check", 8192, (void *)(uintptr_t)request, 3, NULL) != pdPASS) {
            checking = false;
            status = "Could not start the update check. Try again.";
        }
    }
    refresh_update_view();
}

void tab5_update_check(void)
{
    start_update_check(CHECK_SYSTEM);
}

void tab5_update_check_c6(bool from_card)
{
    start_update_check(from_card ? CHECK_C6_CARD : CHECK_C6_ONLINE);
}

static esp_err_t install_partition_update(const release_t *release)
{
    uint8_t *image = heap_caps_malloc(release->size + 1, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!image) return ESP_ERR_NO_MEM;

    int bytes;
    uint8_t digest[ESP_IMAGE_HASH_LEN];
    esp_err_t result = release->target == UPDATE_C6_CARD ?
                       read_sd_file(BSP_SD_MOUNT_POINT "/" C6_IMAGE_FILE, image, release->size + 1, &bytes) :
                       download(release->url, image, release->size + 1, &bytes);
    if (result == ESP_OK) {
        if ((uint32_t)bytes != release->size || mbedtls_sha256(image, bytes, digest, 0) != 0 ||
            memcmp(digest, release->sha256, sizeof(digest)) != 0) {
            result = ESP_ERR_INVALID_CRC;
        } else if (release->target == UPDATE_RECOVERY) {
            result = tab5_recovery_write_image(tab5_recovery_partition(), image, bytes, release->build);
        } else {
            if (bsp_display_lock(0)) {
                status = "Installing Wi-Fi radio firmware. The Tab5 will restart.";
                refresh_update_view();
                bsp_display_unlock();
            }
            result = tab5_c6_install(image, bytes, release->build);
        }
    }
    free(image);
    return result;
}

static void install_task(void *arg)
{
    (void)arg;
    update_target_t target = available_release.target;
    esp_err_t result = target != UPDATE_LUMI5 ? install_partition_update(&available_release) :
                       tab5_recovery_reboot_update(TAB5_RECOVERY_HTTPS, available_release.url);
    if (result != ESP_OK) ESP_LOGW(TAG, "Update failed (%s)", esp_err_to_name(result));
    if (bsp_display_lock(0)) {
        installing = false;
        if (result == ESP_OK) {
            available = false;
            clear_update_notification();
            status = "Recovery updated. Check again for Lumi5 updates.";
            refresh_recovery_version();
        } else {
            status = target == UPDATE_RECOVERY ? "Could not update Recovery. Try again." :
                     is_c6(target) ? "Wi-Fi radio update failed. See the serial log." :
                     "Could not start Recovery. Try again.";
        }
        refresh_update_view();
        bsp_display_unlock();
    }
    vTaskDelete(NULL);
}

void tab5_update_install(void)
{
    if (!available || checking || installing || tab5_system_action_pending()) return;
    if (available_release.target != UPDATE_C6_CARD && !wifi_connected()) {
        status = "Connect to Wi-Fi to install the update.";
    } else if (available_release.target != UPDATE_RECOVERY && settings_store_flush() != ESP_OK) {
        status = "Could not save settings. Try again.";
    } else {
        installing = true;
        status = available_release.target == UPDATE_C6_CARD ? "Reading C6 firmware from microSD…" :
                 available_release.target == UPDATE_C6_ONLINE ? "Downloading C6 firmware…" :
                 available_release.target == UPDATE_RECOVERY ? "Downloading and installing Recovery…" :
                 "Restarting into Recovery to install the update…";
        if (xTaskCreate(install_task, "update_install", 8192, NULL, 3, NULL) != pdPASS) {
            installing = false;
            status = "Could not start the update. Try again.";
        }
    }
    refresh_update_view();
}

bool tab5_update_installing(void)
{
    return installing;
}

static void check_automatically(void)
{
    if (lv_subject_get_int(sb_preview_automatic_update_checks) && wifi_connected()) start_update_check(CHECK_AUTOMATIC);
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
