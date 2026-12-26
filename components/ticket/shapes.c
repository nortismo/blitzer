#include "shapes.h"

#include "ticket.h"

#define OUTLINE 2

void rect_draw(uint8_t *dots, int x, int y, int width, int height)
{
    for (int v = y; v < y + height; v++) {
        for (int u = x; u < x + width; u++) {
            dots[v * TICKET_ROW_BYTES + u / 8] |= (uint8_t)(0x80 >> u % 8);
        }
    }
}

void checkbox_draw(uint8_t *dots, int x, int y)
{
    const int far_edge = CHECKBOX_SIZE - OUTLINE;
    rect_draw(dots, x, y, CHECKBOX_SIZE, OUTLINE);
    rect_draw(dots, x, y + far_edge, CHECKBOX_SIZE, OUTLINE);
    rect_draw(dots, x, y, OUTLINE, CHECKBOX_SIZE);
    rect_draw(dots, x + far_edge, y, OUTLINE, CHECKBOX_SIZE);
}
