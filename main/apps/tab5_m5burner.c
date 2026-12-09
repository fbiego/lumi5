#include "tab5_m5burner.h"

#include "custom/m5burner/m5burner.h"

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

#define BURNER_API "https://burner.m5stack.com/api/v1/"

#define TAB5_PROJECTS "firmwares?deviceId=1897100000000000024&pageNum=1&pageSize=10"
#define FBIEGO_PROJECTS "developers/263880/firmwares?pageNum=1&pageSize=10"

enum {
    RESPONSE_CAPACITY = 24 * 1024,
    PROJECT_RESPONSE_CAPACITY = 384 * 1024,
    REQUEST_TIMEOUT_MS = 8000,
};

typedef struct {
    lumia_m5burner_request_t kind;
    lumia_m5burner_sort_t sort;
    uint32_t ticket;
} burner_request_t;

static const char * TAG = "m5burner";
static QueueHandle_t requests;

static const char * request_url(const burner_request_t * request)
{
    if (request->kind == LUMIA_M5BURNER_FIRMWARE_TOTAL) {
        return BURNER_API "firmwares?pageNum=1&pageSize=1";
    }
    if (request->kind == LUMIA_M5BURNER_DEVELOPER_TOTAL) {
        return BURNER_API "developers?pageNum=1&pageSize=1";
    }
    if (request->kind == LUMIA_M5BURNER_TRENDING) {
        return request->sort == LUMIA_M5BURNER_SORT_DEFAULT ?
               BURNER_API "firmwares/rankings/weekly?limit=10" :
               BURNER_API "firmwares/rankings/all-time?limit=10";
    }
    if (lumia_m5burner_is_project_request(request->kind)) {
        bool fbiego = request->kind == LUMIA_M5BURNER_FBIEGO_PROJECTS;
        switch (request->sort) {
            case LUMIA_M5BURNER_SORT_LIKES:
                return fbiego ? BURNER_API FBIEGO_PROJECTS "&sort=MOST_LIKED" :
                                BURNER_API TAB5_PROJECTS "&sort=MOST_LIKED";
            case LUMIA_M5BURNER_SORT_DOWNLOADS:
                return fbiego ? BURNER_API FBIEGO_PROJECTS "&sort=MOST_DOWNLOADED" :
                                BURNER_API TAB5_PROJECTS "&sort=MOST_DOWNLOADED";
            default:
                return fbiego ? BURNER_API FBIEGO_PROJECTS "&sort=LATEST" :
                                BURNER_API TAB5_PROJECTS "&sort=LATEST";
        }
    }
    switch (request->sort) {
        case LUMIA_M5BURNER_SORT_LIKES:
            return BURNER_API "developers?pageNum=1&pageSize=20&sort=MOST_LIKED";
        case LUMIA_M5BURNER_SORT_DOWNLOADS:
            return BURNER_API "developers?pageNum=1&pageSize=20&sort=MOST_DOWNLOADED";
        default:
            return BURNER_API "developers?pageNum=1&pageSize=20";
    }
}

static bool read_count(const cJSON * object, const char * key, int32_t * count)
{
    const cJSON * value = cJSON_GetObjectItemCaseSensitive(object, key);
    if (!cJSON_IsNumber(value) || value->valuedouble < 0 ||
        value->valuedouble > INT32_MAX || value->valuedouble != value->valueint) return false;
    *count = value->valueint;
    return true;
}

static void copy_text(char * out, size_t capacity, const char * text)
{
    if (!text) text = "";
    size_t length = strnlen(text, capacity - 1);
    /* Don't leave a partial UTF-8 character at the end. */
    while (length && ((unsigned char)text[length] & 0xc0) == 0x80) length--;
    memcpy(out, text, length);
    out[length] = '\0';
}

static bool parse_developer(const cJSON * item, lumia_m5burner_developer_t * row)
{
    const cJSON * nickname = cJSON_GetObjectItemCaseSensitive(item, "nickname");
    const cJSON * website = cJSON_GetObjectItemCaseSensitive(item, "website");
    const cJSON * stats = cJSON_GetObjectItemCaseSensitive(item, "statistics");
    if (!cJSON_IsString(nickname) ||
        !read_count(stats, "totalFirmware", &row->firmware) ||
        !read_count(stats, "totalLikes", &row->likes) ||
        !read_count(stats, "totalDownloads", &row->downloads)) return false;

    copy_text(row->nickname, sizeof(row->nickname), nickname->valuestring);
    copy_text(row->website, sizeof(row->website), cJSON_GetStringValue(website));
    return true;
}

static int32_t sort_value(const lumia_m5burner_developer_t * row, lumia_m5burner_sort_t sort)
{
    switch (sort) {
        case LUMIA_M5BURNER_SORT_LIKES: return row->likes;
        case LUMIA_M5BURNER_SORT_DOWNLOADS: return row->downloads;
        default: return row->firmware;
    }
}

static void sort_developers(lumia_m5burner_developer_t * rows, uint32_t count, lumia_m5burner_sort_t sort)
{
    /* The server may return firmware order even when sort is supplied. */
    for (uint32_t i = 1; i < count; i++) {
        lumia_m5burner_developer_t row = rows[i];
        uint32_t position = i;
        while (position && sort_value(&rows[position - 1], sort) < sort_value(&row, sort)) {
            rows[position] = rows[position - 1];
            position--;
        }
        rows[position] = row;
    }
}

static const char * read_string(const cJSON * object, const char * key)
{
    return cJSON_GetStringValue(cJSON_GetObjectItemCaseSensitive(object, key));
}

static void copy_description(char * out, size_t capacity, const char * text)
{
    cJSON * document = text && text[0] == '{' ? cJSON_Parse(text) : NULL;
    const char * content = read_string(document, "content");
    const char * description = content ? content : text;
    bool truncated = description && strnlen(description, capacity) == capacity;
    copy_text(out, truncated ? capacity - 3 : capacity, description);
    cJSON_Delete(document);

    char * write = out;
    for (const char * read = out; *read; read++) {
        char ch = *read;
        if (ch == '\\' && (read[1] == 'n' || read[1] == 'r' || read[1] == 't')) {
            ch = ' ';
            read++;
        } else if (ch == '\n' || ch == '\r' || ch == '\t') {
            ch = ' ';
        }
        if (ch != ' ' || (write != out && write[-1] != ' ')) *write++ = ch;
    }
    if (write != out && write[-1] == ' ') write--;
    if (truncated) {
        memcpy(write, "...", 3);
        write += 3;
    }
    *write = '\0';
}

static void copy_categories(char * out, size_t capacity, const cJSON * categories)
{
    size_t length = 0;
    out[0] = '\0';
    const cJSON * category;
    cJSON_ArrayForEach(category, categories) {
        const char * name = read_string(category, "categoryName");
        if (!name || !name[0]) continue;
        size_t bytes = strlen(name);
        size_t separator = length ? 2 : 0;
        if (bytes + separator >= capacity - length) break;
        if (separator) {
            memcpy(out + length, ", ", separator);
            length += separator;
        }
        memcpy(out + length, name, bytes + 1);
        length += bytes;
    }
}

static bool parse_project(const cJSON * item, lumia_m5burner_project_t * row)
{
    const char * name = read_string(item, "firmwareName");
    const cJSON * stats = cJSON_GetObjectItemCaseSensitive(item, "statistics");
    if (!name || !read_count(stats, "downloadCount", &row->downloads) ||
        !read_count(stats, "likeCount", &row->likes) ||
        !read_count(stats, "commentCount", &row->comments)) return false;

    copy_text(row->firmware, sizeof(row->firmware), name);
    copy_description(row->description, sizeof(row->description), read_string(item, "firmwareDescription"));
    copy_categories(row->categories, sizeof(row->categories), cJSON_GetObjectItemCaseSensitive(item, "categories"));
    copy_text(row->developer, sizeof(row->developer),
              read_string(cJSON_GetObjectItemCaseSensitive(item, "developer"), "nickname"));
    copy_text(row->version, sizeof(row->version),
              read_string(cJSON_GetObjectItemCaseSensitive(item, "currentVersion"), "versionName"));
    return true;
}

static bool parse_trending(const cJSON * item, lumia_m5burner_trending_t * row)
{
    const char * name = read_string(item, "firmwareName");
    if (!name) return false;
    copy_text(row->firmware, sizeof(row->firmware), name);
    copy_text(row->developer, sizeof(row->developer), read_string(item, "developerName"));
    return true;
}

static bool parse_response(const cJSON * json, const burner_request_t * request,
                           lumia_m5burner_result_t * result)
{
    int32_t code;
    if (!read_count(json, "code", &code) || code != 200) return false;
    if (request->kind != LUMIA_M5BURNER_TRENDING &&
        !read_count(json, "total", &result->total)) return false;
    if (request->kind <= LUMIA_M5BURNER_DEVELOPER_TOTAL) return true;

    bool trending = request->kind == LUMIA_M5BURNER_TRENDING;
    bool projects = lumia_m5burner_is_project_request(request->kind);
    const cJSON * rows = cJSON_GetObjectItemCaseSensitive(json, trending ? "data" : "rows");
    if (!cJSON_IsArray(rows)) return false;

    unsigned limit = trending ? LUMIA_M5BURNER_TRENDING_SIZE :
                     projects ? LUMIA_M5BURNER_PROJECT_SIZE : LUMIA_M5BURNER_PAGE_SIZE;
    unsigned count = (unsigned)cJSON_GetArraySize(rows);
    if (count > limit) count = limit;
    if (!count) return true;

    size_t row_size = trending ? sizeof(lumia_m5burner_trending_t) :
                      projects ? sizeof(lumia_m5burner_project_t) : sizeof(lumia_m5burner_developer_t);
    void * data = calloc(count, row_size);
    if (!data) return false;
    result->rows = data;

    const cJSON * item;
    cJSON_ArrayForEach(item, rows) {
        unsigned i = result->count;
        if (i == count) break;
        bool valid = trending ? parse_trending(item, &((lumia_m5burner_trending_t *)data)[i]) :
                     projects ? parse_project(item, &((lumia_m5burner_project_t *)data)[i]) :
                                parse_developer(item, &((lumia_m5burner_developer_t *)data)[i]);
        if (!valid) return false;
        result->count++;
    }
    if (request->kind == LUMIA_M5BURNER_DEVELOPERS) sort_developers(data, result->count, request->sort);
    return true;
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

static bool fetch(const burner_request_t * request, lumia_m5burner_result_t * result)
{
    int capacity = lumia_m5burner_is_project_request(request->kind) ? PROJECT_RESPONSE_CAPACITY : RESPONSE_CAPACITY;
    char * body = malloc((size_t)capacity);
    if (!body) return false;
    int bytes = download_response(request_url(request), body, capacity);
    cJSON * json = bytes > 0 ? cJSON_ParseWithLengthOpts(body, (size_t)bytes + 1, NULL, true) : NULL;
    free(body);
    bool success = json && parse_response(json, request, result);
    cJSON_Delete(json);
    return success;
}

static void fetch_task(void * arg)
{
    (void)arg;
    burner_request_t request;
    for (;;) {
        if (xQueueReceive(requests, &request, portMAX_DELAY) != pdTRUE) continue;

        lumia_m5burner_result_t result = {0};
        bool success = fetch(&request, &result);
        if (!success) ESP_LOGW(TAG, "Could not fetch request %u", (unsigned)request.kind);
        if (bsp_display_lock(0)) {
            lumia_m5burner_complete(request.ticket, success ? &result : NULL);
            bsp_display_unlock();
        }
        free((void *)result.rows);
    }
}

static bool submit(lumia_m5burner_request_t kind, lumia_m5burner_sort_t sort, uint32_t ticket)
{
    if (!requests) {
        requests = xQueueCreate(6, sizeof(burner_request_t));
        if (!requests) return false;
        if (xTaskCreate(fetch_task, "m5burner", 8192, NULL, 3, NULL) != pdPASS) {
            vQueueDelete(requests);
            requests = NULL;
            return false;
        }
    }

    const burner_request_t request = {.kind = kind, .sort = sort, .ticket = ticket};
    return xQueueSend(requests, &request, 0) == pdTRUE;
}

void tab5_m5burner_init(void)
{
    lumia_m5burner_set_provider(submit);
}
