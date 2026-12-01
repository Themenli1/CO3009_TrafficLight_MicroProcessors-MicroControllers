#include "traffic_light.h"
#include "main.h"

static void write_signals(uint8_t road, uint8_t sig_a, uint8_t sig_b) {
    if (road == 1) {
        HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, sig_a ? GPIO_PIN_SET : GPIO_PIN_RESET);
        HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, sig_b ? GPIO_PIN_SET : GPIO_PIN_RESET);
    } else if (road == 2) {
        HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, sig_a ? GPIO_PIN_SET : GPIO_PIN_RESET);
        HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, sig_b ? GPIO_PIN_SET : GPIO_PIN_RESET);
    }
}

void traffic_set(uint8_t road, TrafficColor_t color) {
    /* TODO: Update (sig_a, sig_b) combinations from Step 3.2 hardware test */
    switch (color) {
        case TL_OFF:   write_signals(road, 0, 0); break;
        case TL_GREEN: write_signals(road, 0, 1); break;
        case TL_AMBER: write_signals(road, 1, 0); break;
        case TL_RED:   write_signals(road, 1, 1); break;
        default:       write_signals(road, 0, 0); break;
    }
}
