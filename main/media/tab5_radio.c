#include "tab5_radio.h"

#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "esp_aac_dec.h"
#include "esp_audio_simple_dec.h"
#include "esp_crt_bundle.h"
#include "esp_heap_caps.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "esp_mp3_dec.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/stream_buffer.h"
#include "freertos/task.h"
#include "lumia.h"
#include "tab5_sounds.h"

enum {
    READ_SIZE = 2048,
    PCM_SIZE = 8192,
    TIMEOUT_MS = 2500,
    STREAM_BUFFER_SIZE = 128 * 1024 + 1,
    DEFAULT_PREFILL_SIZE = 32 * 1024,
    PREFILL_MS = 3000,
    PREFILL_TIMEOUT_MS = 12000,
    MAX_STREAM_KBPS = 320,
    BUFFER_WAIT_MS = 40,
    READ_TIMEOUT_MS = 500,
    MAX_READ_TIMEOUTS = 12,
    MAX_REDIRECTS = 4,
    STATUS_MASK = 0xff,
    PLAYBACK_TASK_PRIORITY = 5,
    PLAYBACK_TASK_CORE = 1,
};

typedef struct {
    unsigned token;
    char url[TAB5_RADIO_URL_SIZE];
} play_request_t;

typedef struct {
    esp_audio_simple_dec_type_t codec;
    unsigned bitrate_kbps;
    unsigned metadata_interval;
    unsigned audio_remaining;
    unsigned metadata_remaining;
} stream_headers_t;

typedef struct {
    const play_request_t *request;
    StreamBufferHandle_t buffer;
    uint8_t *network_input;
    atomic_bool cancel;
    atomic_int codec;
    atomic_uint prefill_size;
    // CONNECTING means the reader still owns the HTTP client and stream buffer.
    atomic_int reader_status;
} radio_session_t;

static const char *TAG = "tab5_radio";
static QueueHandle_t requests;
/* A new token invalidates both in-flight audio and status updates from the old stream. */
static atomic_uint playback;
static atomic_int volume = 50;

bool tab5_radio_valid_url(const char *url)
{
    if (strlen(url) >= TAB5_RADIO_URL_SIZE) return false;
    const char *host;
    if (strncmp(url, "https://", 8) == 0) host = url + 8;
    else if (strncmp(url, "http://", 7) == 0) host = url + 7;
    else return false;
    return *host && strcspn(host, "/?#") > 0 && !strpbrk(url, " \t\r\n");
}

void lumia_subject_media_volume_change(int32_t value)
{
    atomic_store(&volume, value);
}

static bool request_is_current(unsigned token)
{
    return (atomic_load(&playback) & ~STATUS_MASK) == token;
}

static void publish_status(unsigned token, tab5_radio_status_t status)
{
    unsigned previous = atomic_load(&playback);
    while ((previous & ~STATUS_MASK) == token &&
           !atomic_compare_exchange_weak(&playback, &previous, token | status)) {}
}

tab5_radio_status_t tab5_radio_status(void)
{
    return atomic_load(&playback) & STATUS_MASK;
}

static esp_err_t receive_header(esp_http_client_event_t *event)
{
    if (event->event_id != HTTP_EVENT_ON_HEADER) return ESP_OK;
    stream_headers_t *headers = event->user_data;
    const char *value = event->header_value;
    if (strcasecmp(event->header_key, "Content-Type") == 0) {
        size_t size = strcspn(value, "; \t");
        if ((size == 10 && strncasecmp(value, "audio/mpeg", size) == 0) ||
            (size == 9 && strncasecmp(value, "audio/mp3", size) == 0)) {
            headers->codec = ESP_AUDIO_SIMPLE_DEC_TYPE_MP3;
        } else if ((size == 9 && strncasecmp(value, "audio/aac", size) == 0) ||
                   (size == 10 && strncasecmp(value, "audio/aacp", size) == 0)) {
            headers->codec = ESP_AUDIO_SIMPLE_DEC_TYPE_AAC;
        }
    } else if (strcasecmp(event->header_key, "icy-br") == 0) {
        unsigned long bitrate = strtoul(value, NULL, 10);
        if (bitrate && bitrate <= MAX_STREAM_KBPS) headers->bitrate_kbps = bitrate;
    } else if (strcasecmp(event->header_key, "icy-metaint") == 0) {
        unsigned long interval = strtoul(value, NULL, 10);
        if (interval <= UINT16_MAX) headers->audio_remaining = headers->metadata_interval = interval;
    }
    return ESP_OK;
}

static bool open_stream(esp_http_client_handle_t http, unsigned token, stream_headers_t *headers)
{
    if (esp_http_client_set_header(http, "Icy-MetaData", "0") != ESP_OK) return false;
    for (int redirects = 0; redirects <= MAX_REDIRECTS && request_is_current(token); redirects++) {
        *headers = (stream_headers_t){0};
        if (esp_http_client_open(http, 0) != ESP_OK || esp_http_client_fetch_headers(http) < 0) return false;
        int response = esp_http_client_get_status_code(http);
        if (response == 200) return true;
        if (response != 301 && response != 302 && response != 303 && response != 307 && response != 308) {
            ESP_LOGW(TAG, "The station returned HTTP %d", response);
            return false;
        }
        if (esp_http_client_close(http) != ESP_OK ||
            esp_http_client_set_redirection(http) != ESP_OK) return false;
    }
    return false;
}

static size_t strip_icy_metadata(stream_headers_t *headers, uint8_t *buffer, size_t len)
{
    if (!headers->metadata_interval) return len;
    size_t offset = 0;
    size_t audio = 0;
    while (offset < len) {
        size_t remaining = len - offset;
        if (headers->metadata_remaining) {
            size_t count = LV_MIN(remaining, headers->metadata_remaining);
            headers->metadata_remaining -= count;
            offset += count;
        } else if (headers->audio_remaining) {
            size_t count = LV_MIN(remaining, headers->audio_remaining);
            memmove(buffer + audio, buffer + offset, count);
            headers->audio_remaining -= count;
            offset += count;
            audio += count;
        } else {
            headers->metadata_remaining = buffer[offset++] * 16;
            headers->audio_remaining = headers->metadata_interval;
        }
    }
    return audio;
}

static esp_audio_simple_dec_type_t sniff_codec(const uint8_t *data, size_t size)
{
    if (size >= 3 && memcmp(data, "ID3", 3) == 0) return ESP_AUDIO_SIMPLE_DEC_TYPE_MP3;
    for (size_t i = 0; i + 3 < size; i++) {
        if (data[i] != 0xff) continue;
        if ((data[i + 1] & 0xf6) == 0xf0 && ((data[i + 2] >> 2) & 15) < 13) {
            return ESP_AUDIO_SIMPLE_DEC_TYPE_AAC;
        }
        if ((data[i + 1] & 0xe0) == 0xe0 && (data[i + 1] & 6) &&
            (data[i + 1] & 0x18) != 8 && (data[i + 2] & 0xf0) != 0xf0 &&
            (data[i + 2] & 0x0c) != 0x0c) return ESP_AUDIO_SIMPLE_DEC_TYPE_MP3;
    }
    return ESP_AUDIO_SIMPLE_DEC_TYPE_NONE;
}

static esp_audio_simple_dec_handle_t open_decoder(esp_audio_simple_dec_type_t type)
{
    esp_aac_dec_cfg_t aac = ESP_AAC_DEC_CONFIG_DEFAULT();
    aac.aac_plus_enable = true;
    esp_audio_simple_dec_cfg_t config = { .dec_type = type };
    if (type == ESP_AUDIO_SIMPLE_DEC_TYPE_AAC) {
        config.dec_cfg = &aac;
        config.cfg_size = sizeof(aac);
    }
    esp_audio_simple_dec_handle_t decoder = NULL;
    return esp_audio_simple_dec_open(&config, &decoder) == ESP_AUDIO_ERR_OK ? decoder : NULL;
}

static bool reader_active(radio_session_t *session)
{
    return request_is_current(session->request->token) && !atomic_load(&session->cancel);
}

static tab5_radio_status_t read_stream(esp_http_client_handle_t http, radio_session_t *session,
                                       stream_headers_t *headers)
{
    const TickType_t wait = pdMS_TO_TICKS(BUFFER_WAIT_MS);
    unsigned timeouts = 0;
    while (reader_active(session)) {
        int count = esp_http_client_read(http, (char *)session->network_input, READ_SIZE);
        if (count == -ESP_ERR_HTTP_EAGAIN && ++timeouts < MAX_READ_TIMEOUTS) continue;
        if (count <= 0) return count == 0 ? TAB5_RADIO_STREAM_ENDED : TAB5_RADIO_CONNECTION_FAILED;
        timeouts = 0;

        size_t size = strip_icy_metadata(headers, session->network_input, count);
        size_t sent = 0;
        while (sent < size && reader_active(session)) {
            sent += xStreamBufferSend(session->buffer, session->network_input + sent, size - sent, wait);
        }
    }
    return TAB5_RADIO_STOPPED;
}

static void stream_reader_task(void *arg)
{
    radio_session_t *session = arg;
    const play_request_t *request = session->request;
    stream_headers_t headers = {0};
    const esp_http_client_config_t config = {
        .url = request->url,
        .timeout_ms = TIMEOUT_MS,
        .buffer_size = READ_SIZE,
        .crt_bundle_attach = esp_crt_bundle_attach,
        .event_handler = receive_header,
        .user_data = &headers,
    };
    esp_http_client_handle_t http = esp_http_client_init(&config);
    tab5_radio_status_t result = TAB5_RADIO_NO_MEMORY;
    if (http) {
        result = TAB5_RADIO_CONNECTION_FAILED;
        if (open_stream(http, request->token, &headers)) {
            atomic_store(&session->codec, headers.codec);
            if (headers.bitrate_kbps) {
                unsigned prefill = headers.bitrate_kbps * PREFILL_MS / 8;
                atomic_store(&session->prefill_size, LV_MAX(READ_SIZE, prefill));
            }
            esp_http_client_set_timeout_ms(http, READ_TIMEOUT_MS);
            publish_status(request->token, TAB5_RADIO_BUFFERING);
            result = read_stream(http, session, &headers);
        }
        esp_http_client_cleanup(http);
    }
    atomic_store(&session->reader_status, result);
    vTaskDelete(NULL);
}

static bool wait_for_prefill(radio_session_t *session)
{
    TickType_t start = xTaskGetTickCount();
    while (request_is_current(session->request->token) &&
           atomic_load(&session->reader_status) == TAB5_RADIO_CONNECTING &&
           xStreamBufferBytesAvailable(session->buffer) < atomic_load(&session->prefill_size)) {
        if (xTaskGetTickCount() - start >= pdMS_TO_TICKS(PREFILL_TIMEOUT_MS)) {
            ESP_LOGW(TAG, "Radio buffer did not fill (%u bytes ready)",
                     (unsigned)xStreamBufferBytesAvailable(session->buffer));
            return false;
        }
        vTaskDelay(pdMS_TO_TICKS(BUFFER_WAIT_MS));
    }
    return true;
}

static tab5_radio_status_t decode_stream(radio_session_t *session, uint8_t *input, uint8_t *pcm)
{
    unsigned token = session->request->token;
    esp_audio_simple_dec_handle_t decoder = NULL;
    bool output_open = false;
    bool buffering = true;
    tab5_radio_status_t result = TAB5_RADIO_STOPPED;
    unsigned undecoded_bytes = 0;

    if (!wait_for_prefill(session)) return TAB5_RADIO_CONNECTION_FAILED;
    while (request_is_current(token)) {
        size_t audio_size = xStreamBufferReceive(session->buffer, input, READ_SIZE,
                                                 pdMS_TO_TICKS(BUFFER_WAIT_MS));
        if (!audio_size) {
            tab5_radio_status_t reader_status = atomic_load(&session->reader_status);
            if (reader_status != TAB5_RADIO_CONNECTING) {
                // The reader may have queued its last bytes as the receive timed out.
                if (xStreamBufferBytesAvailable(session->buffer)) continue;
                result = reader_status;
                break;
            }
            if (output_open) ESP_LOGW(TAG, "Radio buffer ran out of data");
            publish_status(token, TAB5_RADIO_BUFFERING);
            buffering = true;
            if (!wait_for_prefill(session)) {
                result = TAB5_RADIO_CONNECTION_FAILED;
                break;
            }
            continue;
        }
        if (!decoder) {
            esp_audio_simple_dec_type_t codec = atomic_load(&session->codec);
            if (!codec) codec = sniff_codec(input, audio_size);
            decoder = open_decoder(codec);
            if (!decoder) {
                result = TAB5_RADIO_UNSUPPORTED;
                break;
            }
        }

        esp_audio_simple_dec_raw_t raw = { .buffer = input, .len = audio_size };
        while (raw.len && request_is_current(token)) {
            esp_audio_simple_dec_out_t frame = { .buffer = pcm, .len = PCM_SIZE };
            raw.consumed = 0;
            esp_audio_err_t error = esp_audio_simple_dec_process(decoder, &raw, &frame);
            if (error != ESP_AUDIO_ERR_OK || raw.consumed > raw.len ||
                (!raw.consumed && !frame.decoded_size)) {
                ESP_LOGW(TAG, "Audio decode failed (%d)", error);
                result = TAB5_RADIO_UNSUPPORTED;
                goto finished;
            }
            raw.buffer += raw.consumed;
            raw.len -= raw.consumed;
            if (!frame.decoded_size) continue;
            if (!output_open) {
                esp_audio_simple_dec_info_t info = {0};
                if (esp_audio_simple_dec_get_info(decoder, &info) != ESP_AUDIO_ERR_OK ||
                    info.bits_per_sample != 16 || (info.channel != 1 && info.channel != 2) ||
                    !tab5_media_open(info.sample_rate, info.channel)) {
                    result = TAB5_RADIO_AUDIO_FAILED;
                    goto finished;
                }
                output_open = true;
            }
            if (request_is_current(token) && !tab5_media_write(pcm, frame.decoded_size, atomic_load(&volume))) {
                result = TAB5_RADIO_AUDIO_FAILED;
                goto finished;
            }
            if (buffering) {
                publish_status(token, TAB5_RADIO_PLAYING);
                buffering = false;
            }
        }
        if (!output_open) {
            undecoded_bytes += audio_size;
            if (undecoded_bytes >= 64 * 1024) {
                result = TAB5_RADIO_UNSUPPORTED;
                break;
            }
        }
    }

finished:
    if (output_open) tab5_media_close();
    if (decoder) esp_audio_simple_dec_close(decoder);
    return result;
}

static tab5_radio_status_t stream_station(const play_request_t *request)
{
    // Keep compressed audio in PSRAM so the jitter buffer covers seconds of playback.
    uint8_t *buffer = heap_caps_malloc(2 * READ_SIZE + PCM_SIZE + STREAM_BUFFER_SIZE,
                                       MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!buffer) return TAB5_RADIO_NO_MEMORY;
    StaticStreamBuffer_t stream_storage;
    radio_session_t session = {
        .request = request,
        .buffer = xStreamBufferCreateStatic(STREAM_BUFFER_SIZE, 1,
                                             buffer + 2 * READ_SIZE + PCM_SIZE, &stream_storage),
        .network_input = buffer,
        .prefill_size = DEFAULT_PREFILL_SIZE,
        .reader_status = TAB5_RADIO_CONNECTING,
    };
    tab5_radio_status_t result = TAB5_RADIO_NO_MEMORY;
    if (session.buffer) {
        if (xTaskCreate(stream_reader_task, "radio_reader", 8192, &session, 3, NULL) == pdPASS) {
            result = decode_stream(&session, buffer + READ_SIZE, buffer + 2 * READ_SIZE);
            atomic_store(&session.cancel, true);
            while (atomic_load(&session.reader_status) == TAB5_RADIO_CONNECTING) {
                vTaskDelay(pdMS_TO_TICKS(BUFFER_WAIT_MS));
            }
        }
        vStreamBufferDelete(session.buffer);
    }
    heap_caps_free(buffer);
    return result;
}

static void radio_task(void *arg)
{
    (void)arg;
    const bool codecs_ready = esp_mp3_dec_register() == ESP_AUDIO_ERR_OK &&
                             esp_aac_dec_register() == ESP_AUDIO_ERR_OK;
    play_request_t request;
    for (;;) {
        if (xQueueReceive(requests, &request, portMAX_DELAY) == pdTRUE && request_is_current(request.token)) {
            tab5_radio_status_t result = codecs_ready ? stream_station(&request) : TAB5_RADIO_UNSUPPORTED;
            publish_status(request.token, result);
        }
    }
}

bool tab5_radio_play(const char *url)
{
    if (!tab5_radio_valid_url(url)) return false;
    if (!requests) {
        requests = xQueueCreate(1, sizeof(play_request_t));
        if (!requests) return false;
        if (xTaskCreatePinnedToCore(radio_task, "tab5_radio", 8192, NULL,
                                    PLAYBACK_TASK_PRIORITY, NULL, PLAYBACK_TASK_CORE) != pdPASS) {
            vQueueDelete(requests);
            requests = NULL;
            return false;
        }
    }
    play_request_t request = {
        .token = (atomic_load(&playback) & ~STATUS_MASK) + STATUS_MASK + 1,
    };
    strlcpy(request.url, url, sizeof(request.url));
    atomic_store(&playback, request.token | TAB5_RADIO_CONNECTING);
    xQueueOverwrite(requests, &request);
    return true;
}

void tab5_radio_stop(void)
{
    unsigned token = (atomic_load(&playback) & ~STATUS_MASK) + STATUS_MASK + 1;
    atomic_store(&playback, token | TAB5_RADIO_STOPPED);
}
