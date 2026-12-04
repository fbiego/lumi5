#include "tab5_auto_rotate.h"

#include <stdlib.h>
#include <string.h>

#include "bmi270.h"
#include "bsp/esp-bsp.h"
#include "custom/app_screens/app_screens.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "power/tab5_screen_power.h"

enum {
    BMI270_ADDRESS = 0x68,
    I2C_TIMEOUT_MS = 20,
    TRANSFER_SIZE = 32,
    POLL_MS = 100,
    RETRY_MS = 3000,
    STABLE_SAMPLES = 4,
    // BMI270 at ±2 g reports 16384 counts per g.
    MIN_TILT = 9000,
    AXIS_MARGIN = 3200,
    UNKNOWN = -1,
    PORTRAIT = 0,
    LANDSCAPE = 1,
};

static const char *TAG = "auto_rotate";
static const uint8_t accel = BMI2_ACCEL;
static TaskHandle_t rotate_task;
static struct bmi2_dev imu;
// Set only while the orientation subject synchronously dispatches an IMU update.
static int sensor_rotation = UNKNOWN;

static BMI2_INTF_RETURN_TYPE imu_read(uint8_t reg, uint8_t *data, uint32_t len, void *bus_device)
{
    esp_err_t result = i2c_master_transmit_receive(bus_device, &reg, 1, data, len,
                                                  I2C_TIMEOUT_MS);
    return result == ESP_OK ? BMI2_OK : BMI2_E_COM_FAIL;
}

static BMI2_INTF_RETURN_TYPE imu_write(uint8_t reg, const uint8_t *data, uint32_t len, void *bus_device)
{
    uint8_t packet[1 + TRANSFER_SIZE] = {reg};
    if (len > TRANSFER_SIZE) return BMI2_E_COM_FAIL;
    memcpy(packet + 1, data, len);
    esp_err_t result = i2c_master_transmit(bus_device, packet, len + 1, I2C_TIMEOUT_MS);
    return result == ESP_OK ? BMI2_OK : BMI2_E_COM_FAIL;
}

static void imu_delay_us(uint32_t us, void *bus_device)
{
    (void)bus_device;
    if (us < 1000) {
        esp_rom_delay_us(us);
    } else {
        vTaskDelay(pdMS_TO_TICKS((us + 999) / 1000) + 1);
    }
}

static bool init_imu(void)
{
    const i2c_device_config_t config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = BMI270_ADDRESS,
        .scl_speed_hz = 400000,
    };
    i2c_master_dev_handle_t device;
    esp_err_t err = i2c_master_bus_add_device(bsp_i2c_get_handle(), &config, &device);
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "Could not attach BMI270 (%s)", esp_err_to_name(err));
        return false;
    }

    imu = (struct bmi2_dev){
        .intf = BMI2_I2C_INTF,
        .intf_ptr = device,
        .read = imu_read,
        .write = imu_write,
        .delay_us = imu_delay_us,
        .read_write_len = TRANSFER_SIZE,
    };
    struct bmi2_sens_config config_accel = { .type = BMI2_ACCEL };
    int8_t result = bmi270_init(&imu);
    if (result == BMI2_OK) result = bmi270_get_sensor_config(&config_accel, 1, &imu);
    if (result == BMI2_OK) {
        config_accel.cfg.acc.odr = BMI2_ACC_ODR_25HZ;
        config_accel.cfg.acc.range = BMI2_ACC_RANGE_2G;
        result = bmi270_set_sensor_config(&config_accel, 1, &imu);
    }
    if (result == BMI2_OK) return true;

    ESP_LOGW(TAG, "Could not initialize BMI270 (driver status %d)", result);
    i2c_master_bus_rm_device(device);
    return false;
}

static int read_rotation(void)
{
    struct bmi2_sens_data data;
    if (bmi2_get_sensor_data(&data, &imu) != BMI2_OK) return UNKNOWN;

    // In the factory landscape position (90°, USB ports on the left),
    // the BMI270's +X points up and +Y points right.
    // A stationary accelerometer measures in the opposite direction to gravity.
    int horizontal = abs(data.acc.x);
    int vertical = abs(data.acc.y);
    if (vertical >= MIN_TILT && vertical - horizontal >= AXIS_MARGIN) {
        return data.acc.y > 0 ? LV_DISPLAY_ROTATION_0 : LV_DISPLAY_ROTATION_180;
    }
    if (horizontal >= MIN_TILT && horizontal - vertical >= AXIS_MARGIN) {
        return data.acc.x > 0 ? LV_DISPLAY_ROTATION_90 : LV_DISPLAY_ROTATION_270;
    }
    return UNKNOWN;
}

static bool rotation_is_landscape(lv_display_rotation_t rotation)
{
    return rotation == LV_DISPLAY_ROTATION_90 || rotation == LV_DISPLAY_ROTATION_270;
}

static void apply_rotation(lv_display_rotation_t rotation)
{
    lv_display_t *display = lv_display_get_default();
    lumia_set_target(rotation_is_landscape(rotation) ? LUMIA_TARGET_LANDSCAPE : LUMIA_TARGET_PORTRAIT);
    if (lv_display_get_rotation(display) != rotation) bsp_display_rotate(display, rotation);
}

void lumia_subject_system_orientation_change(int32_t value)
{
    if ((value != PORTRAIT && value != LANDSCAPE) || !lumia_app_accept_orientation(value)) return;

    lv_display_rotation_t rotation = value == LANDSCAPE ? LV_DISPLAY_ROTATION_90 : LV_DISPLAY_ROTATION_0;
    if (sensor_rotation != UNKNOWN) rotation = sensor_rotation;
    apply_rotation(rotation);
}

static void apply_sensor_rotation(lv_display_rotation_t rotation)
{
    int layout = rotation_is_landscape(rotation) ? LANDSCAPE : PORTRAIT;
    if (layout == lumia_subject_get_system_orientation()) {
        apply_rotation(rotation);
        return;
    }

    sensor_rotation = rotation;
    lv_subject_set_int(sb_system_orientation, layout);
    sensor_rotation = UNKNOWN;
}

static bool rotation_allowed(void)
{
    return lumia_subject_get_system_auto_rotate() &&
           !tab5_screen_power_is_off() && !lumia_app_orientation_is_locked();
}

static void auto_rotate_task(void *arg)
{
    (void)arg;
    bool imu_ready = false;
    bool accel_enabled = false;
    int previous = UNKNOWN;
    unsigned stable_samples = 0;

    for (;;) {
        bsp_display_lock(0);
        bool enabled = lumia_subject_get_system_auto_rotate();
        bool allowed = rotation_allowed();
        bsp_display_unlock();

        if (!allowed) {
            previous = UNKNOWN;
            stable_samples = 0;
            if (accel_enabled) {
                accel_enabled = bmi270_sensor_disable(&accel, 1, &imu) != BMI2_OK;
            }
            ulTaskNotifyTake(pdTRUE, !enabled && !accel_enabled ? portMAX_DELAY :
                         pdMS_TO_TICKS(accel_enabled ? RETRY_MS : POLL_MS));
            continue;
        }

        if (!imu_ready) imu_ready = init_imu();
        if (imu_ready && !accel_enabled) {
            accel_enabled = bmi270_sensor_enable(&accel, 1, &imu) == BMI2_OK;
        }
        if (!accel_enabled) {
            ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(RETRY_MS));
            continue;
        }

        int rotation = read_rotation();
        if (rotation == UNKNOWN || rotation != previous) stable_samples = 0;
        previous = rotation;
        if (rotation != UNKNOWN && stable_samples < STABLE_SAMPLES) stable_samples++;
        if (stable_samples == STABLE_SAMPLES) {
            bsp_display_lock(0);
            if (rotation_allowed() && lv_display_get_rotation(lv_display_get_default()) != rotation) {
                apply_sensor_rotation(rotation);
            }
            bsp_display_unlock();
        }
        if (ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(POLL_MS))) {
            previous = UNKNOWN;
            stable_samples = 0;
        }
    }
}

void lumia_subject_system_auto_rotate_change(int32_t enabled)
{
    if (!enabled) lumia_subject_system_orientation_change(lumia_subject_get_system_orientation());
    if (rotate_task) xTaskNotifyGive(rotate_task);
}

esp_err_t tab5_auto_rotate_start(void)
{
    if (xTaskCreate(auto_rotate_task, "auto_rotate", 3072, NULL, 2, &rotate_task) != pdPASS) {
        return ESP_ERR_NO_MEM;
    }
    return ESP_OK;
}
