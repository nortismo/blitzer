#include "debounce.h"

void debounce_init(debounce_t *button, bool pressed, uint32_t now_ms)
{
    *button = (debounce_t){.stable = pressed, .latest = pressed, .changed_ms = now_ms};
}

bool debounce_sample(debounce_t *button, bool pressed, uint32_t now_ms)
{
    if (pressed != button->latest) {
        button->latest = pressed;
        button->changed_ms = now_ms;
    }
    if (button->latest == button->stable || now_ms - button->changed_ms < DEBOUNCE_MS) {
        return false;
    }
    button->stable = button->latest;
    return button->stable;
}
