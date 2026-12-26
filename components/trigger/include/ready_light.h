// Decides when the ready light is on. Plain C, tested on the PC.
#pragma once

#include <stdbool.h>
#include <stdint.h>

#define READY_LIGHT_BLINK_MS 500

typedef enum {
    LIGHT_OFF,       // A short press would be ignored.
    LIGHT_BLINKING,  // It would print without flash.
    LIGHT_ON,        // It would print with flash.
} light_mode_t;

typedef struct {
    light_mode_t mode;
    uint32_t blinking_since_ms;
} ready_light_t;

light_mode_t ready_light_mode(bool press_accepted, bool flash_ready);

// Call it regularly with the current mode. Returns whether the light is on now. Blinking
// begins with on.
bool ready_light_sample(ready_light_t *light, light_mode_t mode, uint32_t now_ms);
