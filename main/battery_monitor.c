#include "battery_monitor.h"
#include "driver/adc.h"
#include "esp_log.h"

static const char *TAG = "BATTERY";

// ======================= PUBLIC API =======================
void battery_monitor_init(void)
{
    // Configure ADC1 for GPIO36 (ADC_CHANNEL_0)
    adc1_config_width(ADC_WIDTH);
    adc1_config_channel_atten(ADC1_CHANNEL_0, ADC_ATTEN);

    ESP_LOGI(TAG, "Battery monitor initialized (1M + 470k divider)");
}

float battery_monitor_get_percent(void)
{
    // Read raw 12-bit ADC value
    int raw = adc1_get_raw(ADC1_CHANNEL_0);

    // Convert to voltage at ADC pin (0–3.3V)
    float v_meas = (raw / 4095.0f) * 3.3f;

    // Convert to actual battery voltage using divider ratio
    float v_bat = v_meas * BAT_DIVIDER_RATIO;

    // Linear percentage calculation (same logic as original Arduino)
    float percent = (v_bat - BAT_MIN_VOLTAGE) / (BAT_MAX_VOLTAGE - BAT_MIN_VOLTAGE) * 100.0f;

    // Clamp between 0% and 100%
    if (percent > 100.0f) percent = 100.0f;
    if (percent < 0.0f)   percent = 0.0f;

    return percent;
}