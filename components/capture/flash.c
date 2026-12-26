#include "flash.h"

#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "flash_rules.h"
#include "freertos/FreeRTOS.h"

#define PIN_FLASH GPIO_NUM_12

// AW3641E datasheet V1.3, page 13: the number of rising edges selects the brightness, and
// each level lasts 0.75-10 us. Tested in experiment 0002.
#define PULSES_50_PERCENT 6
#define PULSE_US 4

// The driver ends a flash after 180-310 ms, but then keeps the LED on at a lower current
// until the signal goes low.
#define FLASH_US (200 * 1000)

static const char *TAG = "flash";

static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
static flash_rules_t rules;
static esp_timer_handle_t off_timer;
static int64_t fired_at;
static int64_t on_time;

static void switch_off(void *arg)
{
    gpio_set_level(PIN_FLASH, 0);
    const int64_t now = esp_timer_get_time();
    portENTER_CRITICAL(&lock);
    on_time = now - fired_at;
    flash_rules_off(&rules, now);
    portEXIT_CRITICAL(&lock);
}

esp_err_t flash_init(void)
{
    // Low before the pin becomes an output, so the flash cannot light up here.
    ESP_RETURN_ON_ERROR(gpio_set_level(PIN_FLASH, 0), TAG, "level");
    const gpio_config_t pin = {
        .pin_bit_mask = 1ULL << PIN_FLASH,
        .mode = GPIO_MODE_INPUT_OUTPUT,  // Input too, to read the level back.
    };
    ESP_RETURN_ON_ERROR(gpio_config(&pin), TAG, "pin");
    flash_rules_init(&rules, esp_timer_get_time());
    const esp_timer_create_args_t timer = {.callback = switch_off, .name = "flash off"};
    return esp_timer_create(&timer, &off_timer);
}

bool flash_ready(void)
{
    portENTER_CRITICAL(&lock);
    const bool ready = flash_rules_ready(&rules, esp_timer_get_time());
    portEXIT_CRITICAL(&lock);
    return ready;
}

bool flash_fire(void)
{
    const int64_t now = esp_timer_get_time();
    portENTER_CRITICAL(&lock);
    const bool allowed = flash_rules_fire(&rules, now);
    if (allowed) {
        fired_at = now;
    }
    portEXIT_CRITICAL(&lock);
    if (!allowed) {
        ESP_LOGI(TAG, "no flash: still pausing");
        return false;
    }

    // The timer starts first: without it, nothing would switch the flash off.
    const esp_err_t err = esp_timer_start_once(off_timer, FLASH_US);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "no flash: timer: %s", esp_err_to_name(err));
        switch_off(NULL);
        return false;
    }
    // An interruption would stretch a pulse and change the brightness.
    portENTER_CRITICAL(&lock);
    for (int i = 0; i < PULSES_50_PERCENT; i++) {
        gpio_set_level(PIN_FLASH, 0);
        esp_rom_delay_us(PULSE_US);
        gpio_set_level(PIN_FLASH, 1);
        esp_rom_delay_us(PULSE_US);
    }
    portEXIT_CRITICAL(&lock);
    return true;
}

int flash_level(void)
{
    return gpio_get_level(PIN_FLASH);
}

int64_t flash_on_time_us(void)
{
    portENTER_CRITICAL(&lock);
    const int64_t time = on_time;
    portEXIT_CRITICAL(&lock);
    return time;
}
