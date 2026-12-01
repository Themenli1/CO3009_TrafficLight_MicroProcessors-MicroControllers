#include "button.h"
#include "main.h"

/* TODO: Verify active-low vs active-high in Step 3.3 */
#define BUTTON_PRESSED_STATE  GPIO_PIN_RESET
#define LONG_PRESS_TICKS      100 /* 100 * 10 ms = 1 s */

static uint8_t key_reg0[NUM_BUTTONS];
static uint8_t key_reg1[NUM_BUTTONS];
static uint8_t key_reg2[NUM_BUTTONS];
static uint8_t key_reg3[NUM_BUTTONS];

static uint8_t  button_flag[NUM_BUTTONS];
static uint8_t  long_press_flag[NUM_BUTTONS];
static uint16_t long_press_counter[NUM_BUTTONS];

static uint8_t read_raw_button(uint8_t index) {
    /* TODO: Map index 0..3 to BTN_0..BTN_3 GPIO_Port & Pin from .ioc */
    switch (index) {
        case 0: return (HAL_GPIO_ReadPin(BTN_0_GPIO_Port, BTN_0_Pin) == BUTTON_PRESSED_STATE) ? 1 : 0;
        case 1: return (HAL_GPIO_ReadPin(BTN_1_GPIO_Port, BTN_1_Pin) == BUTTON_PRESSED_STATE) ? 1 : 0;
        case 2: return (HAL_GPIO_ReadPin(BTN_2_GPIO_Port, BTN_2_Pin) == BUTTON_PRESSED_STATE) ? 1 : 0;
        case 3: return (HAL_GPIO_ReadPin(BTN_3_GPIO_Port, BTN_3_Pin) == BUTTON_PRESSED_STATE) ? 1 : 0;
        default: return 0;
    }
}

void button_init(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        key_reg0[i] = key_reg1[i] = key_reg2[i] = key_reg3[i] = 0;
        button_flag[i] = 0;
        long_press_flag[i] = 0;
        long_press_counter[i] = 0;
    }
}

void button_read(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        key_reg0[i] = key_reg1[i];
        key_reg1[i] = key_reg2[i];
        key_reg2[i] = read_raw_button(i);

        if ((key_reg0[i] == key_reg1[i]) && (key_reg1[i] == key_reg2[i])) {
            if (key_reg3[i] != key_reg2[i]) {
                key_reg3[i] = key_reg2[i];
                if (key_reg2[i] == 1) {
                    button_flag[i] = 1;
                    long_press_counter[i] = 0;
                } else {
                    long_press_flag[i] = 0;
                    long_press_counter[i] = 0;
                }
            } else if (key_reg2[i] == 1) {
                if (long_press_counter[i] < LONG_PRESS_TICKS) {
                    long_press_counter[i]++;
                } else {
                    long_press_flag[i] = 1;
                }
            }
        }
    }
}

uint8_t isButtonPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    if (button_flag[index]) {
        button_flag[index] = 0;
        return 1;
    }
    return 0;
}

uint8_t isButtonLongPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    return long_press_flag[index];
}
