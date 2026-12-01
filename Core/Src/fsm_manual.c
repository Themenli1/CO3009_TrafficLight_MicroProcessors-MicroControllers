#include "fsm_manual.h"
#include "global.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "button.h"

#define MANUAL_AMBER_MS 2000U

void fsm_manual_run(void) {
    switch (status) {
        case MAN_INIT:
            traffic_set(1, TL_RED);
            traffic_set(2, TL_GREEN);
            status = MAN_RED1_GREEN2;
            break;

        case MAN_RED1_GREEN2:
            traffic_set(1, TL_RED);
            traffic_set(2, TL_GREEN);
            if (isButtonPressed(1)) {
                status = MAN_RED1_AMBER2;
                setTimer(1, MANUAL_AMBER_MS);
            } else if (isButtonPressed(0)) {
                status = TUN_INIT;
            }
            break;

        case MAN_RED1_AMBER2:
            traffic_set(1, TL_RED);
            traffic_set(2, TL_AMBER);
            if (timer_flag[1]) {
                status = MAN_GREEN1_RED2;
            } else if (isButtonPressed(0)) {
                status = TUN_INIT;
            }
            break;

        case MAN_GREEN1_RED2:
            traffic_set(1, TL_GREEN);
            traffic_set(2, TL_RED);
            if (isButtonPressed(1)) {
                status = MAN_AMBER1_RED2;
                setTimer(1, MANUAL_AMBER_MS);
            } else if (isButtonPressed(0)) {
                status = TUN_INIT;
            }
            break;

        case MAN_AMBER1_RED2:
            traffic_set(1, TL_AMBER);
            traffic_set(2, TL_RED);
            if (timer_flag[1]) {
                status = MAN_RED1_GREEN2;
            } else if (isButtonPressed(0)) {
                status = TUN_INIT;
            }
            break;

        default:
            break;
    }
}
