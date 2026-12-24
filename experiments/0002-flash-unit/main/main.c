// Experiment 0002: fire the flash unit on its own, without the camera.
// tools/read_board.py resets the board and shows the log.

#include <stdbool.h>
#include <stdio.h>

#include "driver/gpio.h"
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_check.h"
#include "esp_rom_sys.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "experiment";

// D12 on the board. Not used by the camera, buttons or LED, and not a strapping pin.
#define PIN_FLASH GPIO_NUM_12

// AW3641E datasheet V1.3: the number of rising edges selects the LED current, each
// level lasts 0.75-10 us, and more than 500 us low switches the driver off.
#define PULSES_30_PERCENT 8
#define PULSES_50_PERCENT 6
#define PULSE_US 4
#define OFF_US 600

// The driver ends a flash after 180-310 ms, but then keeps the LED on at a lower current
// until the signal goes low.
#define FLASH_MS 200

// M5Stack recommends 8-15 s between flashes. Also waited after a reset, because the
// firmware cannot know when the last flash was.
#define PAUSE_MS 15000

static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;

// The unit has 10 kOhm from signal to ground, which wins against the internal pull-up of
// about 45 kOhm. A high level therefore means that the signal or ground wire is open.
// 30 us is shorter than the 50 us the driver needs to wake up, so the LED stays off.
static bool signal_and_ground_connected(void)
{
    portENTER_CRITICAL(&lock);
    gpio_set_direction(PIN_FLASH, GPIO_MODE_INPUT);
    gpio_set_pull_mode(PIN_FLASH, GPIO_PULLUP_ONLY);
    esp_rom_delay_us(30);
    const int level = gpio_get_level(PIN_FLASH);
    gpio_set_pull_mode(PIN_FLASH, GPIO_FLOATING);
    gpio_set_level(PIN_FLASH, 0);
    gpio_set_direction(PIN_FLASH, GPIO_MODE_INPUT_OUTPUT);
    portEXIT_CRITICAL(&lock);
    esp_rom_delay_us(OFF_US);
    return level == 0;
}

static void fire(int number, int percent, int pulses)
{
    const bool connected = signal_and_ground_connected();
    printf("FLASH %d: %d %%, signal and ground wires %s\n", number, percent,
           connected ? "ok" : "OPEN");
    fflush(stdout);

    // An interruption would stretch a pulse and change the brightness.
    portENTER_CRITICAL(&lock);
    for (int i = 0; i < pulses; i++) {
        gpio_set_level(PIN_FLASH, 0);
        esp_rom_delay_us(PULSE_US);
        gpio_set_level(PIN_FLASH, 1);
        esp_rom_delay_us(PULSE_US);
    }
    portEXIT_CRITICAL(&lock);

    const int64_t start = esp_timer_get_time();
    const int high = gpio_get_level(PIN_FLASH);
    vTaskDelay(pdMS_TO_TICKS(FLASH_MS));
    gpio_set_level(PIN_FLASH, 0);
    printf("FLASH %d: off after %lld ms, signal level was %s\n", number,
           (esp_timer_get_time() - start) / 1000, high ? "high (ok)" : "LOW (shorted?)");
}

static esp_err_t run(void)
{
    // Low before the pin becomes an output, so the LED cannot light up here.
    ESP_RETURN_ON_ERROR(gpio_set_level(PIN_FLASH, 0), TAG, "flash pin level");
    const gpio_config_t config = {
        .pin_bit_mask = 1ULL << PIN_FLASH,
        .mode = GPIO_MODE_INPUT_OUTPUT,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&config), TAG, "flash pin");

    // 1 = power on, 9 = brownout; see esp_reset_reason_t.
    printf("RESET reason=%d\n", (int)esp_reset_reason());

    const int percent[] = {30, 30, 30, 50};
    for (int i = 0; i < 4; i++) {
        printf("WAIT %d s\n", PAUSE_MS / 1000);
        vTaskDelay(pdMS_TO_TICKS(PAUSE_MS));
        fire(i + 1, percent[i], percent[i] == 30 ? PULSES_30_PERCENT : PULSES_50_PERCENT);
    }
    return ESP_OK;
}

void app_main(void)
{
    // With the driver installed, output waits for the PC instead of being dropped.
    usb_serial_jtag_driver_config_t usb_config = USB_SERIAL_JTAG_DRIVER_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&usb_config));
    usb_serial_jtag_vfs_use_driver();

    const esp_err_t err = run();
    printf("\nDONE %s\n", esp_err_to_name(err));
}
