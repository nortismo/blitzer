#include "flash_rules.h"

void flash_rules_init(flash_rules_t *rules, int64_t now_us)
{
    *rules = (flash_rules_t){.on = false, .pause_start_us = now_us};
}

bool flash_rules_fire(flash_rules_t *rules, int64_t now_us)
{
    if (rules->on || now_us - rules->pause_start_us < FLASH_PAUSE_US) {
        return false;
    }
    rules->on = true;
    return true;
}

void flash_rules_off(flash_rules_t *rules, int64_t now_us)
{
    rules->on = false;
    rules->pause_start_us = now_us;
}
