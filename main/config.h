#ifndef CONFIG_H
#define CONFIG_H

// ================================================================
// CONFIG.H
// Central configuration file for TEC Cooling Jacket Firmware
// ESP-IDF v5.3 - Exact behavior as original Arduino sketch
// ================================================================

#include "driver/gpio.h"
#include "driver/adc.h"

// ======================= PIN DEFINITIONS =======================
// (Exactly matching your original Arduino code)
#define TEMP1_PIN       GPIO_NUM_4      // DS18B20 Sensor 1 (used for control)
#define TEMP2_PIN       GPIO_NUM_16     // DS18B20 Sensor 2
#define TEMP3_PIN       GPIO_NUM_19     // DS18B20 Sensor 3

#define FAN_PIN         GPIO_NUM_32
#define TEC_PIN         GPIO_NUM_33
#define PUMP_PIN        GPIO_NUM_25

#define SW1_PIN         GPIO_NUM_17     // Increase setTemp
#define SW4_PIN         GPIO_NUM_5      // Decrease setTemp

#define BATTERY_PIN     ADC_CHANNEL_0   // GPIO36 → ADC1_CH0

#define OLED_SDA        GPIO_NUM_21
#define OLED_SCL        GPIO_NUM_22

// ======================= OLED =======================
#define SCREEN_WIDTH    128
#define SCREEN_HEIGHT   64
#define OLED_I2C_ADDRESS 0x3C

// ======================= WIFI =======================
#define WIFI_SSID       "Project_213"
#define WIFI_PASSWORD   "da@2020@"

// ======================= THINGSPEAK =======================
#define THINGSPEAK_CHANNEL_ID      3254497UL
#define THINGSPEAK_WRITE_API_KEY   "XPINKA2S866KH06D"

// ======================= TEMPERATURE CONTROL =======================
#define DEFAULT_SET_TEMP    20
#define HYSTERESIS          2.0f        // ±2°C deadband for hysteresis

// ======================= TIMING =======================
#define UPLOAD_INTERVAL_MS      15000UL     // 15 seconds
#define RECONNECT_INTERVAL_MS   60000UL     // 60 seconds
#define BUTTON_DEBOUNCE_MS      200UL

// ======================= BATTERY MONITOR (UPDATED DIVIDER) =======================
// Voltage divider: 1 MΩ (top, from BAT+) + 470 kΩ (bottom, to GND)
// V_meas = V_bat × (470 / 1470) ≈ V_bat × 0.3197
// Therefore V_bat = V_meas × (1470 / 470) ≈ V_meas × 3.1277

#define BAT_DIVIDER_RATIO       (1470.0f / 470.0f)   // ≈ 3.12766

// 2S Li-ion operating range (used for percentage calculation)
#define BAT_MIN_VOLTAGE         6.0f
#define BAT_MAX_VOLTAGE         8.4f

// ADC configuration (matches Arduino 11 dB attenuation)
#define ADC_ATTEN               ADC_ATTEN_DB_11
#define ADC_WIDTH               ADC_BITWIDTH_12

// ======================= MISC =======================
#define TASK_STACK_SIZE         4096
#define TASK_PRIORITY           5

#endif // CONFIG_H