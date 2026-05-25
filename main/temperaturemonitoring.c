#include "temperaturemonitoring.h"
#include "esp_log.h"
#include "esp_err.h"

static const char *TAG = "TEMP";

// OneWire bus and DS18B20 handles for each sensor
static onewire_bus_handle_t bus1 = NULL;
static onewire_bus_handle_t bus2 = NULL;
static onewire_bus_handle_t bus3 = NULL;

static ds18b20_device_handle_t sensor1 = NULL;
static ds18b20_device_handle_t sensor2 = NULL;
static ds18b20_device_handle_t sensor3 = NULL;

// Global variables (shared with OLED, TEC controller, ThingSpeak)
float currentTemp = 0.0f;
float sensor2Temp = 0.0f;
float sensor3Temp = 0.0f;

void temperature_monitoring_init(void)
{
    // Configure each DS18B20 on its own OneWire bus (exact pin mapping)
    onewire_bus_config_t bus_config = {
        .bus_gpio_num = TEMP1_PIN,
    };
    onewire_bus_rmt_config_t rmt_config = {
        .max_rx_bytes = 10,
    };
    ESP_ERROR_CHECK(onewire_new_bus_rmt(&bus_config, &rmt_config, &bus1));

    bus_config.bus_gpio_num = TEMP2_PIN;
    ESP_ERROR_CHECK(onewire_new_bus_rmt(&bus_config, &rmt_config, &bus2));

    bus_config.bus_gpio_num = TEMP3_PIN;
    ESP_ERROR_CHECK(onewire_new_bus_rmt(&bus_config, &rmt_config, &bus3));

    // Initialize sensors
    ds18b20_config_t ds18b20_config = {};

    ESP_ERROR_CHECK(ds18b20_new_device_from_bus(bus1, &ds18b20_config, &sensor1));
    ESP_ERROR_CHECK(ds18b20_new_device_from_bus(bus2, &ds18b20_config, &sensor2));
    ESP_ERROR_CHECK(ds18b20_new_device_from_bus(bus3, &ds18b20_config, &sensor3));

    ESP_ERROR_CHECK(ds18b20_set_resolution(sensor1, DS18B20_RESOLUTION_12B));
    ESP_ERROR_CHECK(ds18b20_set_resolution(sensor2, DS18B20_RESOLUTION_12B));
    ESP_ERROR_CHECK(ds18b20_set_resolution(sensor3, DS18B20_RESOLUTION_12B));

    ESP_LOGI(TAG, "All 3 DS18B20 sensors initialized successfully");
}

void temperature_monitoring_update(void)
{
    // Request temperatures (same as Arduino)
    ds18b20_trigger_temperature_conversion(sensor1);
    ds18b20_trigger_temperature_conversion(sensor2);
    ds18b20_trigger_temperature_conversion(sensor3);

    // Read each sensor (non-blocking delay is handled by IDF internally)
    float t1 = 0.0f, t2 = 0.0f, t3 = 0.0f;
    ds18b20_get_temperature(sensor1, &t1);
    ds18b20_get_temperature(sensor2, &t2);
    ds18b20_get_temperature(sensor3, &t3);

    // Exact same logic as original Arduino sketch
    if (t1 != -127.0f) currentTemp = t1;
    if (t2 != -127.0f) sensor2Temp = t2;
    if (t3 != -127.0f) sensor3Temp = t3;
}