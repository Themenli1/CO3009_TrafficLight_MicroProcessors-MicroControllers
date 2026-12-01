#ifndef INC_LCD_H_
#define INC_LCD_H_

#include <stdint.h>

/* TODO: Confirm 7-bit LCD address from Step 3.4 I2C scan (commonly 0x27 or 0x3F) */
#define LCD_I2C_ADDR (0x27 << 1)

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_print_str(const char *str);
void lcd_print_int(int32_t val);

#endif /* INC_LCD_H_ */
