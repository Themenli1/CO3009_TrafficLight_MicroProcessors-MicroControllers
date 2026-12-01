#include "fsm_automatic.h"
#include "global.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "button.h"

void fsm_automatic_run(void) {
    switch (status) {
        case INIT:
            traffic_set(1, TL_RED);
            traffic_set(2, TL_GREEN);
            setTimer(0, time_green * 1000U);
            status = AUTO_RED1_GREEN2;
            break;

        case AUTO_RED1_GREEN2:
            traffic_set(1, TL_RED);
            traffic_set(2, TL_GREEN);
            if (timer_flag[0]) {
                status = AUTO_RED1_AMBER2;
                setTimer(0, time_amber * 1000U);
            }
            if (isButtonPressed(0)) {
                status = MAN_INIT;
            }
            break;

        case AUTO_RED1_AMBER2:
            traffic_set(1, TL_RED);
            traffic_set(2, TL_AMBER);
            if (timer_flag[0]) {
                status = AUTO_GREEN1_RED2;
                setTimer(0, time_green * 1000U);
            }
            if (isButtonPressed(0)) {
                status = MAN_INIT;
            }
            break;

        case AUTO_GREEN1_RED2:
            traffic_set(1, TL_GREEN);
            traffic_set(2, TL_RED);
            if (timer_flag[0]) {
                status = AUTO_AMBER1_RED2;
                setTimer(0, time_amber * 1000U);
            }
            if (isButtonPressed(0)) {
                status = MAN_INIT;
            }
            break;

        case AUTO_AMBER1_RED2:
            traffic_set(1, TL_AMBER);
            traffic_set(2, TL_RED);
            if (timer_flag[0]) {
                status = AUTO_RED1_GREEN2;
                setTimer(0, time_green * 1000U);
            }
            if (isButtonPressed(0)) {
                status = MAN_INIT;
            }
            break;

        default:
            break;
    }
}
