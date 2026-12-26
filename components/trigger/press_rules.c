#include "press_rules.h"

press_t press_rules_judge(const press_rules_t *rules)
{
    switch (rules->state) {
        case STATE_STARTING:
            return PRESS_IGNORED_STARTING;
        case STATE_BUSY:
            return PRESS_IGNORED_BUSY;
        case STATE_READY:
            return rules->printer_connected ? PRESS_ACCEPTED : PRESS_IGNORED_NO_PRINTER;
        default:
            return PRESS_IGNORED_FAILED;
    }
}

press_t press_rules_press(press_rules_t *rules, press_t begin)
{
    const press_t press = begin == PRESS_ACCEPTED ? press_rules_judge(rules) : begin;
    if (press == PRESS_ACCEPTED) {
        rules->state = STATE_BUSY;
    }
    return press;
}

bool press_rules_light(const press_rules_t *rules)
{
    return press_rules_judge(rules) == PRESS_ACCEPTED;
}
