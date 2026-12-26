// Makes a camera image printable: small, grey, full contrast, then only black and white.
#pragma once

#include <stdint.h>

#include "ticket.h"

// All functions work on TICKET_WIDTH x TICKET_PHOTO_HEIGHT brightness values.
void photo_shrink(const ticket_photo_t *photo, uint8_t *gray);
void photo_stretch_contrast(uint8_t *gray);
void photo_dither(uint8_t *gray);  // Leaves only 0 (black) and 255 (white).
