// The flash unit on GPIO12.
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

// Holds the signal low and starts the first pause.
esp_err_t flash_init(void);

// Whether flash_fire() would fire now.
bool flash_ready(void);

// Fires unless the pause is still running, and returns at once. A timer switches the flash
// off again. Returns whether it fired.
bool flash_fire(void);

// Reads the signal back from the pin.
int flash_level(void);

// How long the last flash was on. Valid once it is off.
int64_t flash_on_time_us(void);
