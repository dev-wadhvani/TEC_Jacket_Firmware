#ifndef TEMPERATURE_MONITORING_H
#define TEMPERATURE_MONITORING_H

#include "config.h"
#include "onewire_bus.h"
#include "ds18b20.h"

#ifdef __cplusplus
extern "C" {
#endif

// Global temperature variables (exact same names as Arduino sketch)
extern float currentTemp;
extern float sensor2Temp;
extern float sensor3Temp;

// Public functions
void temperature_monitoring_init(void);
void temperature_monitoring_update(void);   // Call regularly (replaces readTemperatures())

#ifdef __cplusplus
}
#endif

#endif // TEMPERATURE_MONITORING_H