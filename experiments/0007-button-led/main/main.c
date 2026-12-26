// Finds out whether 3.3 V from GPIO11 is enough for the LED in the button: stays on with each
// drive strength, then blinks while it counts presses. Repeats until the board is reset, so
// that the user can look at the LED at leisure. DONE is printed after the first round.

#include <stdbool.h>
#include <stdio.h>

#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define PIN_LED GPIO_NUM_11
#define PIN_BUTTON GPIO_NUM_14          // Pressed = low.
#define PIN_FLASH GPIO_NUM_12           // Held low, so that the flash unit stays dark.
#define PIN_ROTATING_LIGHT GPIO_NUM_13  // Held low as well.

#define SAMPLE_MS 10
#define ON_MS 5000
#define PAUSE_MS 1000
#define BLINK_MS 500
#define BLINKS 30

static int presses;

// Counts presses in the meantime. A level counts once it was the same for 20 ms.
static void wait_ms(int ms)
{
    static bool stable, latest;
    static int same;
    for (int i = 0; i < ms / SAMPLE_MS; i++) {
        vTaskDelay(pdMS_TO_TICKS(SAMPLE_MS));
        const bool pressed = gpio_get_level(PIN_BUTTON) == 0;
        same = pressed == latest ? same + 1 : 0;
        latest = pressed;
        if (same >= 2 && latest != stable) {
            stable = latest;
            if (stable) {
                printf("press %d\n", ++presses);
            }
        }
    }
}

static void hold_low(gpio_num_t pin)
{
    ESP_ERROR_CHECK(gpio_set_level(pin, 0));
    ESP_ERROR_CHECK(gpio_set_direction(pin, GPIO_MODE_OUTPUT));
}

// A wrong contact or touching clips connect the pin to GND and pull the level down.
static bool wiring_is_safe(void)
{
    ESP_ERROR_CHECK(gpio_set_level(PIN_LED, 0));
    ESP_ERROR_CHECK(gpio_set_drive_capability(PIN_LED, GPIO_DRIVE_CAP_0));
    ESP_ERROR_CHECK(gpio_set_direction(PIN_LED, GPIO_MODE_INPUT_OUTPUT));
    gpio_set_level(PIN_LED, 1);
    esp_rom_delay_us(1000);
    const int level = gpio_get_level(PIN_LED);
    gpio_set_level(PIN_LED, 0);
    printf("safety check: level %d\n", level);
    return level == 1;
}

void app_main(void)
{
    hold_low(PIN_FLASH);
    hold_low(PIN_ROTATING_LIGHT);
    ESP_ERROR_CHECK(gpio_set_direction(PIN_BUTTON, GPIO_MODE_INPUT));
    ESP_ERROR_CHECK(gpio_set_pull_mode(PIN_BUTTON, GPIO_PULLUP_ONLY));
    vTaskDelay(pdMS_TO_TICKS(1000));

    if (!wiring_is_safe()) {
        ESP_ERROR_CHECK(gpio_set_direction(PIN_LED, GPIO_MODE_DISABLE));
        printf("DONE ESP_FAIL: GPIO11 is connected to GND, check the clips\n");
        return;
    }
    for (int round = 1;; round++) {
        printf("round %d\n", round);
        for (int strength = GPIO_DRIVE_CAP_0; strength <= GPIO_DRIVE_CAP_3; strength++) {
            wait_ms(PAUSE_MS);
            ESP_ERROR_CHECK(gpio_set_drive_capability(PIN_LED, strength));
            gpio_set_level(PIN_LED, 1);
            wait_ms(ON_MS);
            printf("strength %d: level %d after %d s\n", strength, gpio_get_level(PIN_LED),
                   ON_MS / 1000);
            gpio_set_level(PIN_LED, 0);
        }
        ESP_ERROR_CHECK(gpio_set_drive_capability(PIN_LED, GPIO_DRIVE_CAP_DEFAULT));
        printf("blinking\n");
        for (int i = 0; i < BLINKS; i++) {
            wait_ms(BLINK_MS);
            gpio_set_level(PIN_LED, 1);
            wait_ms(BLINK_MS);
            gpio_set_level(PIN_LED, 0);
        }
        printf("presses so far: %d\n", presses);
        if (round == 1) {
            printf("DONE ESP_OK\n");
        }
    }
}
