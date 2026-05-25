#ifndef PUMP_CONTROLLER_H
#define PUMP_CONTROLLER_H

#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

void pump_controller_init(void);
void pump_controller_update(void);   // No-op - pump stays permanently ON

// Helper for ThingSpeak (returns current pump state)
bool pump_controller_is_on(void);

#ifdef __cplusplus
}
#endif

#endif // PUMP_CONTROLLER_H