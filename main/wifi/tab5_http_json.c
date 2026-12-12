#include "tab5_http_json.h"

#include <stdlib.h>
#include <string.h>

#include "esp_crt_bundle.h"
#include "esp_http_client.h"

static int download_response(const char * url, char * body, int capacity, int timeout_ms)
{
    const esp_http_client_config_t config = {
        .url = url,
        .timeout_ms = timeout_ms,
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

cJSON *tab5_http_get_json(const char *url, int capacity, int timeout_ms)
{
    char *body = malloc((size_t)capacity);
    if (!body) return NULL;
    int bytes = download_response(url, body, capacity, timeout_ms);
    cJSON *json = bytes > 0 ? cJSON_ParseWithLengthOpts(body, (size_t)bytes + 1, NULL, true) : NULL;
    free(body);
    return json;
}
