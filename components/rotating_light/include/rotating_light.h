// The rotating light, powered directly by GPIO13.
#pragma once

#include "esp_err.h"

// Switches the light off.
esp_err_t rotating_light_init(void);

// Returns after about 1 ms. Not for use by several tasks.
void rotating_light_toggle(void);
