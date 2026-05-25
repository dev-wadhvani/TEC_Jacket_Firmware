#include "main.h"
#include "config.h"
#include "temperaturemonitoring.h"
#include "tec_fan_controller.h"
#include "pumpcontroller.h"
#include "button_handler.h"
#include "oled_display.h"
#include "battery_monitor.h"
#include "thingspeakhandler.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "MAIN";

void app_main(void)
{
    ESP_LOGI(TAG, "========================================");
    ESP_LOGI(TAG, "  TEC Cooling Jacket Firmware (ESP-IDF v5.3)");
    ESP_LOGI(TAG, "  Starting up... Exact Arduino behavior");
    ESP_LOGI(TAG, "========================================");

    // ======================= INITIALIZATION (like Arduino setup()) =======================
    battery_monitor_init();
    button_handler_init();
    temperature_monitoring_init();
    tec_fan_controller_init();
    pump_controller_init();          // Pump always ON
    oled_display_init();
    thingspeak_handler_init();

    ESP_LOGI(TAG, "All modules initialized successfully");

    // ======================= MAIN LOOP (like Arduino loop()) =======================
    while (1)
    {
        // Read all temperatures
        temperature_monitoring_update();

        // Handle button presses for setTemp
        button_handler_update();

        // Control TEC + FAN with hysteresis
        tec_fan_controller_update(currentTemp);

        // Update OLED (current temp, set temp, battery %, WiFi status)
        float battery_percent = battery_monitor_get_percent();
        bool wifi_connected = thingspeak_handler_is_wifi_connected();
        oled_display_update(currentTemp, wifi_connected, battery_percent);

        // Handle WiFi reconnection + ThingSpeak upload timing
        thingspeak_handler_update();

        // Exact same delay as your Arduino sketch
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}