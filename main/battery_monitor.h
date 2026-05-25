#ifndef BATTERY_MONITOR_H
#define BATTERY_MONITOR_H

#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

void battery_monitor_init(void);
float battery_monitor_get_percent(void);   // Returns 0-100 %

#ifdef __cplusplus
}
#endif

#endif // BATTERY_MONITOR_H