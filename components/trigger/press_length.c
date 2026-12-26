#include "press_length.h"

void press_length_init(press_length_t *button, bool pressed, uint32_t now_ms)
{
    *button = (press_length_t){.open = false};
    debounce_init(&button->contact, pressed, now_ms);
}

press_event_t press_length_sample(press_length_t *button, bool pressed, uint32_t now_ms)
{
    if (debounce_sample(&button->contact, pressed, now_ms)) {
        button->open = true;
        button->begin_ms = now_ms;
        return PRESS_BEGINS;
    }
    if (!button->open) {
        return PRESS_NOTHING;
    }
    if (!button->contact.stable) {
        button->open = false;
        return PRESS_SHORT;
    }
    // While the contact is open, wait: it is either bounce or the release.
    if (button->contact.latest && now_ms - button->begin_ms >= LONG_PRESS_MS) {
        button->open = false;
        return PRESS_LONG;
    }
    return PRESS_NOTHING;
}
