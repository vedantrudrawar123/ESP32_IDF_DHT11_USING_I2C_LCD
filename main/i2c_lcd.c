#include "i2c_lcd.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#define WRITE_BIT I2C_MASTER_WRITE
#define ACK_CHECK_EN true
#define LCD_BACKLIGHT 0x08
#define ENABLE_BIT 0x04

static const char *TAG = "I2C_LCD";

static void lcd_send_nibble(uint8_t data)
{
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (LCD_ADDR << 1) | WRITE_BIT, ACK_CHECK_EN);
    i2c_master_write_byte(cmd, data | LCD_BACKLIGHT, ACK_CHECK_EN);
    i2c_master_stop(cmd);
    i2c_master_cmd_begin(I2C_MASTER_NUM, cmd, pdMS_TO_TICKS(100));
    i2c_cmd_link_delete(cmd);
}

static void lcd_send_cmd(uint8_t cmd)
{
    uint8_t high = cmd & 0xF0;
    uint8_t low = (cmd << 4) & 0xF0;

    lcd_send_nibble(high | ENABLE_BIT);
    lcd_send_nibble(high);
    lcd_send_nibble(low | ENABLE_BIT);
    lcd_send_nibble(low);
    vTaskDelay(pdMS_TO_TICKS(2));
}

static void lcd_send_data(uint8_t data)
{
    uint8_t high = (data & 0xF0) | 0x01;
    uint8_t low = ((data << 4) & 0xF0) | 0x01;

    lcd_send_nibble(high | ENABLE_BIT);
    lcd_send_nibble(high);
    lcd_send_nibble(low | ENABLE_BIT);
    lcd_send_nibble(low);
}

void i2c_master_init(void)
{
    ESP_LOGI(TAG, "Initializing I2C master...");
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ
    };
    i2c_param_config(I2C_MASTER_NUM, &conf);
    i2c_driver_install(I2C_MASTER_NUM, conf.mode, 0, 0, 0);
}

void lcd_init(void)
{
    vTaskDelay(pdMS_TO_TICKS(50));
    lcd_send_cmd(0x30);
    vTaskDelay(pdMS_TO_TICKS(5));
    lcd_send_cmd(0x30);
    vTaskDelay(pdMS_TO_TICKS(1));
    lcd_send_cmd(0x30);
    lcd_send_cmd(0x20);  // 4-bit mode

    lcd_send_cmd(LCD_FUNCTION_SET | LCD_2LINE | LCD_5x8DOTS);
    lcd_send_cmd(LCD_DISPLAY_CONTROL | LCD_DISPLAY_ON);
    lcd_send_cmd(LCD_CLEAR);
    lcd_send_cmd(LCD_ENTRY_MODE_SET | LCD_ENTRY_LEFT);
    vTaskDelay(pdMS_TO_TICKS(2));

    ESP_LOGI(TAG, "LCD Initialized!");
}

void lcd_clear(void)
{
    lcd_send_cmd(LCD_CLEAR);
    vTaskDelay(pdMS_TO_TICKS(2));
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    uint8_t row_offsets[] = {0x00, 0x40};
    lcd_send_cmd(LCD_SET_DDRAM_ADDR | (col + row_offsets[row]));
}

void lcd_send_string(char *str)
{
    while (*str)
    {
        lcd_send_data(*str++);
    }
}
