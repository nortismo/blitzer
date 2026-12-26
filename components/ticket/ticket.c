#include "ticket.h"

#include <string.h>

#include "photo.h"
#include "shapes.h"
#include "text.h"

#define SIDE 4  // Blank dots left and right of the text.

#define TEXT_GAP 10  // Between a checkbox and its text.
#define ROW 40       // From one checkbox to the next.

// Must match the ticket spec. Everything printed is in German.
static const char *const OFFENCES[] = {
    "Zu schnell getanzt",        "Ohne Grund vernünftig", "Abstand zur Bar zu gross",
    "Lautstark falsch gesungen", "Zu nüchtern geschaut",  "Zu gut ausgesehen",
};
#define OFFENCE_COUNT ((int)(sizeof(OFFENCES) / sizeof(OFFENCES[0])))

static void draw_line(uint8_t *dots, int y, int height)
{
    rect_draw(dots, 0, y, TICKET_WIDTH, height);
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

// Draws a checkbox with its text, which must end before `right`. Returns the end of the text,
// or -1 if it does not fit.
static int draw_option(uint8_t *dots, const char *text, int x, int y, int right)
{
    const int start = x + CHECKBOX_SIZE + TEXT_GAP;
    const int width = text_width(&FONT_NORMAL, text);
    if (width < 0 || start + width > right) {
        return -1;
    }
    checkbox_draw(dots, x, y);
    text_draw(&FONT_NORMAL, text, start, y + (CHECKBOX_SIZE - FONT_NORMAL.height) / 2, dots);
    return start + width;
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
    draw_line(dots, 130, 4);
    draw_photo(photo, work, dots);

    const int right = TICKET_WIDTH - SIDE;
    int y = TICKET_PHOTO_Y + TICKET_PHOTO_HEIGHT + 16;
    for (int i = 0; i < OFFENCE_COUNT; i++, y += ROW) {
        ok &= draw_option(dots, OFFENCES[i], SIDE, y, right) >= 0;
    }
    const int end = draw_option(dots, "Sonstiges:", SIDE, y, right);
    ok &= end >= 0;
    if (end >= 0) {
        const int blank = end + 8;  // The line to write on starts here.
        rect_draw(dots, blank, y + CHECKBOX_SIZE - 2, right - blank, 2);
    }
    draw_line(dots, y + 42, 2);

    y += 54;
    ok &= text_width(&FONT_BOLD, "STRAFE") >= 0;
    text_draw(&FONT_BOLD, "STRAFE", SIDE, y, dots);
    y += ROW;
    ok &= draw_option(dots, "1 Tanz", SIDE, y, TICKET_WIDTH / 2) >= 0;
    ok &= draw_option(dots, "1 Runde", TICKET_WIDTH / 2 + SIDE, y, right) >= 0;
    draw_line(dots, y + 42, 4);

    ok &= draw_centered(dots, &FONT_SMALL, "Einsprache zwecklos.", y + 56);
    ok &= draw_centered(dots, &FONT_SMALL, "Weitere Bestechungen willkommen.", y + 82);
    return ok;
}
