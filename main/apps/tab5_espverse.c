#include "tab5_espverse.h"

#include "custom/espverse/espverse.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bsp/esp-bsp.h"
#include "cJSON.h"
#include "esp_crt_bundle.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

#define ESPVERSE_API "https://espverse.com/api/v1/status"

enum {
    RESPONSE_CAPACITY = 32 * 1024,
    REQUEST_TIMEOUT_MS = 8000,
};

typedef struct {
    lumia_espverse_request_t kind;
    uint32_t offset;
    uint32_t ticket;
} espverse_request_t;

static const char * TAG = "espverse";
static const char * const catalog_keys[] = {
    [LUMIA_ESPVERSE_PROJECTS] = "projects",
    [LUMIA_ESPVERSE_BOARDS] = "boards",
    [LUMIA_ESPVERSE_MANUFACTURERS] = "manufacturers",
};
static QueueHandle_t requests;

static bool read_count(const cJSON * object, const char * key, uint32_t * count)
{
    const cJSON * item = cJSON_GetObjectItemCaseSensitive(object, key);
    if (!cJSON_IsNumber(item)) return false;
    double value = item->valuedouble;
    if (!(value >= 0 && value <= UINT32_MAX) || value != (uint32_t)value) return false;
    *count = (uint32_t)value;
    return true;
}

static const char * read_text(const cJSON * object, const char * key)
{
    const char * value = cJSON_GetStringValue(cJSON_GetObjectItemCaseSensitive(object, key));
    return value ? value : "";
}

static bool parse_item(const cJSON * json, lumia_espverse_request_t kind, lumia_espverse_item_t * item)
{
    const char * name = read_text(json, "name");
    if (!*name) return false;
    snprintf(item->name, sizeof(item->name), "%s", name);

    switch (kind) {
        case LUMIA_ESPVERSE_PROJECTS:
            snprintf(item->description, sizeof(item->description), "%s", read_text(json, "summary"));
            return read_count(json, "flashes", &item->count);
        case LUMIA_ESPVERSE_BOARDS: {
            const char * manufacturer = read_text(json, "manufacturer");
            const char * chip = read_text(json, "chip_family");
            snprintf(item->description, sizeof(item->description), "%s%s%s",
                     manufacturer, *manufacturer && *chip ? " · " : "", chip);
            return true;
        }
        case LUMIA_ESPVERSE_MANUFACTURERS:
            snprintf(item->description, sizeof(item->description), "%s", read_text(json, "website_url"));
            return read_count(json, "board_count", &item->count);
        default:
            return false;
    }
}

static bool parse_response(const cJSON * json, const espverse_request_t * request,
                           lumia_espverse_result_t * result)
{
    if (!cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(json, "ok"))) return false;
    if (request->kind == LUMIA_ESPVERSE_OVERVIEW) {
        const cJSON * counts = cJSON_GetObjectItemCaseSensitive(json, "counts");
        return read_count(counts, "projects", &result->projects) &&
               read_count(counts, "flashes", &result->flashes) &&
               read_count(counts, "boards", &result->boards) &&
               read_count(counts, "manufacturers", &result->manufacturers);
    }

    const cJSON * array = cJSON_GetObjectItemCaseSensitive(json, catalog_keys[request->kind]);
    const cJSON * has_more = cJSON_GetObjectItemCaseSensitive(json, "has_more");
    uint32_t offset;
    if (!cJSON_IsArray(array) || !cJSON_IsBool(has_more) ||
        !read_count(json, "offset", &offset) || offset != request->offset) return false;

    int count = cJSON_GetArraySize(array);
    if (count > LUMIA_ESPVERSE_PAGE_SIZE) return false;
    result->has_more = count > 0 && cJSON_IsTrue(has_more) &&
                       request->offset <= UINT32_MAX - LUMIA_ESPVERSE_PAGE_SIZE;
    if (count == 0) return true;

    result->items = calloc((size_t)count, sizeof(*result->items));
    if (!result->items) return false;
    const cJSON * json_item;
    cJSON_ArrayForEach(json_item, array) {
        if (parse_item(json_item, request->kind, &result->items[result->item_count])) {
            result->item_count++;
        }
    }
    return result->item_count > 0;
}

static int download_response(const char * url, char * body, int capacity)
{
    const esp_http_client_config_t config = {
        .url = url,
        .timeout_ms = REQUEST_TIMEOUT_MS,
        .crt_bundle_attach = esp_crt_bundle_attach,
        .disable_auto_redirect = true,
    };
    esp_http_client_handle_t client = esp_http_client_init(&config);
    if (!client) return -1;

    int bytes = -1;
    if (esp_http_client_open(client, 0) == ESP_OK) {
        int64_t length = esp_http_client_fetch_headers(client);
        if (length >= 0 && length < capacity &&
            esp_http_client_get_status_code(client) == 200) {
            int received = esp_http_client_read_response(client, body, capacity);
            if (received > 0 && received < capacity &&
                (!length || received == length) &&
                esp_http_client_is_complete_data_received(client) && !memchr(body, '\0', received)) {
                body[received] = '\0';
                bytes = received;
            }
        }
    }
    esp_http_client_cleanup(client);
    return bytes;
}

static bool fetch(const espverse_request_t * request, lumia_espverse_result_t * result)
{
    char url[128] = ESPVERSE_API;
    if (request->kind != LUMIA_ESPVERSE_OVERVIEW) {
        snprintf(url, sizeof(url), ESPVERSE_API "/%s?limit=%d&offset=%" PRIu32,
                 catalog_keys[request->kind], LUMIA_ESPVERSE_PAGE_SIZE, request->offset);
    }

    char * body = malloc(RESPONSE_CAPACITY);
    if (!body) return false;
    int bytes = download_response(url, body, RESPONSE_CAPACITY);
    cJSON * json = bytes > 0 ? cJSON_ParseWithLengthOpts(body, (size_t)bytes + 1, NULL, true) : NULL;
    free(body);
    bool success = json && parse_response(json, request, result);
    cJSON_Delete(json);
    return success;
}

static void fetch_task(void * arg)
{
    (void)arg;
    espverse_request_t request;
    for (;;) {
        if (xQueueReceive(requests, &request, portMAX_DELAY) != pdTRUE) continue;

        lumia_espverse_result_t result = {0};
        bool success = fetch(&request, &result);
        if (!success) ESP_LOGW(TAG, "Could not fetch request %u at offset %" PRIu32,
                               (unsigned)request.kind, request.offset);
        if (bsp_display_lock(0)) {
            lumia_espverse_complete(request.ticket, success ? &result : NULL);
            bsp_display_unlock();
        }
        free(result.items);
    }
}

static bool submit(lumia_espverse_request_t kind, uint32_t offset, uint32_t ticket)
{
    if (!requests) {
        requests = xQueueCreate(6, sizeof(espverse_request_t));
        if (!requests) return false;
        if (xTaskCreate(fetch_task, "espverse", 8192, NULL, 3, NULL) != pdPASS) {
            vQueueDelete(requests);
            requests = NULL;
            return false;
        }
    }

    const espverse_request_t request = {.kind = kind, .offset = offset, .ticket = ticket};
    return xQueueSend(requests, &request, 0) == pdTRUE;
}

void tab5_espverse_init(void)
{
    lumia_espverse_set_provider(submit);
}
