#ifndef BUTTON_HANDLER_H
#define BUTTON_HANDLER_H

#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

// Global variable (shared with OLED, TEC controller, etc.)
// Defined in button_handler.c for now (can be moved to main.c later if needed)
extern int setTemp;

// Public functions
void button_handler_init(void);
void button_handler_update(void);   // Call this regularly from main loop

#ifdef __cplusplus
}
#endif

#endif // BUTTON_HANDLER_H