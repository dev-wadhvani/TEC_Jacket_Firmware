#include "button_handler.h"
#include "driver/gpio.h"
#include "esp_timer.h"

int setTemp = DEFAULT_SET_TEMP;     // Global set temperature (matches Arduino)

static uint64_t last_button_press = 0;

void button_handler_init(void)
{
    // Configure SW1 and SW4 as inputs with internal pull-up (active LOW)
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pin_bit_mask = (1ULL << SW1_PIN) | (1ULL << SW4_PIN)
    };
    gpio_config(&io_conf);

    // Initialize to default value
    setTemp = DEFAULT_SET_TEMP;
}

void button_handler_update(void)
{
    uint64_t now = esp_timer_get_time() / 1000ULL;  // time in milliseconds

    // Debounce: ignore button presses faster than BUTTON_DEBOUNCE_MS
    if ((now - last_button_press) < BUTTON_DEBOUNCE_MS) {
        return;
    }

    // SW1_PIN - Increase set temperature
    if (gpio_get_level(SW1_PIN) == 0) {
        setTemp++;
        last_button_press = now;
    }

    // SW4_PIN - Decrease set temperature
    if (gpio_get_level(SW4_PIN) == 0) {
        setTemp--;
        last_button_press = now;
    }
}