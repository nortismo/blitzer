// Experiment 0003: count button presses and record the raw contact bounce.
// One reset is one test run; tools/read_board.py resets the board and shows the log.

#include <inttypes.h>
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

#define PIN_FLASH GPIO_NUM_12  // Held low, so the flash unit stays off.
#define PIN_READY GPIO_NUM_21  // LED on the board, see show_state().

// Both buttons connect the pin to ground, so pressed = low.
static const struct {
    gpio_num_t pin;
    const char *name;
} BUTTONS[] = {
    {GPIO_NUM_47, "onboard"},   // 5.1 kOhm and 100 nF on the board hide most bounce.
    {GPIO_NUM_14, "external"},  // D10 on the board, internal pull-up only.
};
#define BUTTON_COUNT 2
#define PRESSED 0
#define RELEASED 1

#define SETTLE_US 20000  // The measured bounce has pauses of up to 1.3 ms between edges.
static const uint32_t REPLAY_US[] = {100, 500, 1000, 2000, 5000, 10000, 20000, 50000};

// A run ends when no button is held and nothing happened for this long. The longer limit
// applies until the first press, so a disturbance does not end the run.
#define FIRST_PRESS_US (180 * 1000000LL)
#define QUIET_US (10 * 1000000LL)
#define RUN_LIMIT_US (400 * 1000000LL)

typedef struct {
    uint32_t time_us;
    uint8_t button;
    uint8_t level;
} edge_t;

#define MAX_EDGES 8192
static edge_t edges[MAX_EDGES];
static volatile uint32_t edge_count;
static volatile uint32_t edges_lost;

// Runs on the same core as app_main, so the main loop never sees a half-written edge.
static void on_edge(void *arg)
{
    const uint32_t button = (uint32_t)arg;
    const uint32_t n = edge_count;
    if (n == MAX_EDGES) {
        edges_lost++;
        return;
    }
    edges[n] = (edge_t){
        .time_us = (uint32_t)esp_timer_get_time(),
        .button = button,
        .level = gpio_get_level(BUTTONS[button].pin),
    };
    edge_count = n + 1;
}

// Accepts a new level once it was stable for settle_us. It only uses the recorded times,
// so the live count and the replay with other settle times follow the same rules.
typedef struct {
    const char *name;  // NULL: replay, print nothing
    uint32_t settle_us;
    int stable;
    int latest;
    uint32_t burst_start, last_edge, burst_edges;
    uint32_t pressed_at;
    int presses;
    int glitches;  // Edges that did not lead to a new stable level.
} debouncer_t;

static void settle(debouncer_t *d, uint32_t now)
{
    if (d->burst_edges == 0 || (int32_t)(now - d->last_edge) < (int32_t)d->settle_us) {
        return;
    }
    const uint32_t bounce = d->last_edge - d->burst_start;
    const char *what = "GLITCH";
    uint32_t held_ms = 0;
    if (d->latest == d->stable) {
        d->glitches++;
    } else if (d->latest == PRESSED) {
        what = "PRESS";
        d->presses++;
        d->pressed_at = d->burst_start;
    } else {
        what = "RELEASE";
        held_ms = (d->burst_start - d->pressed_at) / 1000;
    }
    d->stable = d->latest;
    if (d->name) {
        printf("%s %s: count=%d t=%" PRIu32 " ms edges=%" PRIu32 " bounce=%" PRIu32 " us",
               what, d->name, d->presses, d->burst_start / 1000, d->burst_edges, bounce);
        printf(held_ms ? " held=%" PRIu32 " ms\n" : "\n", held_ms);
    }
    d->burst_edges = 0;
}

static void add_edge(debouncer_t *d, const edge_t *edge)
{
    settle(d, edge->time_us);
    if (d->burst_edges++ == 0) {
        d->burst_start = edge->time_us;
    }
    d->last_edge = edge->time_us;
    d->latest = edge->level;
}

// The LED is on while presses are recorded, and inverted while a contact is closed. This
// shows wiring problems without looking at the log.
static void show_state(bool recording)
{
    bool closed = false;
    for (int i = 0; i < BUTTON_COUNT; i++) {
        closed |= gpio_get_level(BUTTONS[i].pin) == PRESSED;
    }
    gpio_set_level(PIN_READY, recording != closed);
}

static esp_err_t set_up_pins(void)
{
    // Low before the pin becomes an output, so the flash cannot light up here.
    ESP_RETURN_ON_ERROR(gpio_set_level(PIN_FLASH, 0), TAG, "flash level");
    ESP_RETURN_ON_ERROR(gpio_set_level(PIN_READY, 0), TAG, "LED level");
    const gpio_config_t outputs = {
        .pin_bit_mask = 1ULL << PIN_FLASH | 1ULL << PIN_READY,
        .mode = GPIO_MODE_INPUT_OUTPUT,  // Input too, to read the level back.
    };
    ESP_RETURN_ON_ERROR(gpio_config(&outputs), TAG, "outputs");

    ESP_RETURN_ON_ERROR(gpio_install_isr_service(0), TAG, "interrupts");
    for (uint32_t i = 0; i < BUTTON_COUNT; i++) {
        const gpio_config_t input = {
            .pin_bit_mask = 1ULL << BUTTONS[i].pin,
            .mode = GPIO_MODE_INPUT,
            .pull_up_en = GPIO_PULLUP_ENABLE,
            .intr_type = GPIO_INTR_ANYEDGE,
        };
        ESP_RETURN_ON_ERROR(gpio_config(&input), TAG, "button");
        ESP_RETURN_ON_ERROR(gpio_isr_handler_add(BUTTONS[i].pin, on_edge, (void *)i), TAG,
                            "handler");
    }
    esp_rom_delay_us(5000);  // Let the pull-ups charge the cable and the capacitor.
    return ESP_OK;
}

static esp_err_t run(void)
{
    static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
    int initial[BUTTON_COUNT];
    debouncer_t live[BUTTON_COUNT];

    ESP_RETURN_ON_ERROR(set_up_pins(), TAG, "pins");
    portENTER_CRITICAL(&lock);
    edge_count = 0;
    for (int i = 0; i < BUTTON_COUNT; i++) {
        initial[i] = gpio_get_level(BUTTONS[i].pin);
    }
    portEXIT_CRITICAL(&lock);

    for (int i = 0; i < BUTTON_COUNT; i++) {
        // A button held during start-up begins as "pressed" and is therefore not counted.
        live[i] = (debouncer_t){.name = BUTTONS[i].name, .settle_us = SETTLE_US,
                                .stable = initial[i], .latest = initial[i]};
        printf("START %s: GPIO%d %s\n", BUTTONS[i].name, (int)BUTTONS[i].pin,
               initial[i] == PRESSED ? "HELD, not counted" : "released");
    }
    printf("READY\n");

    esp_err_t result = ESP_OK;
    const int64_t start = esp_timer_get_time();
    uint32_t done = 0;
    int64_t next_status = 0;
    while (true) {
        const int64_t now = esp_timer_get_time();  // Before reading the edges.
        while (done < edge_count) {
            add_edge(&live[edges[done].button], &edges[done]);
            done++;
        }
        bool idle = true;
        int presses = 0;
        show_state(true);
        for (int i = 0; i < BUTTON_COUNT; i++) {
            settle(&live[i], (uint32_t)now);
            idle &= live[i].stable == RELEASED && live[i].burst_edges == 0;
            presses += live[i].presses;
        }
        // Repeated, because the first lines after a reset can get lost on USB.
        if (done == 0 && now >= next_status) {
            next_status = now + 3 * 1000000LL;
            printf("WAITING flash_pin=%d", gpio_get_level(PIN_FLASH));
            for (int i = 0; i < BUTTON_COUNT; i++) {
                printf(" %s=%s", BUTTONS[i].name,
                       live[i].stable == PRESSED ? "held" : "released");
            }
            printf("\n");
        }
        const int64_t quiet = now - (done ? edges[done - 1].time_us : start);
        if (idle && quiet > (presses ? QUIET_US : FIRST_PRESS_US)) {
            break;
        }
        if (now - start > RUN_LIMIT_US) {
            result = ESP_ERR_TIMEOUT;
            break;
        }
        vTaskDelay(1);
    }
    for (int i = 0; i < BUTTON_COUNT; i++) {
        gpio_intr_disable(BUTTONS[i].pin);
    }
    show_state(false);

    for (uint32_t i = 0; i < done; i++) {
        printf("EDGE %s %" PRIu32 " %d\n", BUTTONS[edges[i].button].name, edges[i].time_us,
               edges[i].level);
    }
    for (int i = 0; i < BUTTON_COUNT; i++) {
        for (int r = 0; r < sizeof(REPLAY_US) / sizeof(REPLAY_US[0]); r++) {
            debouncer_t d = {.settle_us = REPLAY_US[r], .stable = initial[i],
                             .latest = initial[i]};
            for (uint32_t e = 0; e < done; e++) {
                if (edges[e].button == i) {
                    add_edge(&d, &edges[e]);
                }
            }
            settle(&d, d.last_edge + d.settle_us);
            printf("REPLAY %s: settle=%" PRIu32 " us presses=%d glitches=%d\n",
                   BUTTONS[i].name, REPLAY_US[r], d.presses, d.glitches);
        }
    }
    for (int i = 0; i < BUTTON_COUNT; i++) {
        printf("RESULT %s: presses=%d glitches=%d\n", BUTTONS[i].name, live[i].presses,
               live[i].glitches);
    }
    // 1 = power on, 9 = brownout; see esp_reset_reason_t.
    printf("RESULT edges=%" PRIu32 " lost=%" PRIu32 " reset_reason=%d\n", done, edges_lost,
           (int)esp_reset_reason());
    return edges_lost ? ESP_ERR_NO_MEM : result;
}

void app_main(void)
{
    // With the driver installed, output waits for the PC instead of being dropped.
    usb_serial_jtag_driver_config_t usb_config = USB_SERIAL_JTAG_DRIVER_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&usb_config));
    usb_serial_jtag_vfs_use_driver();

    const esp_err_t err = run();
    printf("\nDONE %s\n", esp_err_to_name(err));

    while (true) {
        show_state(false);
        vTaskDelay(1);
    }
}
