#include "global.h"

SystemState_t status = INIT;

/* Default durations (seconds): time_red == time_green + time_amber */
uint16_t time_red   = 5;
uint16_t time_green = 3;
uint16_t time_amber = 2;
