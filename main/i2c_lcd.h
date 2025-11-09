#ifndef I2C_LCD_H
#define I2C_LCD_H

#include "driver/i2c.h"

// ===== I2C LCD Configuration =====
#define LCD_ADDR 0x27   // Change to 0x3F if needed
#define I2C_MASTER_NUM I2C_NUM_0
#define I2C_MASTER_SDA_IO 21
#define I2C_MASTER_SCL_IO 22
#define I2C_MASTER_FREQ_HZ 100000

// ===== LCD Commands =====
#define LCD_CLEAR 0x01
#define LCD_RETURN_HOME 0x02
#define LCD_ENTRY_MODE_SET 0x04
#define LCD_DISPLAY_CONTROL 0x08
#define LCD_FUNCTION_SET 0x20
#define LCD_SET_DDRAM_ADDR 0x80

#define LCD_ENTRY_LEFT 0x02
#define LCD_DISPLAY_ON 0x04
#define LCD_2LINE 0x08
#define LCD_5x8DOTS 0x00

// ===== Public Function Prototypes =====
void i2c_master_init(void);
void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_send_string(char *str);

#endif // I2C_LCD_H
