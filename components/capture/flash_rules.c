#include "flash_rules.h"

void flash_rules_init(flash_rules_t *rules, int64_t now_us)
{
    *rules = (flash_rules_t){.on = false, .pause_start_us = now_us};
}

bool flash_rules_ready(const flash_rules_t *rules, int64_t now_us)
{
    return !rules->on && now_us - rules->pause_start_us >= FLASH_PAUSE_US;
}

bool flash_rules_fire(flash_rules_t *rules, int64_t now_us)
{
    if (!flash_rules_ready(rules, now_us)) {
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
