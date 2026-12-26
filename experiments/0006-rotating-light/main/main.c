// Finds out whether GPIO13 can supply the rotating light: switches the light on for a short
// time with each drive strength and reads the level back.

#include <stdio.h>

#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define PIN_FLASH GPIO_NUM_12  // Held low, so that the flash unit stays dark.
#define PIN_LIGHT GPIO_NUM_13

static int level_with_pull(gpio_pull_mode_t pull)
{
    ESP_ERROR_CHECK(gpio_set_pull_mode(PIN_LIGHT, pull));
    vTaskDelay(pdMS_TO_TICKS(300));
    return gpio_get_level(PIN_LIGHT);
}

void app_main(void)
{
    gpio_set_level(PIN_FLASH, 0);
    ESP_ERROR_CHECK(gpio_set_direction(PIN_FLASH, GPIO_MODE_OUTPUT));
    vTaskDelay(pdMS_TO_TICKS(1000));

    ESP_ERROR_CHECK(gpio_reset_pin(PIN_LIGHT));
    ESP_ERROR_CHECK(gpio_set_direction(PIN_LIGHT, GPIO_MODE_INPUT));
    printf("pull-up: level %d\n", level_with_pull(GPIO_PULLUP_ONLY));
    printf("pull-down: level %d\n", level_with_pull(GPIO_PULLDOWN_ONLY));
    ESP_ERROR_CHECK(gpio_set_pull_mode(PIN_LIGHT, GPIO_FLOATING));

    static const int TIMES_US[] = {0, 10, 100, 1000, 10000, 100000};
    for (int strength = GPIO_DRIVE_CAP_0; strength <= GPIO_DRIVE_CAP_3; strength++) {
        gpio_set_level(PIN_LIGHT, 0);
        ESP_ERROR_CHECK(gpio_set_drive_capability(PIN_LIGHT, strength));
        ESP_ERROR_CHECK(gpio_set_direction(PIN_LIGHT, GPIO_MODE_INPUT_OUTPUT));
        vTaskDelay(pdMS_TO_TICKS(1500));
        int levels[6];
        gpio_set_level(PIN_LIGHT, 1);
        for (int i = 0; i < 6; i++) {
            esp_rom_delay_us(TIMES_US[i] - (i ? TIMES_US[i - 1] : 0));
            levels[i] = gpio_get_level(PIN_LIGHT);
        }
        int high = 0;
        for (int i = 0; i < 40; i++) {
            vTaskDelay(pdMS_TO_TICKS(10));
            high += gpio_get_level(PIN_LIGHT);
        }
        gpio_set_level(PIN_LIGHT, 0);
        printf("strength %d: level after 0/10/100/1000/10000/100000 us: %d %d %d %d %d %d, "
               "then high in %d of 40 samples\n",
               strength, levels[0], levels[1], levels[2], levels[3], levels[4], levels[5], high);
    }
    printf("DONE ESP_OK\n");
}
