#include <stddef.h>
#include <string.h>

#include "chat_wire.h"
#include "esp_err.h"
#include "esp_hosted_coprocessor.h"
#include "esp_hosted_peer_data.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "espnow.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "nvs_flash.h"

typedef struct {
    chat_packet_t packet;
    size_t size;
} chat_event_t;

static QueueHandle_t events;
static portMUX_TYPE session_lock = portMUX_INITIALIZER_UNLOCKED;
static bool listening;
static uint8_t session;
static bool initialized;
static wifi_ps_type_t previous_power_save;

static void set_session(bool active, uint8_t id)
{
    portENTER_CRITICAL(&session_lock);
    listening = active;
    session = id;
    portEXIT_CRITICAL(&session_lock);
}

static esp_err_t receive_message(uint8_t *source, void *data, size_t size, wifi_pkt_rx_ctrl_t *info)
{
    (void)source;
    if (!data || size == 0 || size > CHAT_TEXT_BYTES) return ESP_ERR_INVALID_SIZE;
    if (!info || info->channel != CHAT_CHANNEL) return ESP_OK;
    chat_event_t event = { .packet.kind = CHAT_RECEIVED, .size = CHAT_HEADER_BYTES + size };
    portENTER_CRITICAL(&session_lock);
    bool active = listening;
    event.packet.session = session;
    portEXIT_CRITICAL(&session_lock);
    if (!active) return ESP_OK;
    memcpy(event.packet.text, data, size);
    return xQueueSend(events, &event, 0) == pdTRUE ? ESP_OK : ESP_ERR_NO_MEM;
}

static void forward_messages(void *arg)
{
    (void)arg;
    chat_event_t event;
    while (xQueueReceive(events, &event, portMAX_DELAY) == pdTRUE) {
        esp_hosted_send_custom_data(CHAT_RPC_EVENT, (const uint8_t *)&event.packet, event.size);
    }
    vTaskDelete(NULL);
}

static void stop_chat(void)
{
    set_session(false, 0);
    if (initialized) {
        espnow_deinit();
        esp_wifi_set_ps(previous_power_save);
        initialized = false;
    }
}

static esp_err_t start_chat(uint8_t id, bool connected)
{
    stop_chat();
    wifi_ap_record_t ap;
    esp_err_t result = esp_wifi_sta_get_ap_info(&ap);
    if (result == ESP_OK) {
        if (ap.primary != CHAT_CHANNEL) return ESP_ERR_INVALID_STATE;
    } else {
        if (connected || result != ESP_ERR_WIFI_NOT_CONNECT) return result;
        result = esp_wifi_set_channel(CHAT_CHANNEL, WIFI_SECOND_CHAN_NONE);
        if (result != ESP_OK) return result;
    }
    result = esp_wifi_get_ps(&previous_power_save);
    if (result != ESP_OK) return result;
    result = esp_wifi_set_ps(WIFI_PS_NONE);
    if (result != ESP_OK) return result;

    espnow_config_t config = ESPNOW_INIT_CONFIG_DEFAULT();
    config.forward_enable = false;
    result = espnow_init(&config);
    if (result != ESP_OK) {
        esp_wifi_set_ps(previous_power_save);
        return result;
    }
    initialized = true;
    result = espnow_set_config_for_data_type(ESPNOW_DATA_TYPE_DATA, true, receive_message);
    if (result == ESP_OK) set_session(true, id);
    else stop_chat();
    return result;
}

static void handle_request(uint32_t id, const uint8_t *data, size_t size, void *context)
{
    (void)id;
    (void)context;
    if (size < CHAT_HEADER_BYTES || size > sizeof(chat_packet_t)) return;
    const chat_packet_t *request = (const void *)data;
    chat_packet_t reply = { .session = request->session, .sequence = request->sequence };
    switch (request->kind) {
    case CHAT_START:
    case CHAT_START_ON_WIFI: {
        if (size != CHAT_HEADER_BYTES) return;
        esp_err_t result = start_chat(request->session, request->kind == CHAT_START_ON_WIFI);
        if (result != ESP_OK) {
            ESP_LOGW("nearby_chat", "Could not start ESP-NOW: %s (0x%x)",
                     esp_err_to_name(result), (unsigned)result);
        }
        reply.kind = result == ESP_OK ? CHAT_READY : CHAT_UNAVAILABLE;
        break;
    }
    case CHAT_STOP:
        if (size == CHAT_HEADER_BYTES && initialized && request->session == session) stop_chat();
        return;
    case CHAT_SEND: {
        if (size == CHAT_HEADER_BYTES) return;
        espnow_frame_head_t frame = ESPNOW_FRAME_CONFIG_DEFAULT();
        frame.channel = ESPNOW_CHANNEL_CURRENT;
        frame.broadcast = true;
        frame.retransmit_count = 3;
        esp_err_t result = ESP_ERR_INVALID_STATE;
        uint8_t primary;
        wifi_second_chan_t secondary;
        if (initialized && request->session == session &&
            esp_wifi_get_channel(&primary, &secondary) == ESP_OK && primary == CHAT_CHANNEL) {
            result = espnow_send(ESPNOW_DATA_TYPE_DATA, ESPNOW_ADDR_BROADCAST, request->text,
                                 size - CHAT_HEADER_BYTES, &frame, pdMS_TO_TICKS(500));
        }
        reply.kind = result == ESP_OK ? CHAT_SENT : CHAT_SEND_FAILED;
        break;
    }
    default:
        return;
    }
    esp_hosted_send_custom_data(CHAT_RPC_EVENT, (const uint8_t *)&reply, CHAT_HEADER_BYTES);
}

void app_main(void)
{
    esp_err_t result = nvs_flash_init();
    if (result == ESP_ERR_NVS_NO_FREE_PAGES || result == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        result = nvs_flash_init();
    }
    ESP_ERROR_CHECK(result);
    events = xQueueCreate(8, sizeof(chat_event_t));
    if (!events || xTaskCreate(forward_messages, "nearby_rx", 3072, NULL, 4, NULL) != pdPASS) {
        ESP_LOGE("nearby_chat", "Could not start the chat event worker");
    } else {
        ESP_ERROR_CHECK(esp_hosted_register_custom_callback(CHAT_RPC_REQUEST, handle_request, NULL));
    }
    ESP_ERROR_CHECK(esp_hosted_coprocessor_init());
}
