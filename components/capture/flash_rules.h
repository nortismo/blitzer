// Decides whether the flash may fire. Plain C, tested on the PC.
#pragma once

#include <stdbool.h>
#include <stdint.h>

// M5Stack recommends 8 to 15 s between flashes to avoid overheating.
#define FLASH_PAUSE_US (15 * 1000 * 1000)

typedef struct {
    bool on;
    int64_t pause_start_us;
} flash_rules_t;

// Starts with a pause, because a restart hides when the last flash was.
void flash_rules_init(flash_rules_t *rules, int64_t now_us);

// Whether the flash may fire now.
bool flash_rules_ready(const flash_rules_t *rules, int64_t now_us);

// Marks the flash as on and returns true if it may fire. Otherwise changes nothing.
bool flash_rules_fire(flash_rules_t *rules, int64_t now_us);

// Call it when the flash went off. The pause counts from here.
void flash_rules_off(flash_rules_t *rules, int64_t now_us);
