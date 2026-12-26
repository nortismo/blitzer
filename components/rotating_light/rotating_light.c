#include "rotating_light.h"

#include <stdbool.h>

#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_rom_sys.h"

// The pin supplies the light, see experiment 0006. Its drive strength stays at the default.
#define PIN_ROTATING_LIGHT GPIO_NUM_13

static const char *TAG = "rotating light";

// The level needs up to 100 us to rise at this drive strength, see experiment 0006.
#define SETTLE_US 1000

static bool on;

static void log_state(void)
{
    esp_rom_delay_us(SETTLE_US);
    // A low level while the light is on means that it draws too much current.
    ESP_LOGI(TAG, "%s, signal %d", on ? "on" : "off", gpio_get_level(PIN_ROTATING_LIGHT));
}

esp_err_t rotating_light_init(void)
{
    // Low before the pin becomes an output, so the light cannot flicker here.
    ESP_RETURN_ON_ERROR(gpio_set_level(PIN_ROTATING_LIGHT, 0), TAG, "level");
    const gpio_config_t pin = {
        .pin_bit_mask = 1ULL << PIN_ROTATING_LIGHT,
        .mode = GPIO_MODE_INPUT_OUTPUT,  // Input too, to read the level back.
    };
    ESP_RETURN_ON_ERROR(gpio_config(&pin), TAG, "pin");
    log_state();
    return ESP_OK;
}

void rotating_light_toggle(void)
{
    on = !on;
    gpio_set_level(PIN_ROTATING_LIGHT, on);
    log_state();
}
