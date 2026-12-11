#include "tab5_nearby_chat.h"

#include <stdatomic.h>
#include <string.h>

#include "bsp/esp-bsp.h"
#include "chat_wire.h"
#include "custom/messages_screen/messages_screen.h"
#include "esp_hosted_misc.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

typedef struct {
    uint8_t kind;
    uint8_t session;
    uint8_t sequence;
    char text[CHAT_TEXT_BYTES + 1];
} chat_event_t;

static QueueHandle_t events;
static QueueHandle_t outgoing;
static atomic_bool requested;
static uint8_t session;
static uint8_t sequence;
static bool active;
static bool starting;
static bool ready;
static bool sending;
static TickType_t request_started;
static char pending_text[CHAT_TEXT_BYTES + 1];
static const char *TAG = "nearby_chat";

static void publish(const char *status, bool can_send)
{
    if (bsp_display_lock(0)) {
        lumia_messages_nearby_status(status, can_send);
        bsp_display_unlock();
    }
}

/* Reject malformed UTF-8 and binary frames before passing radio data to LVGL. */
static bool valid_text(const uint8_t *text, size_t size)
{
    for (size_t i = 0; i < size;) {
        uint8_t first = text[i++];
        if ((first >= 0x20 && first <= 0x7e) || first == '\n' || first == '\r' || first == '\t') continue;
        if (first < 0xc2 || first > 0xf4) return false;
        size_t extra = first < 0xe0 ? 1 : first < 0xf0 ? 2 : 3;
        if (size - i < extra) return false;
        uint8_t second = text[i];
        if ((first == 0xe0 && second < 0xa0) || (first == 0xed && second >= 0xa0) ||
            (first == 0xf0 && second < 0x90) || (first == 0xf4 && second >= 0x90)) return false;
        for (size_t end = i + extra; i < end; ++i) {
            if ((text[i] & 0xc0) != 0x80) return false;
        }
    }
    return size > 0;
}

static void receive_event(uint32_t id, const uint8_t *data, size_t size, void *context)
{
    (void)id;
    (void)context;
    if (size < CHAT_HEADER_BYTES || size > sizeof(chat_packet_t)) return;
    const chat_packet_t *packet = (const void *)data;
    chat_event_t event = { .kind = packet->kind, .session = packet->session, .sequence = packet->sequence };
    if (packet->kind == CHAT_RECEIVED) {
        size_t length = size - CHAT_HEADER_BYTES;
        if (!valid_text(packet->text, length)) return;
        memcpy(event.text, packet->text, length);
        xQueueSend(events, &event, 0);
    } else if (size == CHAT_HEADER_BYTES) {
        xQueueSendToFront(events, &event, 0);
    }
}

static void request_chat(bool open)
{
    atomic_store(&requested, open);
}

static bool queue_message(const char *text)
{
    char copy[CHAT_TEXT_BYTES + 1] = {0};
    size_t size = strlen(text);
    if (size > CHAT_TEXT_BYTES || !valid_text((const uint8_t *)text, size)) return false;
    memcpy(copy, text, size + 1);
    return xQueueSend(outgoing, copy, 0) == pdTRUE;
}

void tab5_nearby_chat_init(void)
{
    events = xQueueCreate(8, sizeof(chat_event_t));
    outgoing = xQueueCreate(1, sizeof(pending_text));
    if (events && outgoing) {
        lumia_messages_set_nearby_handler(request_chat, queue_message, CHAT_TEXT_BYTES);
    } else {
        if (events) vQueueDelete(events);
        if (outgoing) vQueueDelete(outgoing);
    }
}

bool tab5_nearby_chat_requested(void)
{
    return atomic_load(&requested);
}

bool tab5_nearby_chat_start(bool connected)
{
    publish("Starting Nearby Chat…", false);
    xQueueReset(events);
    xQueueReset(outgoing);
    esp_err_t result = esp_hosted_register_custom_callback(CHAT_RPC_EVENT, receive_event, NULL);
    if (result != ESP_OK) {
        ESP_LOGW(TAG, "Could not register chat events: %s (0x%x)", esp_err_to_name(result), (unsigned)result);
        publish("Nearby Chat could not register radio events.", false);
        return false;
    }
    chat_packet_t start = { .kind = connected ? CHAT_START_ON_WIFI : CHAT_START, .session = ++session };
    result = esp_hosted_send_custom_data(CHAT_RPC_REQUEST, (const uint8_t *)&start, CHAT_HEADER_BYTES);
    if (result != ESP_OK) {
        esp_hosted_register_custom_callback(CHAT_RPC_EVENT, NULL, NULL);
        ESP_LOGW(TAG, "C6 rejected the chat start request: %s (0x%x)", esp_err_to_name(result), (unsigned)result);
        publish(result == ESP_ERR_NOT_FOUND || result == ESP_ERR_NOT_SUPPORTED ?
                "Install the chat-enabled ESP32-C6 firmware." :
                "C6 chat request failed. See the Lumi5 serial log.", false);
        return false;
    }
    active = true;
    starting = true;
    request_started = xTaskGetTickCount();
    return true;
}

void tab5_nearby_chat_stop(void)
{
    if (!active) return;
    chat_packet_t stop = { .kind = CHAT_STOP, .session = session };
    esp_hosted_send_custom_data(CHAT_RPC_REQUEST, (const uint8_t *)&stop, CHAT_HEADER_BYTES);
    esp_hosted_register_custom_callback(CHAT_RPC_EVENT, NULL, NULL);
    active = starting = ready = sending = false;
    publish("Starting Nearby Chat…", false);
}

void tab5_nearby_chat_radio_failed(esp_err_t reason)
{
    ESP_LOGW(TAG, "Could not start the Wi-Fi radio: %s (0x%x)", esp_err_to_name(reason), (unsigned)reason);
    publish("The Tab5 Wi-Fi radio could not start.", false);
}

void tab5_nearby_chat_wait_for_wifi(void)
{
    publish("Waiting for Wi-Fi to finish connecting or scanning…", false);
}

void tab5_nearby_chat_channel_mismatch(unsigned channel)
{
    char status[128];
    if (channel) {
        lv_snprintf(status, sizeof(status),
                    "Wi-Fi is connected on channel %u. Nearby Chat requires channel %u.",
                    channel, (unsigned)CHAT_CHANNEL);
    } else {
        lv_snprintf(status, sizeof(status),
                    "Wi-Fi channel is unknown. Nearby Chat requires channel %u.", (unsigned)CHAT_CHANNEL);
    }
    publish(status, false);
}

static void show_message(const char *text, bool received)
{
    if (bsp_display_lock(0)) {
        lumia_messages_nearby_message(text, received);
        bsp_display_unlock();
    }
}

bool tab5_nearby_chat_poll(void)
{
    if (!active) return false;
    chat_event_t event;
    for (unsigned i = 0; i < 8 && xQueueReceive(events, &event, 0) == pdTRUE; i++) {
        if (event.session != session) continue;
        if (event.kind == CHAT_READY && starting) {
            starting = false;
            ready = true;
            publish("Public broadcast · Channel 1", true);
        } else if (event.kind == CHAT_UNAVAILABLE && starting) {
            tab5_nearby_chat_stop();
            ESP_LOGW(TAG, "C6 accepted the request but could not start ESP-NOW");
            publish("C6 could not start ESP-NOW. See the radio serial log.", false);
            return false;
        } else if (event.kind == CHAT_RECEIVED && ready) {
            show_message(event.text, true);
        } else if ((event.kind == CHAT_SENT || event.kind == CHAT_SEND_FAILED) &&
                   sending && event.sequence == sequence) {
            sending = false;
            if (event.kind == CHAT_SENT) show_message(pending_text, false);
            publish(event.kind == CHAT_SENT ? "Public broadcast · Channel 1" :
                    "Broadcast failed. Tap Send to retry.", true);
        }
    }
    if ((starting || sending) && xTaskGetTickCount() - request_started > pdMS_TO_TICKS(1800)) {
        if (starting) {
            tab5_nearby_chat_stop();
            ESP_LOGW(TAG, "C6 accepted the request but sent no chat startup event");
            publish("No chat reply from the C6. Check for matching P4 and C6 images.", false);
            return false;
        }
        publish("Broadcast result unknown. Tap Send to retry.", true);
        sending = false;
    }
    if (!ready || sending || xQueueReceive(outgoing, pending_text, 0) != pdTRUE) return true;
    size_t size = strlen(pending_text);
    chat_packet_t send = { .kind = CHAT_SEND, .session = session, .sequence = ++sequence };
    memcpy(send.text, pending_text, size);
    request_started = xTaskGetTickCount();
    sending = esp_hosted_send_custom_data(CHAT_RPC_REQUEST, (const uint8_t *)&send,
                                          CHAT_HEADER_BYTES + size) == ESP_OK;
    if (!sending) publish("Broadcast failed. Tap Send to retry.", true);
    return true;
}
