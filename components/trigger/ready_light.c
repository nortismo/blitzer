#include "ready_light.h"

light_mode_t ready_light_mode(bool press_accepted, bool flash_ready)
{
    if (!press_accepted) {
        return LIGHT_OFF;
    }
    return flash_ready ? LIGHT_ON : LIGHT_BLINKING;
}

bool ready_light_sample(ready_light_t *light, light_mode_t mode, uint32_t now_ms)
{
    if (mode != light->mode) {
        *light = (ready_light_t){.mode = mode, .blinking_since_ms = now_ms};
    }
    if (mode == LIGHT_BLINKING) {
        return (now_ms - light->blinking_since_ms) / READY_LIGHT_BLINK_MS % 2 == 0;
    }
    return mode == LIGHT_ON;
}
