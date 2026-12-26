#include "photo.h"

#include <string.h>

#define WIDTH TICKET_WIDTH
#define HEIGHT TICKET_PHOTO_HEIGHT

static int brightness(const uint8_t *pixel)
{
    // Repeats the highest bits in the missing low ones, so that white becomes 255.
    const int r = (pixel[0] & 0xF8) | pixel[0] >> 5;
    const int g6 = (pixel[0] & 0x07) << 3 | pixel[1] >> 5;
    const int g = g6 << 2 | g6 >> 4;
    const int b = (pixel[1] & 0x1F) << 3 | (pixel[1] & 0x1F) >> 2;
    return (r * 77 + g * 150 + b * 29) >> 8;
}

// Every dot is the average of the pixels it covers.
void photo_shrink(const ticket_photo_t *photo, uint8_t *gray)
{
    for (int y = 0; y < HEIGHT; y++) {
        const int y0 = y * photo->height / HEIGHT;
        const int y1 = (y + 1) * photo->height / HEIGHT;
        for (int x = 0; x < WIDTH; x++) {
            const int x0 = x * photo->width / WIDTH;
            const int x1 = (x + 1) * photo->width / WIDTH;
            int sum = 0;
            for (int v = y0; v < y1; v++) {
                const uint8_t *pixel = photo->pixels + (v * photo->width + x0) * 2;
                for (int u = x0; u < x1; u++, pixel += 2) {
                    sum += brightness(pixel);
                }
            }
            gray[y * WIDTH + x] = (uint8_t)(sum / ((y1 - y0) * (x1 - x0)));
        }
    }
}

// Uses the full range from black to white, leaving out the darkest and brightest 1 %, and
// brightens the middle, because printed dots run together and look darker.
void photo_stretch_contrast(uint8_t *gray)
{
    int count[256] = {0};
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        count[gray[i]]++;
    }
    const int cut = WIDTH * HEIGHT / 100;
    int low = 0;
    int high = 255;
    for (int sum = count[0]; sum < cut && low < 254; sum += count[++low]) {
    }
    for (int sum = count[255]; sum < cut && high > low + 1; sum += count[--high]) {
    }
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int value = (gray[i] - low) * 255 / (high - low);
        value = value < 0 ? 0 : value > 255 ? 255 : value;
        gray[i] = (uint8_t)(value + value * (255 - value) / 510);
    }
}

// Floyd-Steinberg: every dot becomes black or white, the error goes to its neighbours.
void photo_dither(uint8_t *gray)
{
    int16_t errors[2][WIDTH + 2];  // One extra dot on both sides.
    memset(errors, 0, sizeof(errors));
    for (int y = 0; y < HEIGHT; y++) {
        int16_t *now = errors[y & 1] + 1;
        int16_t *next = errors[~y & 1] + 1;
        memset(errors[~y & 1], 0, sizeof(errors[0]));
        for (int x = 0; x < WIDTH; x++) {
            const int wanted = gray[y * WIDTH + x] + now[x] / 16;
            const int dot = wanted < 128 ? 0 : 255;
            const int error = wanted - dot;
            gray[y * WIDTH + x] = (uint8_t)dot;
            now[x + 1] = (int16_t)(now[x + 1] + error * 7);
            next[x - 1] = (int16_t)(next[x - 1] + error * 3);
            next[x] = (int16_t)(next[x] + error * 5);
            next[x + 1] = (int16_t)(next[x + 1] + error);
        }
    }
}
