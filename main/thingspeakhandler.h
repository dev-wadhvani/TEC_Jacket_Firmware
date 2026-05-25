#ifndef THINGSPEAK_HANDLER_H
#define THINGSPEAK_HANDLER_H

#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

void thingspeak_handler_init(void);
void thingspeak_handler_update(void);   // Call regularly from main loop

// Public getter for OLED display
bool thingspeak_handler_is_wifi_connected(void);

#ifdef __cplusplus
}
#endif

#endif // THINGSPEAK_HANDLER_H