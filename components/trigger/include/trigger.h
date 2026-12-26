// Button and ready light. A task of its own watches the button, also while a ticket is made.
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "press_rules.h"

// Calls on_long_press for each long press, in any state. It runs in the task that watches the
// button, so it must return within a few milliseconds.
esp_err_t trigger_start(void (*on_long_press)(void));
void trigger_set_state(state_t state);
void trigger_set_printer(bool connected);

// Waits for an accepted short press and returns the time of its release from
// esp_timer_get_time(). Short presses are ignored from then on, until
// trigger_set_state(STATE_READY).
int64_t trigger_wait(void);
