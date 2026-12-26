// Draws UTF-8 text with the glyphs from tools/make_fonts.py.
#pragma once

#include <stdint.h>

typedef struct {
    uint16_t code;    // Unicode
    uint16_t width;   // Dots to the start of the next glyph.
    uint32_t offset;  // First byte in `bits`.
} glyph_t;

typedef struct {
    int height;
    int glyph_count;
    const glyph_t *glyphs;
    const uint8_t *bits;  // Rows from top to bottom, each filled up to whole bytes.
} font_t;

extern const font_t FONT_TITLE;
extern const font_t FONT_BOLD;
extern const font_t FONT_NORMAL;
extern const font_t FONT_SMALL;

// Width in dots, or -1 if a character has no glyph or the text is not valid UTF-8.
int text_width(const font_t *font, const char *text);

// Draws into a ticket image. The text must have a width and fit into the image.
void text_draw(const font_t *font, const char *text, int x, int y, uint8_t *dots);
