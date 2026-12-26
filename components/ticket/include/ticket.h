// Turns a photo into the complete ticket, and the ticket into data for the printer.
// Plain C without ESP-IDF, so the PC tests and the preview use the same code.
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define TICKET_WIDTH 384  // Dots, 48 mm at 203 dpi.
#define TICKET_ROW_BYTES (TICKET_WIDTH / 8)
#define TICKET_MARGIN_TOP 80  // With less, the title was torn off in experiment 0004.
#define TICKET_MARGIN_BOTTOM 140
#define TICKET_PHOTO_HEIGHT 288  // Same shape as the camera image, 4:3.
#define TICKET_PHOTO_Y 146
#define TICKET_HEIGHT 1032

#define TICKET_PHOTO_BYTES (TICKET_WIDTH * TICKET_PHOTO_HEIGHT)
#define TICKET_DOTS_BYTES (TICKET_ROW_BYTES * TICKET_HEIGHT)

// An RGB565 image as the camera delivers it, high byte first.
typedef struct {
    const uint8_t *pixels;
    int width;
    int height;
} ticket_photo_t;

// Draws the ticket. One bit per dot, 1 = black, the leftmost dot is the highest bit.
// `work` needs TICKET_PHOTO_BYTES, `dots` needs TICKET_DOTS_BYTES. Returns false if a text
// does not fit or contains a character without a glyph.
bool ticket_draw(const ticket_photo_t *photo, uint8_t *work, uint8_t *dots);

// Receives the next part of the print data. Returns false to stop.
typedef bool (*ticket_write_t)(void *context, const char *data, size_t length);

// Writes the ticket as ZPL. Returns false as soon as `write` does.
bool ticket_write_zpl(const uint8_t *dots, ticket_write_t write, void *context);
