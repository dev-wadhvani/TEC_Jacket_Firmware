#include "pumpcontroller.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "PUMP";

static bool pump_state = true;   // Always ON

void pump_controller_init(void)
{
    // Configure PUMP_PIN as output
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pin_bit_mask = (1ULL << PUMP_PIN)
    };
    ESP_ERROR_CHECK(gpio_config(&io_conf));

    // Turn pump ON permanently (exact same as Arduino sketch)
    gpio_set_level(PUMP_PIN, 1);
    pump_state = true;

    ESP_LOGI(TAG, "Pump initialized and turned ON permanently");
}

void pump_controller_update(void)
{
    // Pump remains always ON - nothing to do here
    // (Kept for modular consistency with other controllers)
}

bool pump_controller_is_on(void)
{
    return pump_state;
}