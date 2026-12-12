#include "tab5_c6_update.h"

#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#include "esp_app_desc.h"
#include "esp_hosted.h"
#include "esp_hosted_misc.h"
#include "esp_hosted_ota.h"
#include "esp_image_format.h"
#include "esp_log.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "mbedtls/sha256.h"
#include "wifi/tab5_wifi.h"

#define C6_PROJECT "network_adapter"
#define C6_VERSION_PREFIX "Lumi5 C6 "
#define C6_OTA_CHUNK 1024

static const char *TAG = "c6_update";

static uint32_t parse_c6_build(const char *project, const char *version)
{
    if (strncmp(project, C6_PROJECT, 32) != 0 ||
        strncmp(version, C6_VERSION_PREFIX, sizeof(C6_VERSION_PREFIX) - 1) != 0 ||
        !memchr(version, '\0', 32)) return 0;
    const char *number = version + sizeof(C6_VERSION_PREFIX) - 1;
    if (*number < '1' || *number > '9') return 0;
    char *end;
    unsigned long long value = strtoull(number, &end, 10);
    return !*end && value <= UINT32_MAX ? (uint32_t)value : 0;
}

typedef struct {
    uint32_t build;
    bool explicit_activation;
} c6_info_t;

static esp_err_t read_c6_info(void *arg)
{
    c6_info_t *info = arg;
    esp_hosted_coprocessor_fwver_t hosted;
    esp_err_t result = esp_hosted_get_coprocessor_fwversion(&hosted);
    if (result != ESP_OK) return result;
    ESP_LOGI(TAG, "Installed C6 ESP-Hosted version %" PRIu32 ".%" PRIu32 ".%" PRIu32,
             hosted.major1, hosted.minor1, hosted.patch1);
    /* M5Stack's Tab5 updater requires wired recovery for C6 firmware 1.2.0. */
    if (hosted.major1 == 1 && hosted.minor1 == 2 && hosted.patch1 == 0) {
        return ESP_ERR_INVALID_VERSION;
    }
    if (hosted.major1 != 1 && hosted.major1 != 2) return ESP_ERR_NOT_SUPPORTED;
    info->explicit_activation = hosted.major1 == 2 && hosted.minor1 >= 6;
    if (hosted.major1 == 1) return ESP_OK;

    esp_hosted_app_desc_t description = {0};
    if (esp_hosted_get_coprocessor_app_desc(&description) == ESP_OK) {
        info->build = parse_c6_build(description.project_name, description.version);
    }
    return ESP_OK;
}

esp_err_t tab5_c6_installed_build(uint32_t *build)
{
    c6_info_t info = {0};
    esp_err_t result = tab5_wifi_c6_call(read_c6_info, &info, false);
    if (result == ESP_OK) *build = info.build;
    return result;
}

typedef struct {
    uint8_t *data;
    size_t size;
    uint32_t build;
    tab5_update_progress_cb_t progress;
} c6_image_t;

static esp_err_t transfer_image(void *arg)
{
    const c6_image_t *image = arg;
    c6_info_t current = {0};
    esp_err_t result = read_c6_info(&current);
    if (result != ESP_OK) return result;
    if (current.build >= image->build) return ESP_ERR_INVALID_VERSION;

    result = esp_hosted_slave_ota_begin();
    if (result != ESP_OK) {
        ESP_LOGW(TAG, "C6 refused OTA begin: %s (0x%x)", esp_err_to_name(result), (unsigned)result);
        return result;
    }
    for (size_t offset = 0; offset < image->size;) {
        size_t chunk = image->size - offset;
        if (chunk > C6_OTA_CHUNK) chunk = C6_OTA_CHUNK;
        result = esp_hosted_slave_ota_write(image->data + offset, chunk);
        if (result != ESP_OK) {
            ESP_LOGW(TAG, "C6 OTA write failed at %zu: %s", offset, esp_err_to_name(result));
            /* The Hosted API has no abort. Finalize the rejected image only on
             * firmware that requires a separate activation command. */
            if (current.explicit_activation) esp_hosted_slave_ota_end();
            return result;
        }
        offset += chunk;
        if (image->progress && offset < image->size) image->progress(offset, image->size);
    }
    result = esp_hosted_slave_ota_end();
    if (result != ESP_OK) return result;
    if (current.explicit_activation) {
        result = esp_hosted_slave_ota_activate();
        if (result != ESP_OK) return result;
    }
    if (image->progress) image->progress(image->size, image->size);
    /* Resynchronize the P4 SDIO driver after the updated C6 restarts. */
    vTaskDelay(pdMS_TO_TICKS(2500));
    esp_restart();
}

esp_err_t tab5_c6_install(uint8_t *image, size_t size, uint32_t build, tab5_update_progress_cb_t progress)
{
    const size_t desc_offset = sizeof(esp_image_header_t) + sizeof(esp_image_segment_header_t);
    if (size > TAB5_C6_IMAGE_CAPACITY ||
        size < desc_offset + sizeof(esp_app_desc_t) + ESP_IMAGE_HASH_LEN) return ESP_ERR_INVALID_SIZE;
    const esp_image_header_t *header = (const void *)image;
    const esp_app_desc_t *description = (const void *)(image + desc_offset);
    uint8_t hash[ESP_IMAGE_HASH_LEN];
    size_t hashed_size = size - sizeof(hash);
    if (header->magic != ESP_IMAGE_HEADER_MAGIC || header->chip_id != ESP_CHIP_ID_ESP32C6 ||
        header->hash_appended != 1 || description->magic_word != ESP_APP_DESC_MAGIC_WORD ||
        parse_c6_build(description->project_name, description->version) != build || !build ||
        mbedtls_sha256(image, hashed_size, hash, 0) != 0 ||
        memcmp(hash, image + hashed_size, sizeof(hash)) != 0) {
        return ESP_ERR_INVALID_RESPONSE;
    }

    c6_image_t update = { .data = image, .size = size, .build = build, .progress = progress };
    return tab5_wifi_c6_call(transfer_image, &update, true);
}
