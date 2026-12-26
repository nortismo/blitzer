#include "text.h"

#include <stddef.h>

#include "ticket.h"

// Reads one character of up to three bytes and moves on. Returns 0 at the end and -1 if the
// text is not valid.
static int next_code(const char **text)
{
    const uint8_t *s = (const uint8_t *)*text;
    int code;
    int more;
    if (s[0] < 0x80) {
        code = s[0];
        more = 0;
    } else if ((s[0] & 0xE0) == 0xC0) {
        code = s[0] & 0x1F;
        more = 1;
    } else if ((s[0] & 0xF0) == 0xE0) {
        code = s[0] & 0x0F;
        more = 2;
    } else {
        return -1;
    }
    for (int i = 1; i <= more; i++) {
        if ((s[i] & 0xC0) != 0x80) {
            return -1;
        }
        code = code << 6 | (s[i] & 0x3F);
    }
    if (code != 0) {
        *text += more + 1;
    }
    return code;
}

static const glyph_t *find_glyph(const font_t *font, int code)
{
    for (int i = 0; i < font->glyph_count; i++) {
        if (font->glyphs[i].code == code) {
            return &font->glyphs[i];
        }
    }
    return NULL;
}

int text_width(const font_t *font, const char *text)
{
    int width = 0;
    int code;
    while ((code = next_code(&text)) != 0) {
        const glyph_t *glyph = code < 0 ? NULL : find_glyph(font, code);
        if (glyph == NULL) {
            return -1;
        }
        width += glyph->width;
    }
    return width;
}

void text_draw(const font_t *font, const char *text, int x, int y, uint8_t *dots)
{
    int code;
    while ((code = next_code(&text)) > 0) {
        const glyph_t *glyph = find_glyph(font, code);
        if (glyph == NULL) {
            return;
        }
        const int row_bytes = (glyph->width + 7) / 8;
        for (int v = 0; v < font->height; v++) {
            const uint8_t *row = font->bits + glyph->offset + v * row_bytes;
            for (int u = 0; u < glyph->width; u++) {
                if (row[u / 8] & 0x80 >> u % 8) {
                    dots[(y + v) * TICKET_ROW_BYTES + (x + u) / 8] |=
                        (uint8_t)(0x80 >> (x + u) % 8);
                }
            }
        }
        x += glyph->width;
    }
}
