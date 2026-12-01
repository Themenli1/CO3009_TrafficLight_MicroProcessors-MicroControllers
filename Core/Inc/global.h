#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

/* System operating modes and FSM states */
typedef enum {
    INIT = 0,

    AUTO_RED1_GREEN2,
    AUTO_RED1_AMBER2,
    AUTO_GREEN1_RED2,
    AUTO_AMBER1_RED2,

    MAN_INIT,
    MAN_RED1_GREEN2,
    MAN_RED1_AMBER2,
    MAN_GREEN1_RED2,
    MAN_AMBER1_RED2,

    TUN_INIT,
    TUN_RED,
    TUN_GREEN,
    TUN_AMBER,
    TUN_VALIDATE
} SystemState_t;

extern SystemState_t status;

/* Durations in seconds */
extern uint16_t time_red;
extern uint16_t time_green;
extern uint16_t time_amber;

#endif /* INC_GLOBAL_H_ */
