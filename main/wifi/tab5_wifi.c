#include "tab5_wifi.h"

#include <stdatomic.h>
#include <string.h>

#include "bsp/esp-bsp.h"
#include "chat_wire.h"
#include "custom/settings_screen/settings_screen.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "esp_wifi_default.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "lumia.h"
#include "nvs.h"
#include "tab5_nearby_chat.h"
#include "tab5_wifi_ui.h"

enum {
    PROFILE_LIMIT = 16,
    PROFILE_VERSION = 1,
    CONNECT_TIMEOUT_MS = 20000,
    UNLINK_TIMEOUT_MS = 2000,
    SCAN_TIMEOUT_MS = 12000,
    RETRY_INITIAL_MS = 2000,
    RETRY_MAX_MS = 30000,
};

typedef struct {
    tab5_wifi_network_t network;
    char password[WIFI_PASSWORD_SIZE];
} wifi_profile_t;

typedef enum {
    MSG_UPDATE, MSG_SCAN, MSG_SELECT, MSG_PASSWORD, MSG_SCAN_DONE, MSG_DISCONNECTED, MSG_GOT_IP,
    MSG_C6_CALL,
} wifi_message_type_t;

typedef struct {
    esp_err_t (*run)(void *);
    void *arg;
    bool exclusive;
    SemaphoreHandle_t done;
    esp_err_t result;
} c6_call_t;

typedef struct {
    wifi_message_type_t type;
    union {
        wifi_profile_t profile;
        c6_call_t *c6_call;
    };
} wifi_message_t;

typedef enum { WIFI_IDLE, WIFI_UNLINKING, WIFI_CONNECTING, WIFI_CONNECTED, WIFI_RETRY_WAIT } wifi_phase_t;
typedef enum { CHAT_CLOSED, CHAT_OFFLINE, CHAT_CONNECTED } chat_mode_t;

static const char *TAG = "tab5_wifi";

int __real_esp_hosted_init(void);

int __wrap_esp_hosted_init(void)
{
    // ESP-Hosted 2.12.4 calls this from a global constructor, before
    // FreeRTOS adds the startup RAM to the DMA-capable heap.
    // Initialize explicitly from the Wi-Fi worker once the radio is powered.
    return ESP_OK;
}

static QueueHandle_t messages;
static atomic_bool enabled_requested;
static atomic_bool espnow_requested;
static bool enabled;
static bool last_enabled_request;
static bool initialized;
static bool radio_started;
static bool scanning;
static bool scan_requested;
static TickType_t scan_started;
static wifi_phase_t phase;
static uint8_t connected_channel;
static TickType_t channel_checked;
static chat_mode_t chat_mode;
static bool chat_active;
static TickType_t phase_started;
static unsigned retry_delay_ms;
static wifi_profile_t target;
static char connected_name[WIFI_NAME_SIZE];
static nvs_handle_t nvs;
static bool storage_ready;
static bool profiles_dirty;
static struct {
    uint32_t version;
    uint32_t count;
    wifi_profile_t items[PROFILE_LIMIT];
} profiles = { .version = PROFILE_VERSION };

static bool same_network(const tab5_wifi_network_t *a, const tab5_wifi_network_t *b)
{
    return a->open == b->open && strcmp(a->name, b->name) == 0;
}

static int profile_index(const tab5_wifi_network_t *network)
{
    for (unsigned i = 0; i < profiles.count; i++) {
        if (same_network(network, &profiles.items[i].network)) return i;
    }
    return -1;
}

static void load_profiles(void)
{
    storage_ready = nvs_open("wifi_profiles", NVS_READWRITE, &nvs) == ESP_OK;
    if (!storage_ready) return;
    size_t size = sizeof(profiles);
    esp_err_t result = nvs_get_blob(nvs, "networks", &profiles, &size);
    bool valid = result == ESP_OK && size == sizeof(profiles) &&
                 profiles.version == PROFILE_VERSION && profiles.count <= PROFILE_LIMIT;
    for (unsigned i = 0; valid && i < profiles.count; i++) {
        wifi_profile_t *profile = &profiles.items[i];
        valid = profile->network.name[0] &&
                memchr(profile->network.name, '\0', sizeof(profile->network.name)) &&
                memchr(profile->password, '\0', sizeof(profile->password));
    }
    if (!valid) {
        memset(&profiles, 0, sizeof(profiles));
        profiles.version = PROFILE_VERSION;
    }
}

static bool save_profiles(void)
{
    if (!profiles_dirty) return true;
    if (!storage_ready) return false;
    esp_err_t result = nvs_set_blob(nvs, "networks", &profiles, sizeof(profiles));
    if (result == ESP_OK) result = nvs_commit(nvs);
    if (result != ESP_OK) ESP_LOGW(TAG, "Could not save Wi-Fi profiles (%s)", esp_err_to_name(result));
    profiles_dirty = result != ESP_OK;
    return !profiles_dirty;
}

static bool remember_network(void)
{
    int index = profile_index(&target.network);
    if (index == 0 && strcmp(profiles.items[0].password, target.password) == 0) return save_profiles();
    if (index < 0) {
        if (profiles.count < PROFILE_LIMIT) profiles.count++;
        index = profiles.count - 1;
    }
    memmove(&profiles.items[1], &profiles.items[0], index * sizeof(profiles.items[0]));
    profiles.items[0] = target;
    profiles_dirty = true;
    return save_profiles();
}

static void publish_status(const char *status)
{
    if (!bsp_display_lock(0)) return;
    lv_subject_copy_string(sb_wifi_connected_name, connected_name);
    lv_subject_set_int(sb_wifi_connected, connected_name[0] != '\0');
    tab5_wifi_ui_status(status);
    bsp_display_unlock();
}

static void publish_results(const tab5_wifi_network_t *results, unsigned count, const char *status)
{
    if (!bsp_display_lock(0)) return;
    tab5_wifi_ui_status(status);
    tab5_wifi_ui_results(results, count);
    bsp_display_unlock();
}

static void schedule_retry(const char *status)
{
    phase = WIFI_RETRY_WAIT;
    phase_started = xTaskGetTickCount();
    retry_delay_ms = retry_delay_ms ? LV_MIN(retry_delay_ms * 2, RETRY_MAX_MS) : RETRY_INITIAL_MS;
    connected_name[0] = '\0';
    publish_status(status);
}

static void connect_target(void)
{
    wifi_config_t config = {0};
    memcpy(config.sta.ssid, target.network.name, strlen(target.network.name));
    memcpy(config.sta.password, target.password, strlen(target.password));
    config.sta.threshold.authmode = target.network.open ? WIFI_AUTH_OPEN : WIFI_AUTH_WPA_PSK;
    config.sta.pmf_cfg.capable = true;
    config.sta.failure_retry_cnt = 2;
    esp_err_t result = esp_wifi_set_config(WIFI_IF_STA, &config);
    if (result == ESP_OK) result = esp_wifi_connect();
    if (result != ESP_OK) {
        ESP_LOGW(TAG, "Wi-Fi connect request failed (%s)", esp_err_to_name(result));
        schedule_retry("Could not connect. Retrying…");
        return;
    }
    phase = WIFI_CONNECTING;
    phase_started = xTaskGetTickCount();
}

static void request_connection(const wifi_profile_t *profile)
{
    if (!enabled || scanning) return;
    bool same_profile = same_network(&profile->network, &target.network) &&
                        strcmp(profile->password, target.password) == 0;
    if (same_profile && (phase == WIFI_CONNECTED || phase == WIFI_CONNECTING || phase == WIFI_UNLINKING)) return;
    bool unlink = phase == WIFI_CONNECTED || phase == WIFI_CONNECTING;
    target = *profile;
    retry_delay_ms = 0;
    remember_network();
    publish_status("Connecting…");
    if (phase == WIFI_UNLINKING) return;
    if (unlink && esp_wifi_disconnect() == ESP_OK) {
        phase = WIFI_UNLINKING;
        phase_started = xTaskGetTickCount();
    } else {
        connected_name[0] = '\0';
        connect_target();
    }
}

static void select_network(const tab5_wifi_network_t *network)
{
    if (!enabled || scanning || phase == WIFI_CONNECTING || phase == WIFI_UNLINKING) return;
    int index = profile_index(network);
    if (index >= 0) {
        request_connection(&profiles.items[index]);
    } else if (network->open) {
        wifi_profile_t profile = { .network = *network };
        request_connection(&profile);
    } else if (bsp_display_lock(0)) {
        if (atomic_load(&enabled_requested)) tab5_wifi_ui_password(network);
        bsp_display_unlock();
    }
}

static void collect_scan(void)
{
    // Keep remote API allocations and results bounded, and show each SSID once per security type.
    static wifi_ap_record_t records[WIFI_SCAN_LIMIT];
    tab5_wifi_network_t results[WIFI_SCAN_LIMIT];
    uint16_t count = WIFI_SCAN_LIMIT;
    esp_err_t result = esp_wifi_scan_get_ap_records(&count, records);
    scanning = false;
    if (result != ESP_OK) {
        esp_wifi_clear_ap_list();
        publish_results(NULL, 0, "Could not read scan results.");
        return;
    }

    unsigned used = 0;
    for (unsigned i = 0; i < count && i < WIFI_SCAN_LIMIT; i++) {
        if (!records[i].ssid[0]) continue;
        tab5_wifi_network_t network = { .open = records[i].authmode == WIFI_AUTH_OPEN };
        memcpy(network.name, records[i].ssid, sizeof(network.name) - 1);
        unsigned j = 0;
        while (j < used && !same_network(&network, &results[j])) j++;
        if (j == used) results[used++] = network;
    }
    publish_results(results, used, used ? "Select a network to connect." : "No networks found.");
}

static void scan_networks(void)
{
    if (!enabled || scanning || phase == WIFI_CONNECTING || phase == WIFI_UNLINKING) return;
    publish_results(NULL, 0, "Scanning for networks…");
    esp_err_t result = esp_wifi_scan_start(NULL, false);
    if (result != ESP_OK) {
        publish_status("Could not start Wi-Fi scan.");
        return;
    }
    scanning = true;
    scan_started = xTaskGetTickCount();
}

static void wifi_event(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    (void)arg;
    wifi_message_t message = {0};
    if (base == WIFI_EVENT && id == WIFI_EVENT_SCAN_DONE) {
        message.type = MSG_SCAN_DONE;
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        message.type = MSG_DISCONNECTED;
        const wifi_event_sta_disconnected_t *details = data;
        if (details) memcpy(message.profile.network.name, details->ssid,
                            LV_MIN(details->ssid_len, WIFI_NAME_SIZE - 1));
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        message.type = MSG_GOT_IP;
    } else {
        return;
    }
    xQueueSend(messages, &message, 0);
}

static esp_err_t initialize_radio(void)
{
    if (initialized) return ESP_OK;
    esp_err_t result = bsp_feature_enable(BSP_FEATURE_WIFI, true);
    if (result != ESP_OK) return result;
    vTaskDelay(pdMS_TO_TICKS(100));
    result = __real_esp_hosted_init();
    if (result != ESP_OK) return result;
    wifi_init_config_t config = WIFI_INIT_CONFIG_DEFAULT();
    config.nvs_enable = 0;
    result = esp_wifi_init(&config);
    if (result != ESP_OK) return result;
    result = esp_wifi_set_storage(WIFI_STORAGE_RAM);
    if (result == ESP_OK) result = esp_wifi_set_mode(WIFI_MODE_STA);
    if (result != ESP_OK) {
        esp_wifi_deinit();
        return result;
    }
    initialized = true;
    return ESP_OK;
}

static esp_err_t start_radio(void)
{
    if (radio_started) return ESP_OK;
    esp_err_t result = initialize_radio();
    if (result == ESP_OK) result = esp_wifi_start();
    radio_started = result == ESP_OK;
    return result;
}

static void stop_radio(void)
{
    if (!radio_started) return;
    if (esp_wifi_stop() == ESP_OK) radio_started = false;
}

static void set_wifi_enabled(bool requested)
{
    if (requested == enabled) return;
    if (!requested) {
        enabled = false;
        phase = WIFI_IDLE;
        scanning = false;
        scan_requested = false;
        connected_name[0] = '\0';
        memset(&target, 0, sizeof(target));
        tab5_nearby_chat_stop();
        chat_active = false;
        chat_mode = CHAT_CLOSED;
        stop_radio();
        if (!atomic_load(&espnow_requested)) tab5_nearby_chat_disabled();
        publish_results(NULL, 0, "Scan for nearby networks.");
        publish_status("Wi-Fi is off.");
        return;
    }

    publish_status("Starting Wi-Fi…");
    esp_err_t result = start_radio();
    if (result != ESP_OK) {
        ESP_LOGW(TAG, "Could not start Wi-Fi (%s)", esp_err_to_name(result));
        publish_status("Wi-Fi could not start. Scan to retry.");
        return;
    }
    enabled = true;
    publish_status("Scan for nearby networks.");
    if (profiles.count) request_connection(&profiles.items[0]);
}

static void handle_disconnect(const char *ssid)
{
    if (phase == WIFI_UNLINKING) {
        connected_name[0] = '\0';
        publish_status("Connecting…");
        connect_target();
    } else if ((!ssid[0] || strcmp(ssid, target.network.name) == 0) && phase == WIFI_CONNECTING) {
        schedule_retry("Could not connect. Retrying…");
    } else if ((!ssid[0] || strcmp(ssid, connected_name) == 0) && phase == WIFI_CONNECTED) {
        schedule_retry("Disconnected. Reconnecting…");
    }
}

static void handle_got_ip(void)
{
    if (phase != WIFI_CONNECTING) return;
    wifi_ap_record_t record;
    if (esp_wifi_sta_get_ap_info(&record) != ESP_OK ||
        strncmp((const char *)record.ssid, target.network.name, WIFI_NAME_SIZE) != 0) return;
    phase = WIFI_CONNECTED;
    connected_channel = record.primary;
    channel_checked = xTaskGetTickCount();
    retry_delay_ms = 0;
    memcpy(connected_name, target.network.name, sizeof(connected_name));
    publish_status(remember_network() ? "Connected." : "Connected, but the network could not be saved.");
}

static bool wifi_on_chat_channel(void)
{
    return enabled && phase == WIFI_CONNECTED && connected_channel == CHAT_CHANNEL;
}

static void prioritize_espnow(void)
{
    if (!atomic_load(&espnow_requested)) return;

    scan_requested = false;
    if (scanning) {
        scanning = false;
        esp_wifi_scan_stop();
        esp_wifi_clear_ap_list();
        publish_results(NULL, 0, "Turn off ESP-NOW to scan for networks.");
    }
    if (phase == WIFI_CONNECTED) {
        TickType_t now = xTaskGetTickCount();
        if (now - channel_checked >= pdMS_TO_TICKS(3000)) {
            wifi_ap_record_t record;
            channel_checked = now;
            if (esp_wifi_sta_get_ap_info(&record) == ESP_OK) connected_channel = record.primary;
        }
    }
    if (wifi_on_chat_channel() || (!enabled && !atomic_load(&enabled_requested))) return;

    if (!bsp_display_lock(0)) return;
    bool espnow_enabled = lv_subject_get_int(sb_system_espnow_enabled) != 0;
    if (espnow_enabled) lv_subject_set_int(sb_system_wifi_enabled, 0);
    bsp_display_unlock();
    if (espnow_enabled) {
        set_wifi_enabled(false);
        last_enabled_request = false;
        publish_status("Wi-Fi is off while ESP-NOW uses channel 1.");
    }
}

static void service_chat(void)
{
    static bool was_open;
    bool open = tab5_nearby_chat_requested();
    bool reopened = open && !was_open;
    was_open = open;
    bool espnow_enabled = atomic_load(&espnow_requested);
    chat_mode_t desired = !espnow_enabled ? CHAT_CLOSED :
                          wifi_on_chat_channel() ? CHAT_CONNECTED : CHAT_OFFLINE;
    if (desired != chat_mode || (reopened && espnow_enabled && !chat_active)) {
        tab5_nearby_chat_stop();
        chat_active = false;
        chat_mode = desired;
        switch (desired) {
        case CHAT_CLOSED:
            if (!enabled) stop_radio();
            tab5_nearby_chat_disabled();
            break;
        case CHAT_OFFLINE:
        case CHAT_CONNECTED: {
            esp_err_t result = start_radio();
            if (result == ESP_OK) {
                chat_active = tab5_nearby_chat_start(desired == CHAT_CONNECTED);
            } else {
                tab5_nearby_chat_radio_failed(result);
            }
            if (!chat_active) {
                if (!enabled) stop_radio();
            }
            break;
        }
        }
    }
    if (chat_active && !tab5_nearby_chat_poll()) {
        chat_active = false;
        if (!enabled) stop_radio();
    }
}

static void handle_c6_call(c6_call_t *call)
{
    if (call->exclusive) {
        set_wifi_enabled(false);
        tab5_nearby_chat_stop();
        chat_active = false;
        chat_mode = CHAT_CLOSED;
        stop_radio();
    }
    call->result = initialize_radio();
    if (call->result == ESP_OK) call->result = call->run(call->arg);
    if (call->exclusive && !atomic_load(&espnow_requested)) {
        set_wifi_enabled(atomic_load(&enabled_requested));
    }
    xSemaphoreGive(call->done);
}

static void wifi_worker(void *arg)
{
    (void)arg;
    load_profiles();
    tab5_nearby_chat_disabled();
    for (;;) {
        wifi_message_t message;
        bool received = xQueueReceive(messages, &message, pdMS_TO_TICKS(chat_active ? 50 : 200)) == pdTRUE;
        bool requested = atomic_load(&enabled_requested);
        bool espnow_enabled = atomic_load(&espnow_requested);
        if (requested != last_enabled_request && (!espnow_enabled || !requested || wifi_on_chat_channel())) {
            last_enabled_request = requested;
            set_wifi_enabled(requested);
        }
        if (received && message.type == MSG_C6_CALL) {
            handle_c6_call(message.c6_call);
        } else if (received && espnow_enabled &&
                   (message.type == MSG_SCAN || message.type == MSG_SELECT || message.type == MSG_PASSWORD)) {
            publish_status("Turn off ESP-NOW to scan or switch Wi-Fi networks.");
        } else if (received && requested && message.type == MSG_SCAN) {
            set_wifi_enabled(true);
            scan_requested = enabled && !scanning;
        } else if (received && enabled) {
            switch (message.type) {
            case MSG_SELECT: select_network(&message.profile.network); break;
            case MSG_PASSWORD: request_connection(&message.profile); break;
            case MSG_SCAN_DONE: if (scanning) collect_scan(); break;
            case MSG_DISCONNECTED: handle_disconnect(message.profile.network.name); break;
            case MSG_GOT_IP: handle_got_ip(); break;
            default: break;
            }
        }
        if (received) memset(&message, 0, sizeof(message));
        prioritize_espnow();

        TickType_t now = xTaskGetTickCount();
        if (phase == WIFI_UNLINKING && now - phase_started >= pdMS_TO_TICKS(UNLINK_TIMEOUT_MS)) {
            connected_name[0] = '\0';
            publish_status("Connecting…");
            connect_target();
        } else if (phase == WIFI_CONNECTING && now - phase_started >= pdMS_TO_TICKS(CONNECT_TIMEOUT_MS)) {
            esp_wifi_disconnect();
            schedule_retry("Connection timed out. Retrying…");
        }
        if (scanning && now - scan_started >= pdMS_TO_TICKS(SCAN_TIMEOUT_MS)) {
            scanning = false;
            esp_wifi_scan_stop();
            esp_wifi_clear_ap_list();
            publish_status("Wi-Fi scan timed out. Try again.");
        }
        if (scan_requested && phase != WIFI_CONNECTING && phase != WIFI_UNLINKING) {
            scan_requested = false;
            scan_networks();
        }
        if (phase == WIFI_RETRY_WAIT && !scanning &&
            xTaskGetTickCount() - phase_started >= pdMS_TO_TICKS(retry_delay_ms)) {
            save_profiles();
            publish_status("Reconnecting…");
            connect_target();
        }
        service_chat();
    }
}

static void wifi_preference_changed(lv_observer_t *observer, lv_subject_t *subject)
{
    (void)observer;
    atomic_store(&enabled_requested, lv_subject_get_int(subject) != 0);
    const wifi_message_t message = { .type = MSG_UPDATE };
    xQueueSend(messages, &message, 0);
}

static void espnow_preference_changed(lv_observer_t *observer, lv_subject_t *subject)
{
    (void)observer;
    atomic_store(&espnow_requested, lv_subject_get_int(subject) != 0);
    const wifi_message_t message = { .type = MSG_UPDATE };
    xQueueSend(messages, &message, 0);
}

bool tab5_wifi_scan(void)
{
    const wifi_message_t message = { .type = MSG_SCAN };
    return messages && xQueueSend(messages, &message, 0) == pdTRUE;
}

bool tab5_wifi_select(const tab5_wifi_network_t *network)
{
    wifi_message_t message = { .type = MSG_SELECT, .profile.network = *network };
    return messages && xQueueSend(messages, &message, 0) == pdTRUE;
}

bool tab5_wifi_connect_password(const tab5_wifi_network_t *network, const char *password)
{
    if (!messages || strlen(password) >= WIFI_PASSWORD_SIZE) return false;
    wifi_message_t message = { .type = MSG_PASSWORD, .profile.network = *network };
    strcpy(message.profile.password, password);
    return xQueueSend(messages, &message, 0) == pdTRUE;
}

esp_err_t tab5_wifi_c6_call(esp_err_t (*run)(void *), void *arg, bool exclusive)
{
    if (!messages) return ESP_ERR_INVALID_STATE;
    SemaphoreHandle_t done = xSemaphoreCreateBinary();
    if (!done) return ESP_ERR_NO_MEM;

    c6_call_t call = { .run = run, .arg = arg, .exclusive = exclusive, .done = done };
    wifi_message_t message = { .type = MSG_C6_CALL, .c6_call = &call };
    esp_err_t result = ESP_ERR_TIMEOUT;
    if (xQueueSend(messages, &message, pdMS_TO_TICKS(1000)) == pdTRUE) {
        xSemaphoreTake(done, portMAX_DELAY);
        result = call.result;
    }
    vSemaphoreDelete(done);
    return result;
}
esp_err_t tab5_wifi_start(void)
{
    lumia_settings_set_wifi_view_handler(tab5_wifi_ui_attach);
    esp_err_t result = esp_netif_init();
    if (result != ESP_OK) return result;
    result = esp_event_loop_create_default();
    if (result != ESP_OK && result != ESP_ERR_INVALID_STATE) return result;
    esp_netif_t *station = esp_netif_create_default_wifi_sta();
    if (!station) return ESP_ERR_NO_MEM;
    messages = xQueueCreate(16, sizeof(wifi_message_t));
    if (!messages) {
        esp_netif_destroy_default_wifi(station);
        return ESP_ERR_NO_MEM;
    }

    esp_event_handler_instance_t wifi_handler = NULL;
    esp_event_handler_instance_t ip_handler = NULL;
    result = esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, wifi_event, NULL,
                                                 &wifi_handler);
    if (result == ESP_OK) {
        result = esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, wifi_event,
                                                     NULL, &ip_handler);
    }
    atomic_store(&espnow_requested, lv_subject_get_int(sb_system_espnow_enabled) != 0);
    atomic_store(&enabled_requested, lv_subject_get_int(sb_system_wifi_enabled) != 0);
    if (result == ESP_OK && xTaskCreate(wifi_worker, "tab5_wifi", 6144, NULL, 3, NULL) == pdPASS) {
        lv_subject_add_observer(sb_system_wifi_enabled, wifi_preference_changed, NULL);
        lv_subject_add_observer(sb_system_espnow_enabled, espnow_preference_changed, NULL);
        return ESP_OK;
    }

    if (ip_handler) esp_event_handler_instance_unregister(IP_EVENT, IP_EVENT_STA_GOT_IP, ip_handler);
    if (wifi_handler) esp_event_handler_instance_unregister(WIFI_EVENT, ESP_EVENT_ANY_ID, wifi_handler);
    vQueueDelete(messages);
    messages = NULL;
    esp_netif_destroy_default_wifi(station);
    return result == ESP_OK ? ESP_ERR_NO_MEM : result;
}
