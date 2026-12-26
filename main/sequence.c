#include "sequence.h"

outcome_t sequence_run(const steps_t *steps)
{
    if (!steps->make_ticket(steps->context)) {
        return TICKET_NO_PHOTO;
    }
    return steps->send_ticket(steps->context) ? TICKET_SENT : TICKET_NOT_SENT;
}
