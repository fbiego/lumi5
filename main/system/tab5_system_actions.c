#include "bsp/esp-bsp.h"
#include "esp_log.h"
#include "esp_sleep.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "power/tab5_charging.h"
#include "settings_store.h"
#include "tab5_system_actions.h"

static const char *TAG = "system_actions";
static bool action_pending;
static bool shutdown_requested;

static void system_action_task(void *arg)
{
    (void)arg;
    if (!shutdown_requested) esp_restart();

    esp_err_t result = tab5_request_poweroff();
    if (result == ESP_OK) {
        bsp_display_backlight_off();
        esp_deep_sleep_start();
    }
    ESP_LOGW(TAG, "Could not shut down (%s)", esp_err_to_name(result));
    if (bsp_display_lock(0)) {
        action_pending = false;
        bsp_display_unlock();
    }
    vTaskDelete(NULL);
}

void tab5_system_action_request(bool shutdown)
{
    if (action_pending) return;

    esp_err_t result = settings_store_flush();
    if (result != ESP_OK) ESP_LOGW(TAG, "Could not flush settings (%s)", esp_err_to_name(result));
    shutdown_requested = shutdown;
    action_pending = true;
    if (xTaskCreate(system_action_task, "system_action", 3072, NULL, 3, NULL) != pdPASS) {
        action_pending = false;
        ESP_LOGW(TAG, "Could not start system action");
    }
}
