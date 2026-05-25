#include "tec_fan_controller.h"
#include "button_handler.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "TEC_FAN";

static bool cooling_state = false;

void tec_fan_controller_init(void)
{
    // Configure TEC_PIN and FAN_PIN as outputs
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pin_bit_mask = (1ULL << TEC_PIN) | (1ULL << FAN_PIN)
    };
    ESP_ERROR_CHECK(gpio_config(&io_conf));

    // Initial state = OFF
    gpio_set_level(TEC_PIN, 0);
    gpio_set_level(FAN_PIN, 0);
    cooling_state = false;

    ESP_LOGI(TAG, "TEC and FAN drivers initialized (GPIO %d and %d)", TEC_PIN, FAN_PIN);
}

void tec_fan_controller_update(float current_temp)
{
    // Exact same hysteresis logic as original Arduino sketch
    if (current_temp > setTemp)
    {
        cooling_state = true;
    }

    if (current_temp <= setTemp - HYSTERESIS)
    {
        cooling_state = false;
    }

    // Drive both TEC and FAN together
    gpio_set_level(TEC_PIN, cooling_state ? 1 : 0);
    gpio_set_level(FAN_PIN, cooling_state ? 1 : 0);
}

bool tec_fan_controller_is_cooling(void)
{
    return cooling_state;
}