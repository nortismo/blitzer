// Button and ready light. A task of its own watches the button, also while a ticket is made.
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "press_rules.h"

esp_err_t trigger_start(void);
void trigger_set_state(state_t state);
void trigger_set_printer(bool connected);

// Waits for an accepted press and returns its time from esp_timer_get_time(). Presses are
// ignored from then on, until trigger_set_state(STATE_READY).
int64_t trigger_wait(void);
