#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include <stdint.h>

#define NUM_BUTTONS 4

void    button_init(void);
void    button_read(void);               /* Schedule every 10 ms */
uint8_t isButtonPressed(uint8_t index);  /* Returns 1 once per press */
uint8_t isButtonLongPressed(uint8_t index);

#endif /* INC_BUTTON_H_ */
