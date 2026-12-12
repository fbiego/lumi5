#include "tab5_recovery_update.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bootloader_common.h"
#include "esp_app_desc.h"
#include "esp_heap_caps.h"
#include "esp_image_format.h"
#include "esp_ota_ops.h"
#include "mbedtls/sha256.h"
#include "tab5_recovery_client.h"

const esp_partition_t *tab5_recovery_partition(void)
{
    return esp_partition_find_first(ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_FACTORY,
                                    "recovery");
}

bool tab5_recovery_image_valid(const esp_partition_t *partition)
{
    const esp_partition_pos_t position = {
        .offset = partition->address,
        .size = partition->size,
    };
    esp_image_metadata_t metadata;
    return esp_image_verify(ESP_IMAGE_VERIFY_SILENT, &position, &metadata) == ESP_OK;
}

static bool valid_image(const uint8_t *image, size_t size, uint32_t build)
{
    const size_t first_segment = sizeof(esp_image_header_t) + sizeof(esp_image_segment_header_t);
    if (size < first_segment + sizeof(esp_app_desc_t) + ESP_IMAGE_HASH_LEN) return false;
    const esp_image_header_t *header = (const void *)image;
    if (header->magic != ESP_IMAGE_HEADER_MAGIC || header->hash_appended != 1 ||
        !header->segment_count || header->segment_count > ESP_IMAGE_MAX_SEGMENTS ||
        bootloader_common_check_chip_validity(header, ESP_IMAGE_APPLICATION) != ESP_OK) {
        return false;
    }

    const esp_app_desc_t *description = (const void *)(image + first_segment);
    char version[sizeof(description->version)];
    snprintf(version, sizeof(version), "Build %" PRIu32, build);
    if (description->magic_word != ESP_APP_DESC_MAGIC_WORD ||
        strncmp(description->project_name, "tab5_recovery", sizeof(description->project_name)) != 0 ||
        strncmp(description->version, version, sizeof(description->version)) != 0) {
        return false;
    }

    const size_t hashed_size = size - ESP_IMAGE_HASH_LEN;
    size_t offset = sizeof(*header);
    uint8_t checksum = 0xef;
    for (unsigned i = 0; i < header->segment_count; i++) {
        esp_image_segment_header_t segment;
        if (hashed_size - offset < sizeof(segment)) return false;
        memcpy(&segment, image + offset, sizeof(segment));
        offset += sizeof(segment);
        if (segment.data_len > hashed_size - offset || segment.data_len % 4 ||
            (i == 0 && segment.data_len < sizeof(*description))) return false;
        for (size_t j = 0; j < segment.data_len; j++) checksum ^= image[offset + j];
        offset += segment.data_len;
    }
    if (((offset + 16) & ~(size_t)15) != hashed_size || image[hashed_size - 1] != checksum) {
        return false;
    }
    uint8_t hash[ESP_IMAGE_HASH_LEN];
    return mbedtls_sha256(image, hashed_size, hash, 0) == 0 &&
           memcmp(hash, image + hashed_size, sizeof(hash)) == 0;
}

esp_err_t tab5_recovery_write_image(const esp_partition_t *partition, const uint8_t *image,
                                   size_t size, uint32_t build, tab5_update_progress_cb_t progress)
{
    const esp_partition_t *running = esp_ota_get_running_partition();
    if (!partition || !running || partition == running ||
        running != tab5_recovery_app_partition()) return ESP_ERR_INVALID_STATE;
    if (size > partition->size || !valid_image(image, size, build)) return ESP_ERR_OTA_VALIDATE_FAILED;
    if (esp_ota_get_boot_partition() != running) {
        esp_err_t result = esp_ota_set_boot_partition(running);
        if (result != ESP_OK) return result;
    }

    /* ESP-IDF 5.5 disallows a factory partition as an OTA staging slot. */
    const size_t sector = partition->erase_size;
    uint8_t *scratch = heap_caps_malloc(sector, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if (!scratch) return ESP_ERR_NO_MEM;
    size_t erase_size = ((size + sector - 1) / sector) * sector;
    esp_err_t result = esp_partition_erase_range(partition, 0, erase_size);
    /* Write the header sector last so an interrupted write leaves an unbootable image. */
    for (size_t offset = sector; result == ESP_OK && offset < size; offset += sector) {
        size_t bytes = size - offset < sector ? size - offset : sector;
        memcpy(scratch, image + offset, bytes);
        result = esp_partition_write(partition, offset, scratch, bytes);
        if (result == ESP_OK && progress) progress(offset + bytes - sector, size);
    }
    if (result == ESP_OK) {
        size_t bytes = size < sector ? size : sector;
        memcpy(scratch, image, bytes);
        result = esp_partition_write(partition, 0, scratch, bytes);
    }
    free(scratch);
    if (result == ESP_OK && !tab5_recovery_image_valid(partition)) {
        esp_partition_erase_range(partition, 0, sector);
        result = ESP_ERR_OTA_VALIDATE_FAILED;
    }
    if (result == ESP_OK && progress) progress(size, size);
    return result;
}
