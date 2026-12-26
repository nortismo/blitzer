#include "ticket.h"

#include <string.h>

#include "photo.h"
#include "text.h"

#define SIDE 4  // Blank dots left and right of the text.

// Must match the ticket spec. Everything printed is in German.
static const char *const VIOLATION[][2] = {
    {"Messmittel", "Radar"}, {"Limite", "50 km/h"},        {"Gemessen", "63 km/h"},
    {"Toleranz", "-5 km/h"}, {"Überschreitung", "8 km/h"},
};
#define VIOLATION_LINES ((int)(sizeof(VIOLATION) / sizeof(VIOLATION[0])))

static void draw_line(uint8_t *dots, int y, int height)
{
    memset(dots + y * TICKET_ROW_BYTES, 0xFF, (size_t)(height * TICKET_ROW_BYTES));
}

static bool draw_centered(uint8_t *dots, const font_t *font, const char *text, int y)
{
    const int width = text_width(font, text);
    if (width < 0 || width > TICKET_WIDTH - 2 * SIDE) {
        return false;
    }
    text_draw(font, text, (TICKET_WIDTH - width) / 2, y, dots);
    return true;
}

static bool draw_pair(uint8_t *dots, const font_t *font, const char *label, const char *value,
                      int y)
{
    const int label_width = text_width(font, label);
    const int value_width = text_width(font, value);
    if (label_width < 0 || value_width < 0 ||
        label_width + value_width > TICKET_WIDTH - 3 * SIDE) {
        return false;
    }
    text_draw(font, label, SIDE, y, dots);
    text_draw(font, value, TICKET_WIDTH - SIDE - value_width, y, dots);
    return true;
}

static void draw_photo(const ticket_photo_t *photo, uint8_t *work, uint8_t *dots)
{
    photo_shrink(photo, work);
    photo_stretch_contrast(work);
    photo_dither(work);
    uint8_t *out = dots + TICKET_PHOTO_Y * TICKET_ROW_BYTES;
    for (int i = 0; i < TICKET_PHOTO_BYTES; i++) {
        if (work[i] == 0) {
            out[i / 8] |= (uint8_t)(0x80 >> i % 8);
        }
    }
}

bool ticket_draw(const ticket_photo_t *photo, uint8_t *work, uint8_t *dots)
{
    memset(dots, 0, TICKET_DOTS_BYTES);
    bool ok = draw_centered(dots, &FONT_TITLE, "ORDNUNGSBUSSE", TICKET_MARGIN_TOP);
    ok &= draw_centered(dots, &FONT_NORMAL, "Strassenverkehr", 128);
    draw_line(dots, 168, 4);
    draw_photo(photo, work, dots);

    int y = TICKET_PHOTO_Y + TICKET_PHOTO_HEIGHT + 16;
    for (int i = 0; i < VIOLATION_LINES; i++, y += 36) {
        ok &= draw_pair(dots, &FONT_NORMAL, VIOLATION[i][0], VIOLATION[i][1], y);
    }
    draw_line(dots, y + 6, 2);
    ok &= draw_pair(dots, &FONT_BOLD, "BUSSE", "CHF 120.–", y + 16);
    draw_line(dots, y + 60, 4);
    ok &= draw_centered(dots, &FONT_NORMAL, "Zahlbar innert 30 Tagen", y + 72);
    return ok;
}
