# ========================================================
# main/CMakeLists.txt
# ESP-IDF v5.3 - TEC Cooling Jacket Firmware (Modular)
# ========================================================

idf_component_register(
    SRCS
        "main.c"
        "temperaturemonitoring.c"
        "tec_fan_controller.c"
        "pumpcontroller.c"
        "thingspeakhandler.c"
        "oled_display.c"
        "battery_monitor.c"
        "button_handler.c"
    INCLUDE_DIRS
        "."
        "${CMAKE_SOURCE_DIR}/components/onewire_bus/include"
        "${CMAKE_SOURCE_DIR}/components/ds18b20/include"
    REQUIRES
        driver
        esp_wifi
        esp_event
        esp_netif
        nvs_flash
        esp_http_client
        esp_adc
        esp_timer
        onewire_bus
        ds18b20
)

# Optional: Nice build message
message(STATUS "=== TEC Cooling Jacket ESP-IDF v5.3 project configured ===")
message(STATUS "Source files registered: 8 modules (exact Arduino behavior)")