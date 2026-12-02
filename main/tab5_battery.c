#include "tab5_battery.h"

#include "bsp/esp-bsp.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lumia.h"
#include "tab5_charging.h"

enum {
    INA226_ADDRESS = 0x41,
    INA226_CONFIG_REG = 0x00,
    INA226_SHUNT_VOLTAGE_REG = 0x01,
    INA226_BUS_VOLTAGE_REG = 0x02,
    INA226_CONFIG_CONTINUOUS_AVG16 = 0x4527,
    I2C_TIMEOUT_MS = 50,
    BATTERY_POLL_MS = 2000,
    BATTERY_PRESENT_MV = 5000,
    BATTERY_EMPTY_MV = 6000,
    BATTERY_FULL_MV = 8400,
    BATTERY_IDLE_MA = 20,
    BATTERY_EXTERNAL_POWER_MAX_MA = 5,
};

typedef enum {
    CHARGE_UNKNOWN = 0,
    CHARGE_IDLE,
    CHARGE_CHARGING,
    CHARGE_DISCHARGING,
} battery_charge_state_t;

typedef enum {
    PRESENCE_UNKNOWN = 0,
    PRESENCE_ABSENT,
    PRESENCE_PRESENT,
} battery_presence_t;

static const char *TAG = "tab5_battery";
static i2c_master_dev_handle_t monitor;
static bool charger_enabled_at_start;
static bool external_power;

bool tab5_battery_has_external_power(void)
{
    return external_power;
}

static esp_err_t read_register(uint8_t reg, uint16_t *value)
{
    uint8_t bytes[2];
    esp_err_t result = i2c_master_transmit_receive(monitor, &reg, sizeof(reg), bytes, sizeof(bytes),
                                                  I2C_TIMEOUT_MS);
    if (result == ESP_OK) *value = (uint16_t)((bytes[0] << 8) | bytes[1]);
    return result;
}

static esp_err_t read_battery(int *voltage_mv, int *current_ma)
{
    uint16_t bus_raw;
    uint16_t shunt_raw;
    esp_err_t result = read_register(INA226_BUS_VOLTAGE_REG, &bus_raw);
    if (result != ESP_OK) return result;
    result = read_register(INA226_SHUNT_VOLTAGE_REG, &shunt_raw);
    if (result != ESP_OK) return result;

    // Bus voltage is 1.25 mV/bit. The 5 mΩ shunt gives 0.5 mA per 2.5 µV bit.
    *voltage_mv = (bus_raw * 5 + 2) / 4;
    *current_ma = (int16_t)shunt_raw / 2;
    return ESP_OK;
}

static void publish_battery(bool valid, int voltage_mv, int current_ma,
                            bool charger_enabled, bool charger_active)
{
    battery_charge_state_t state = CHARGE_UNKNOWN;
    battery_presence_t presence = PRESENCE_UNKNOWN;
    int percent = 0;
    if (valid) {
        bool present = voltage_mv >= BATTERY_PRESENT_MV ||
                       current_ma < -BATTERY_IDLE_MA || current_ma > BATTERY_IDLE_MA;
        presence = present ? PRESENCE_PRESENT : PRESENCE_ABSENT;
        if (present) {
            percent = LV_CLAMP(0, (voltage_mv - BATTERY_EMPTY_MV) * 100 /
                                  (BATTERY_FULL_MV - BATTERY_EMPTY_MV), 100);
            if (current_ma < -BATTERY_IDLE_MA) state = CHARGE_CHARGING;
            else if (current_ma > BATTERY_IDLE_MA) state = CHARGE_DISCHARGING;
            else state = charger_enabled && charger_active ? CHARGE_CHARGING : CHARGE_IDLE;
        }
    }

    if (bsp_display_lock(50)) {
        // USB supplies the system when the battery is charging or sourcing near-zero current.
        external_power = (charger_enabled && charger_active) ||
                         (valid && current_ma <= BATTERY_EXTERNAL_POWER_MAX_MA);
        lv_subject_set_int(&sb_battery_percent, percent);
        lv_subject_set_int(&sb_battery_voltage_mv, voltage_mv);
        lv_subject_set_int(&sb_battery_current_ma, current_ma);
        lv_subject_set_int(&sb_battery_power_mw, voltage_mv * current_ma / 1000);
        lv_subject_set_int(&sb_battery_charge_state, state);
        lv_subject_set_int(&sb_battery_presence, presence);
        lv_subject_set_int(&sb_battery_charge_enabled, charger_enabled);
        bsp_display_unlock();
    }
}

static void battery_task(void *arg)
{
    (void)arg;
    const uint8_t config[] = {
        INA226_CONFIG_REG, INA226_CONFIG_CONTINUOUS_AVG16 >> 8,
        INA226_CONFIG_CONTINUOUS_AVG16 & 0xff,
    };
    bool configured = false;
    esp_err_t previous_result = ESP_OK;

    for (;;) {
        esp_err_t result = ESP_OK;
        if (!configured) {
            result = i2c_master_transmit(monitor, config, sizeof(config), I2C_TIMEOUT_MS);
            if (result == ESP_OK) {
                configured = true;
                vTaskDelay(pdMS_TO_TICKS(50) + 1);
            }
        }

        int voltage_mv = 0;
        int current_ma = 0;
        if (configured) result = read_battery(&voltage_mv, &current_ma);
        if (result != ESP_OK && result != previous_result) {
            ESP_LOGW(TAG, "Battery monitor read failed (%s)", esp_err_to_name(result));
        }
        previous_result = result;

        bool charger_active = tab5_charging_is_active();
        publish_battery(result == ESP_OK, voltage_mv, current_ma, charger_enabled_at_start,
                        charger_active);
        vTaskDelay(pdMS_TO_TICKS(BATTERY_POLL_MS));
    }
}

esp_err_t tab5_battery_start(bool charger_enabled)
{
    i2c_master_bus_handle_t bus = bsp_i2c_get_handle();
    if (!bus) return ESP_ERR_INVALID_STATE;

    const i2c_device_config_t config = {
        .device_address = INA226_ADDRESS,
        .scl_speed_hz = 400000,
    };
    esp_err_t result = i2c_master_bus_add_device(bus, &config, &monitor);
    if (result != ESP_OK) return result;

    charger_enabled_at_start = charger_enabled;
    if (xTaskCreate(battery_task, "tab5_battery", 3072, NULL, 3, NULL) != pdPASS) {
        i2c_master_bus_rm_device(monitor);
        monitor = NULL;
        return ESP_ERR_NO_MEM;
    }
    return ESP_OK;
}
