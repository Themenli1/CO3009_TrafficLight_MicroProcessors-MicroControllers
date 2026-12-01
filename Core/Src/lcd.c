#include "lcd.h"
#include "main.h"
#include <stdio.h>

extern I2C_HandleTypeDef hi2c1;

void lcd_init(void) {
    /* TODO: Implement HD44780 I2C 4-bit initialization sequence */
}

void lcd_clear(void) {
    /* TODO: Send clear display command (0x01) */
}

void lcd_set_cursor(uint8_t row, uint8_t col) {
    /* TODO: Send DDRAM address command based on row (0/1) and col */
    (void)row;
    (void)col;
}

void lcd_print_str(const char *str) {
    /* TODO: Send characters via I2C1 to LCD_I2C_ADDR */
    (void)str;
}

void lcd_print_int(int32_t val) {
    char buf[16];
    snprintf(buf, sizeof(buf), "%ld", (long)val);
    lcd_print_str(buf);
}
