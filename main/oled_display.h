#ifndef OLED_DISPLAY_H
#define OLED_DISPLAY_H

#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

void oled_display_init(void);
void oled_display_update(float current_temp, bool wifi_connected, float battery_percent);

#ifdef __cplusplus
}
#endif

#endif // OLED_DISPLAY_H