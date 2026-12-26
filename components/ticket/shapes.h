// Draws rectangles and checkboxes into a ticket image.
#pragma once

#include <stdint.h>

#define CHECKBOX_SIZE 26  // Dots, about 3 mm.

// Fills a rectangle with black. It must fit into the image.
void rect_draw(uint8_t *dots, int x, int y, int width, int height);

// Draws an empty box to tick with a pen.
void checkbox_draw(uint8_t *dots, int x, int y);
