// Decides whether a short press starts a ticket. Plain C, tested on the PC.
#pragma once

#include <stdbool.h>

typedef enum {
    STATE_STARTING,
    STATE_READY,
    STATE_BUSY,
    STATE_FAILED,  // Until the next restart.
} state_t;

typedef enum {
    PRESS_ACCEPTED,
    PRESS_IGNORED_STARTING,
    PRESS_IGNORED_NO_PRINTER,
    PRESS_IGNORED_BUSY,
    PRESS_IGNORED_FAILED,
} press_t;

typedef struct {
    state_t state;
    bool printer_connected;
} press_rules_t;

// What would happen to a press now. Keep the result when a press begins.
press_t press_rules_judge(const press_rules_t *rules);

// Call it when a short press ends, with the judgement from its beginning. It must be accepted
// at both times. Makes the device busy if it is. Set STATE_READY after the ticket.
press_t press_rules_press(press_rules_t *rules, press_t begin);

// Whether a short press would be accepted now. The ready light is off otherwise.
bool press_rules_light(const press_rules_t *rules);
