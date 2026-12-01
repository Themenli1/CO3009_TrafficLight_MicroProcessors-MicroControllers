#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include <stdint.h>

#define MAX_TIMERS 4

extern uint8_t timer_flag[MAX_TIMERS];

void setTimer(uint8_t index, uint32_t duration_ms);
void timer_run(void); /* Schedule every 10 ms */

#endif /* INC_SOFTWARE_TIMER_H_ */
