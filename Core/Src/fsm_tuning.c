#include "fsm_tuning.h"
#include "global.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "button.h"
#include "lcd.h"

#define TIME_MIN 1
#define TIME_MAX 99

static uint16_t temp_red   = 0;
static uint16_t temp_green = 0;
static uint16_t temp_amber = 0;

static void adjust_duration(uint16_t *val) {
    if (isButtonPressed(2) && *val < TIME_MAX) {
        (*val)++;
    }
    if (isButtonPressed(3) && *val > TIME_MIN) {
        (*val)--;
    }
}

void fsm_tuning_run(void) {
    switch (status) {
        case TUN_INIT:
            temp_red   = time_red;
            temp_green = time_green;
            temp_amber = time_amber;
            traffic_set(1, TL_OFF);
            traffic_set(2, TL_OFF);
            status = TUN_RED;
            break;

        case TUN_RED:
            adjust_duration(&temp_red);
            if (isButtonPressed(1)) {
                status = TUN_GREEN;
            } else if (isButtonPressed(0)) {
                status = INIT;
            }
            break;

        case TUN_GREEN:
            adjust_duration(&temp_green);
            if (isButtonPressed(1)) {
                status = TUN_AMBER;
            } else if (isButtonPressed(0)) {
                status = INIT;
            }
            break;

        case TUN_AMBER:
            adjust_duration(&temp_amber);
            if (isButtonPressed(1)) {
                status = TUN_VALIDATE;
            } else if (isButtonPressed(0)) {
                status = INIT;
            }
            break;

        case TUN_VALIDATE:
            if (temp_red == (temp_green + temp_amber)) {
                time_red   = temp_red;
                time_green = temp_green;
                time_amber = temp_amber;
                lcd_clear();
                lcd_set_cursor(0, 0);
                lcd_print_str("SAVED!");
            } else {
                lcd_clear();
                lcd_set_cursor(0, 0);
                lcd_print_str("INVALID!");
            }
            status = TUN_RED;
            break;

        default:
            break;
    }
}
