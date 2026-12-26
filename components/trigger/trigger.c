#include "trigger.h"

#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "press_length.h"

#define PIN_BUTTON GPIO_NUM_14  // Pressed = low.
#define PIN_LIGHT GPIO_NUM_21   // LED 21/D13 on the board.

static const char *TAG = "trigger";

static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
static press_rules_t rules = {.state = STATE_STARTING};
static QueueHandle_t accepted;
static void (*long_press)(void);

static bool is_pressed(void)
{
    return gpio_get_level(PIN_BUTTON) == 0;
}

static uint32_t now_ms(void)
{
    return (uint32_t)(esp_timer_get_time() / 1000);
}

static press_t judge_now(void)
{
    portENTER_CRITICAL(&lock);
    const press_t press = press_rules_judge(&rules);
    portEXIT_CRITICAL(&lock);
    return press;
}

static void handle_short_press(press_t begin)
{
    static const char *const REASONS[] = {
        [PRESS_IGNORED_STARTING] = "the device is starting",
        [PRESS_IGNORED_NO_PRINTER] = "the printer is not connected",
        [PRESS_IGNORED_BUSY] = "a ticket is being made",
        [PRESS_IGNORED_FAILED] = "the start-up failed",
    };
    const int64_t time = esp_timer_get_time();
    portENTER_CRITICAL(&lock);
    const press_t press = press_rules_press(&rules, begin);
    portEXIT_CRITICAL(&lock);
    if (press == PRESS_ACCEPTED) {
        gpio_set_level(PIN_LIGHT, 0);
        xQueueOverwrite(accepted, &time);
        ESP_LOGI(TAG, "press accepted");
    } else {
        ESP_LOGW(TAG, "press ignored: %s", REASONS[press]);
    }
}

static void watch_button(void *arg)
{
    press_length_t button;
    press_t begin = PRESS_IGNORED_STARTING;
    press_length_init(&button, is_pressed(), now_ms());
    TickType_t wake = xTaskGetTickCount();
    while (true) {
        switch (press_length_sample(&button, is_pressed(), now_ms())) {
            case PRESS_BEGINS:
                begin = judge_now();
                break;
            case PRESS_SHORT:
                handle_short_press(begin);
                break;
            case PRESS_LONG:
                ESP_LOGI(TAG, "long press");
                long_press();
                break;
            case PRESS_NOTHING:
                break;
        }
        portENTER_CRITICAL(&lock);
        const bool light = press_rules_light(&rules);
        portEXIT_CRITICAL(&lock);
        gpio_set_level(PIN_LIGHT, light);
        xTaskDelayUntil(&wake, pdMS_TO_TICKS(DEBOUNCE_SAMPLE_MS));
    }
}

esp_err_t trigger_start(void (*on_long_press)(void))
{
    long_press = on_long_press;
    ESP_RETURN_ON_ERROR(gpio_set_level(PIN_LIGHT, 0), TAG, "light");
    const gpio_config_t light = {
        .pin_bit_mask = 1ULL << PIN_LIGHT,
        .mode = GPIO_MODE_OUTPUT,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&light), TAG, "light");
    const gpio_config_t button = {
        .pin_bit_mask = 1ULL << PIN_BUTTON,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&button), TAG, "button");
    vTaskDelay(pdMS_TO_TICKS(DEBOUNCE_SAMPLE_MS));  // Let the pull-up charge the cable.

    accepted = xQueueCreate(1, sizeof(int64_t));
    ESP_RETURN_ON_FALSE(accepted, ESP_ERR_NO_MEM, TAG, "queue");
    // Above the main task, so that calculating the ticket does not delay it.
    ESP_RETURN_ON_FALSE(xTaskCreate(watch_button, "trigger", 4096, NULL, 5, NULL) == pdPASS,
                        ESP_ERR_NO_MEM, TAG, "task");
    return ESP_OK;
}

void trigger_set_state(state_t state)
{
    portENTER_CRITICAL(&lock);
    rules.state = state;
    portEXIT_CRITICAL(&lock);
}

void trigger_set_printer(bool connected)
{
    portENTER_CRITICAL(&lock);
    rules.printer_connected = connected;
    portEXIT_CRITICAL(&lock);
}

int64_t trigger_wait(void)
{
    int64_t time;
    xQueueReceive(accepted, &time, portMAX_DELAY);
    return time;
}
