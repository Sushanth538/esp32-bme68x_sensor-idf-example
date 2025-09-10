#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c.h"
#include "esp_log.h"
#include "bme68x.h"
#include "bme680_i2c.h"

#define TAG "BME68X"

void app_main(void)
{
    // 1. Initialize I2C first
    i2c_master_init();

    struct bme68x_dev sensor;
    struct bme68x_conf conf;
    struct bme68x_heatr_conf heatr_conf;
    struct bme68x_data data[3];
    uint8_t n_fields;

    // Setup sensor struct
    sensor.intf = BME68X_I2C_INTF;
    sensor.read = user_i2c_read;
    sensor.write = user_i2c_write;
    sensor.delay_us = user_delay_us;
    sensor.intf_ptr = NULL;   // Not needed for I2C
    sensor.amb_temp = 25;

    // Initialize BME68X
    if (bme68x_init(&sensor) != BME68X_OK) {
        ESP_LOGE(TAG, "BME68x init failed");
        return;
    }

    // Set sensor configuration
    conf.filter = BME68X_FILTER_SIZE_3;
    conf.os_hum = BME68X_OS_2X;
    conf.os_pres = BME68X_OS_4X;
    conf.os_temp = BME68X_OS_8X;
    bme68x_set_conf(&conf, &sensor);

    // Set heater configuration
    heatr_conf.enable = BME68X_ENABLE;
    heatr_conf.heatr_temp = 320;   // 320 °C
    heatr_conf.heatr_dur = 150;    // 150 ms
    bme68x_set_heatr_conf(BME68X_FORCED_MODE, &heatr_conf, &sensor);

    while (1) {
        // Trigger forced mode measurement
        bme68x_set_op_mode(BME68X_FORCED_MODE, &sensor);

        // Wait for measurement to complete
        sensor.delay_us(200000, sensor.intf_ptr); // 200 ms

        // Get sensor data
        if (bme68x_get_data(BME68X_FORCED_MODE, data, &n_fields, &sensor) == BME68X_OK) {
            for (int i = 0; i < n_fields; i++) {
                ESP_LOGI(TAG, "Temparature: %.2f °C, P: %.2f hPa, Humidity: %.2f %%, G: %.2f Ohms",
                         data[i].temperature,
                         data[i].pressure / 100.0,
                         data[i].humidity,
                         data[i].gas_resistance);
            }
        } else {
            ESP_LOGW(TAG, "No data");
        }

        vTaskDelay(pdMS_TO_TICKS(2000)); // 2 sec delay
    }
}
