#include "bsp/esp-bsp.h"
#include "esp_log.h"
#include "esp_sleep.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "power/tab5_charging.h"
#include "settings_store.h"
#include "tab5_system_actions.h"
#include "tab5_recovery_client.h"
#include "tab5_update.h"

static const char *TAG = "system_actions";
typedef enum {
    SYSTEM_RESTART,
    SYSTEM_SHUTDOWN,
    SYSTEM_RECOVERY,
} system_action_t;

static bool action_pending;
static system_action_t pending_action;

static void system_action_task(void *arg)
{
    (void)arg;
    if (pending_action == SYSTEM_RESTART) esp_restart();

    if (pending_action == SYSTEM_RECOVERY) {
        esp_err_t result = tab5_recovery_reboot_manual();
        ESP_LOGW(TAG, "Could not reboot to recovery (%s)", esp_err_to_name(result));
    } else {
        esp_err_t result = tab5_request_poweroff();
        if (result == ESP_OK) {
            bsp_display_backlight_off();
            esp_deep_sleep_start();
        }
        ESP_LOGW(TAG, "Could not shut down (%s)", esp_err_to_name(result));
    }
    if (bsp_display_lock(0)) {
        action_pending = false;
        bsp_display_unlock();
    }
    vTaskDelete(NULL);
}

static void request_action(system_action_t action)
{
    if (action_pending || tab5_update_installing()) return;

    esp_err_t result = settings_store_flush();
    if (result != ESP_OK) ESP_LOGW(TAG, "Could not flush settings (%s)", esp_err_to_name(result));
    pending_action = action;
    action_pending = true;
    if (xTaskCreate(system_action_task, "system_action", 4096, NULL, 3, NULL) != pdPASS) {
        action_pending = false;
        ESP_LOGW(TAG, "Could not start system action");
    }
}

void tab5_system_action_request(bool shutdown)
{
    request_action(shutdown ? SYSTEM_SHUTDOWN : SYSTEM_RESTART);
}

void tab5_system_recovery_request(void)
{
    request_action(SYSTEM_RECOVERY);
}

bool tab5_system_action_pending(void)
{
    return action_pending;
}
