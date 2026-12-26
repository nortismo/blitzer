// Tells short from long presses of a bouncing button. Plain C, tested on the PC.
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "debounce.h"

#define LONG_PRESS_MS 1500

typedef enum {
    PRESS_NOTHING,
    PRESS_BEGINS,
    PRESS_SHORT,  // Reported at the release.
    PRESS_LONG,   // Reported while the button is still held.
} press_event_t;

typedef struct {
    debounce_t contact;
    bool open;  // A press has begun, and its length is not known yet.
    uint32_t begin_ms;
} press_length_t;

// A button that is held during start-up only counts after it was released.
void press_length_init(press_length_t *button, bool pressed, uint32_t now_ms);

// Call it every DEBOUNCE_SAMPLE_MS. Each press gives PRESS_BEGINS, then PRESS_SHORT or
// PRESS_LONG.
press_event_t press_length_sample(press_length_t *button, bool pressed, uint32_t now_ms);
