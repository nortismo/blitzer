// The steps from an accepted press to a sent ticket. Plain C, tested on the PC.
#pragma once

#include <stdbool.h>

typedef struct {
    bool (*make_ticket)(void *context);  // Takes the photo and draws the ticket.
    bool (*send_ticket)(void *context);
    void *context;
} steps_t;

typedef enum {
    TICKET_SENT,
    TICKET_NO_PHOTO,
    TICKET_NOT_SENT,
} outcome_t;

outcome_t sequence_run(const steps_t *steps);
