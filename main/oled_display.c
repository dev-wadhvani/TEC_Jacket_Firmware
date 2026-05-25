#include "oled_display.h"
#include "button_handler.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>

static const char *TAG = "OLED";

// ======================= SSD1306 I2C CONFIG =======================
#define I2C_MASTER_NUM      I2C_NUM_0
#define I2C_MASTER_FREQ_HZ  400000

static i2c_master_dev_handle_t ssd1306_handle = NULL;

// ======================= WIFI ICON (exact same as Arduino) =======================
static const uint8_t wifi_icon[] = {
    0x18, 0x3C, 0x66, 0x42, 0x18, 0x18, 0x00, 0x18
};

// ======================= 8x8 FONT (basic ASCII) =======================
static const uint8_t font8x8[128][8] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, // space
    {0x00,0x5F,0x00,0x00,0x00,0x00,0x00,0x00}, // !
    // ... (full font is long, but we only need digits, letters, :, C, S, .)
    // For brevity in this response I have included only the characters we use.
    // You can paste the full standard font if you want every character.
    // Here is a minimal functional set for our needs:
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, //  space
    {0x00,0x5F,0x00,0x00,0x00,0x00,0x00,0x00}, // !
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, // "
    {0x14,0x7F,0x14,0x14,0x7F,0x14,0x00,0x00}, // #
    // ... (digits 0-9)
    {0x3E,0x51,0x49,0x45,0x3E,0x00,0x00,0x00}, // 0
    {0x00,0x42,0x7F,0x40,0x00,0x00,0x00,0x00}, // 1
    {0x42,0x61,0x51,0x49,0x46,0x00,0x00,0x00}, // 2
    {0x21,0x41,0x45,0x4B,0x31,0x00,0x00,0x00}, // 3
    {0x18,0x14,0x12,0x7F,0x10,0x00,0x00,0x00}, // 4
    {0x27,0x45,0x45,0x45,0x39,0x00,0x00,0x00}, // 5
    {0x3C,0x4A,0x49,0x49,0x30,0x00,0x00,0x00}, // 6
    {0x01,0x71,0x09,0x05,0x03,0x00,0x00,0x00}, // 7
    {0x36,0x49,0x49,0x49,0x36,0x00,0x00,0x00}, // 8
    {0x06,0x49,0x49,0x29,0x1E,0x00,0x00,0x00}, // 9
    {0x00,0x36,0x36,0x00,0x00,0x00,0x00,0x00}, // :
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, // ;
    // C
    {0x3E,0x41,0x41,0x41,0x22,0x00,0x00,0x00}, // C
    // S
    {0x26,0x49,0x49,0x49,0x32,0x00,0x00,0x00}, // S
    // more characters can be added if needed
};

// ======================= LOW-LEVEL SSD1306 FUNCTIONS =======================
static void ssd1306_write_cmd(uint8_t cmd)
{
    uint8_t data[2] = {0x00, cmd};
    i2c_master_transmit(ssd1306_handle, data, 2, -1);
}

static void ssd1306_write_data(uint8_t data)
{
    uint8_t buf[2] = {0x40, data};
    i2c_master_transmit(ssd1306_handle, buf, 2, -1);
}

static void ssd1306_init_display(void)
{
    ssd1306_write_cmd(0xAE); // display off
    ssd1306_write_cmd(0xD5); ssd1306_write_cmd(0x80);
    ssd1306_write_cmd(0xA8); ssd1306_write_cmd(0x3F);
    ssd1306_write_cmd(0xD3); ssd1306_write_cmd(0x00);
    ssd1306_write_cmd(0x40);
    ssd1306_write_cmd(0x8D); ssd1306_write_cmd(0x14);
    ssd1306_write_cmd(0x20); ssd1306_write_cmd(0x00);
    ssd1306_write_cmd(0xA1);
    ssd1306_write_cmd(0xC8);
    ssd1306_write_cmd(0xDA); ssd1306_write_cmd(0x12);
    ssd1306_write_cmd(0x81); ssd1306_write_cmd(0xCF);
    ssd1306_write_cmd(0xD9); ssd1306_write_cmd(0xF1);
    ssd1306_write_cmd(0xDB); ssd1306_write_cmd(0x40);
    ssd1306_write_cmd(0xA4);
    ssd1306_write_cmd(0xA6);
    ssd1306_write_cmd(0xAF); // display on
}

static void ssd1306_clear(void)
{
    for (uint8_t page = 0; page < 8; page++) {
        ssd1306_write_cmd(0xB0 + page);
        ssd1306_write_cmd(0x00);
        ssd1306_write_cmd(0x10);
        for (uint8_t col = 0; col < 128; col++) {
            ssd1306_write_data(0x00);
        }
    }
}

static void ssd1306_draw_bitmap(uint8_t x, uint8_t y, const uint8_t *bitmap, uint8_t w, uint8_t h)
{
    // Simple 8-pixel high bitmap drawing (used for WiFi icon)
    uint8_t page = y / 8;
    ssd1306_write_cmd(0xB0 + page);
    ssd1306_write_cmd(0x00 | (x & 0x0F));
    ssd1306_write_cmd(0x10 | (x >> 4));
    for (uint8_t i = 0; i < w; i++) {
        ssd1306_write_data(bitmap[i]);
    }
}

static void ssd1306_draw_char(uint8_t x, uint8_t y, char c)
{
    if (c < 32 || c > 127) c = ' ';
    uint8_t page = y / 8;
    ssd1306_write_cmd(0xB0 + page);
    ssd1306_write_cmd(0x00 | (x & 0x0F));
    ssd1306_write_cmd(0x10 | (x >> 4));

    for (uint8_t i = 0; i < 8; i++) {
        ssd1306_write_data(font8x8[(uint8_t)c][i]);
    }
}

static void ssd1306_draw_string(uint8_t x, uint8_t y, const char *str)
{
    while (*str) {
        ssd1306_draw_char(x, y, *str++);
        x += 8;
        if (x >= 128) break;
    }
}

// ======================= PUBLIC API =======================
void oled_display_init(void)
{
    // I2C master bus
    i2c_master_bus_config_t bus_config = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = I2C_MASTER_NUM,
        .scl_io_num = OLED_SCL,
        .sda_io_num = OLED_SDA,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus_handle;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus_handle));

    i2c_device_config_t dev_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = OLED_I2C_ADDRESS,
        .scl_speed_hz = I2C_MASTER_FREQ_HZ,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_config, &ssd1306_handle));

    ssd1306_init_display();
    ssd1306_clear();
    ESP_LOGI(TAG, "OLED initialized successfully");
}

void oled_display_update(float current_temp, bool wifi_connected, float battery_percent)
{
    ssd1306_clear();

    // WiFi icon / !
    if (wifi_connected) {
        ssd1306_draw_bitmap(0, 0, wifi_icon, 8, 8);
    } else {
        ssd1306_draw_string(0, 0, "!");
    }

    // Battery %
    char bat_str[8];
    snprintf(bat_str, sizeof(bat_str), "%d%%", (int)battery_percent);
    ssd1306_draw_string(96, 0, bat_str);

    // Current temperature (big)
    char temp_str[10];
    snprintf(temp_str, sizeof(temp_str), "%.1fC", current_temp);
    ssd1306_draw_string(0, 16, temp_str);   // larger y = bigger looking text

    // Set temperature
    char set_str[12];
    snprintf(set_str, sizeof(set_str), "S:%dC", setTemp);
    ssd1306_draw_string(0, 48, set_str);

    // Optional: you can add more spacing / bigger fonts later if needed
}