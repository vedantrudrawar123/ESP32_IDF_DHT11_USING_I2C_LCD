#include "driver/gpio.h"
#include "stdio.h"
#include "string.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "i2c_lcd.h"
#include "esp32-dht11.h"

#define CONFIG_DHT11_PIN GPIO_NUM_4
#define CONFIG_CONNECTION_TIMEOUT 5

void app_main(void)
{
    dht11_t dht11_sensor;
    dht11_sensor.dht11_pin = CONFIG_DHT11_PIN;

    gpio_reset_pin(CONFIG_DHT11_PIN);
    gpio_set_pull_mode(CONFIG_DHT11_PIN, GPIO_PULLUP_ONLY);

    i2c_master_init();
    lcd_init();
    lcd_clear();

    vTaskDelay(pdMS_TO_TICKS(2000));  // DHT11 stabilization

    char buffer[32];

    while (1)
    {
        if (dht11_read(&dht11_sensor, CONFIG_CONNECTION_TIMEOUT) == 0)
        {
            printf("[Temperature]> %.2f°C\n", dht11_sensor.temperature);
            printf("[Humidity]> %.2f%%\n", dht11_sensor.humidity);
            
            sprintf(buffer, "Temp: %.1fC", dht11_sensor.temperature);
            lcd_clear();
            lcd_set_cursor(0, 0);
            
            lcd_send_string(buffer);

            lcd_set_cursor(1, 0);
            sprintf(buffer, "Hum: %.1f%%", dht11_sensor.humidity);
            lcd_send_string(buffer);
        }
        else
        {
            ESP_LOGW("DHT11", "Read failed!");
            lcd_clear();
            lcd_set_cursor(0, 0);
            lcd_send_string("Sensor Error");
        }

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
