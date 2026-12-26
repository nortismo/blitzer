#include <stdio.h>

#include "ticket.h"

bool ticket_write_zpl(const uint8_t *dots, ticket_write_t write, void *context)
{
    // The ticket is one graphic (^GFA) in hexadecimal, so no printer font is involved.
    char start[96];
    const int length =
        snprintf(start, sizeof(start), "^XA^PW%d^LL%d^LH0,0^FO0,0^GFA,%d,%d,%d,", TICKET_WIDTH,
                 TICKET_HEIGHT, TICKET_DOTS_BYTES, TICKET_DOTS_BYTES, TICKET_ROW_BYTES);
    if (!write(context, start, (size_t)length)) {
        return false;
    }
    for (int y = 0; y < TICKET_HEIGHT; y++) {
        char row[TICKET_ROW_BYTES * 2];
        for (int i = 0; i < TICKET_ROW_BYTES; i++) {
            const uint8_t value = dots[y * TICKET_ROW_BYTES + i];
            row[i * 2] = "0123456789ABCDEF"[value >> 4];
            row[i * 2 + 1] = "0123456789ABCDEF"[value & 15];
        }
        if (!write(context, row, sizeof(row))) {
            return false;
        }
    }
    static const char END[] = "^FS^PQ1^XZ";
    return write(context, END, sizeof(END) - 1);
}
