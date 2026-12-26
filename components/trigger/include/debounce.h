// Recognises presses of a bouncing button. Plain C, tested on the PC.
#pragma once

#include <stdbool.h>
#include <stdint.h>

// Above the 7 ms of bounce and below the shortest press of 59 ms, see experiment 0003.
#define DEBOUNCE_MS 20
#define DEBOUNCE_SAMPLE_MS 10

typedef struct {
    bool stable;  // Accepted state, true = pressed.
    bool latest;
    uint32_t changed_ms;
} debounce_t;

// A button that is held during start-up only counts after it was released.
void debounce_init(debounce_t *button, bool pressed, uint32_t now_ms);

// Call it every DEBOUNCE_SAMPLE_MS. Returns true once for each press.
bool debounce_sample(debounce_t *button, bool pressed, uint32_t now_ms);
