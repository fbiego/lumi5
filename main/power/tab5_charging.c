#include "tab5_charging.h"

#include "bsp/esp-bsp.h"
#include "esp_check.h"
#include "esp_io_expander_pi4ioe5v6408.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "tab5_charging";
static esp_io_expander_handle_t charger_expander;
static const uint32_t charge_enable = IO_EXPANDER_PIN_NUM_7;
static const uint32_t charge_status = IO_EXPANDER_PIN_NUM_6;

esp_err_t __real_esp_io_expander_new_i2c_pi4ioe5v6408(i2c_master_bus_handle_t bus, uint32_t address,
                                                     esp_io_expander_handle_t *handle);

esp_err_t __wrap_esp_io_expander_new_i2c_pi4ioe5v6408(i2c_master_bus_handle_t bus, uint32_t address,
                                                     esp_io_expander_handle_t *handle)
{
    esp_err_t result = __real_esp_io_expander_new_i2c_pi4ioe5v6408(bus, address, handle);
    // The BSP owns this expander but only exposes the first handle. Reuse its second
    // handle so charging, Wi-Fi and USB all share the driver's register cache.
    if (result == ESP_OK && address == BSP_IO_EXPANDER_ADDRESS_1) {
        charger_expander = *handle;
    }
    return result;
}

esp_err_t tab5_charging_enable(void)
{
    const uint32_t quick_charge_disable = IO_EXPANDER_PIN_NUM_5;
    const uint32_t charge_pins = charge_enable | quick_charge_disable;

    ESP_RETURN_ON_FALSE(bsp_io_expander_init() && charger_expander, ESP_ERR_INVALID_STATE, TAG,
                        "Charger expander is unavailable");
    ESP_RETURN_ON_ERROR(esp_io_expander_set_dir(charger_expander, charge_status, IO_EXPANDER_INPUT),
                        TAG, "Could not set charger status pin direction");
    ESP_RETURN_ON_ERROR(esp_io_expander_set_pullupdown(charger_expander, charge_status,
                                                      IO_EXPANDER_PULL_DOWN),
                        TAG, "Could not set charger status pin pull-down");
    ESP_RETURN_ON_ERROR(esp_io_expander_set_dir(charger_expander, charge_pins, IO_EXPANDER_OUTPUT),
                        TAG, "Could not set charger pin direction");
    ESP_RETURN_ON_ERROR(esp_io_expander_set_level(charger_expander, charge_pins, 1),
                        TAG, "Could not select standard charging");
    return esp_io_expander_set_output_mode(charger_expander, charge_pins,
                                          IO_EXPANDER_OUTPUT_MODE_PUSH_PULL);
}

bool tab5_charging_is_active(void)
{
    uint32_t levels;
    return charger_expander &&
           esp_io_expander_get_level(charger_expander, charge_status, &levels) == ESP_OK &&
           (levels & charge_status) != 0;
}

esp_err_t tab5_request_poweroff(void)
{
    const uint32_t poweroff = IO_EXPANDER_PIN_NUM_4;
    if (!charger_expander) return ESP_ERR_INVALID_STATE;
    ESP_RETURN_ON_ERROR(esp_io_expander_set_dir(charger_expander, poweroff, IO_EXPANDER_OUTPUT),
                        TAG, "Could not configure power-off pin");
    ESP_RETURN_ON_ERROR(esp_io_expander_set_level(charger_expander, poweroff, 0),
                        TAG, "Could not initialize power-off pin");
    ESP_RETURN_ON_ERROR(esp_io_expander_set_output_mode(charger_expander, poweroff,
                                                       IO_EXPANDER_OUTPUT_MODE_PUSH_PULL),
                        TAG, "Could not drive power-off pin");
    for (unsigned i = 0; i < 3; i++) {
        ESP_RETURN_ON_ERROR(esp_io_expander_set_level(charger_expander, poweroff, 1), TAG,
                            "Could not start power-off pulse");
        vTaskDelay(pdMS_TO_TICKS(100));
        ESP_RETURN_ON_ERROR(esp_io_expander_set_level(charger_expander, poweroff, 0), TAG,
                            "Could not finish power-off pulse");
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    return ESP_OK;
}
