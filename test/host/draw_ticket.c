// Used by tools/preview_ticket.py: reads an RGB565 image of the given size from the standard
// input and writes the dots of the ticket to the standard output.
#include <stdio.h>
#include <stdlib.h>

#include "ticket.h"

int main(int argc, char **argv)
{
    static uint8_t pixels[1600 * 1200 * 2];
    static uint8_t work[TICKET_PHOTO_BYTES];
    static uint8_t dots[TICKET_DOTS_BYTES];
    if (argc != 3) {
        fprintf(stderr, "usage: draw_ticket WIDTH HEIGHT\n");
        return 2;
    }
    const ticket_photo_t photo = {pixels, atoi(argv[1]), atoi(argv[2])};
    if (photo.width < TICKET_WIDTH || photo.width > 1600 ||
        photo.height < TICKET_PHOTO_HEIGHT || photo.height > 1200) {
        fprintf(stderr, "unsupported size\n");
        return 2;
    }
    const size_t size = (size_t)photo.width * (size_t)photo.height * 2;
    if (fread(pixels, 1, size, stdin) != size || !ticket_draw(&photo, work, dots) ||
        fwrite(dots, 1, sizeof(dots), stdout) != sizeof(dots)) {
        fprintf(stderr, "ticket could not be drawn\n");
        return 1;
    }
    return 0;
}
