// Button and ready light. A task of its own watches the button, also while a ticket is made.
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "press_rules.h"

// Asks flash_ready whether a photo would get a flash, to show it with the ready light.
// Calls on_long_press for each long press, in any state. Both run in the task that watches
// the button, so they must return within a few milliseconds.
esp_err_t trigger_start(void (*on_long_press)(void), bool (*flash_ready)(void));
void trigger_set_state(state_t state);
void trigger_set_printer(bool connected);

// Waits for an accepted short press and returns the time of its release from
// esp_timer_get_time(). Short presses are ignored from then on, until
// trigger_set_state(STATE_READY).
int64_t trigger_wait(void);
