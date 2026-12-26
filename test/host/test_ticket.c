#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "photo.h"
#include "shapes.h"
#include "text.h"
#include "ticket.h"
#include "unity.h"

#define PHOTO_WIDTH 800
#define PHOTO_HEIGHT 600

static uint8_t pixels[PHOTO_WIDTH * PHOTO_HEIGHT * 2];
static uint8_t gray[TICKET_PHOTO_BYTES];
static uint8_t dots[TICKET_DOTS_BYTES];
static const ticket_photo_t PHOTO = {pixels, PHOTO_WIDTH, PHOTO_HEIGHT};

void setUp(void)
{
    memset(pixels, 0, sizeof(pixels));
}

void tearDown(void)
{
}

static void set_pixel(int x, int y, int r, int g, int b)
{
    const int value = (r >> 3) << 11 | (g >> 2) << 5 | b >> 3;
    pixels[(y * PHOTO_WIDTH + x) * 2] = (uint8_t)(value >> 8);
    pixels[(y * PHOTO_WIDTH + x) * 2 + 1] = (uint8_t)value;
}

static void fill(int x0, int x1, int r, int g, int b)
{
    for (int y = 0; y < PHOTO_HEIGHT; y++) {
        for (int x = x0; x < x1; x++) {
            set_pixel(x, y, r, g, b);
        }
    }
}

static bool is_black(const uint8_t *image, int x, int y)
{
    return image[y * TICKET_ROW_BYTES + x / 8] & 0x80 >> x % 8;
}

static void test_shrink_colours(void)
{
    fill(0, PHOTO_WIDTH, 255, 255, 255);
    photo_shrink(&PHOTO, gray);
    TEST_ASSERT_EACH_EQUAL_UINT8(255, gray, sizeof(gray));

    fill(0, PHOTO_WIDTH, 255, 0, 0);
    photo_shrink(&PHOTO, gray);
    TEST_ASSERT_EACH_EQUAL_UINT8(76, gray, sizeof(gray));

    fill(0, PHOTO_WIDTH, 0, 255, 0);
    photo_shrink(&PHOTO, gray);
    TEST_ASSERT_EACH_EQUAL_UINT8(149, gray, sizeof(gray));

    fill(0, PHOTO_WIDTH, 0, 0, 255);
    photo_shrink(&PHOTO, gray);
    TEST_ASSERT_EACH_EQUAL_UINT8(28, gray, sizeof(gray));
}

// The whole photo is used, and it is neither turned nor mirrored.
static void test_shrink_edges(void)
{
    set_pixel(0, 0, 255, 255, 255);
    set_pixel(PHOTO_WIDTH - 1, PHOTO_HEIGHT - 1, 255, 0, 0);
    photo_shrink(&PHOTO, gray);
    const int last = TICKET_PHOTO_BYTES - 1;
    TEST_ASSERT_GREATER_THAN(0, gray[0]);
    TEST_ASSERT_GREATER_THAN(0, gray[last]);
    TEST_ASSERT_GREATER_THAN(gray[last], gray[0]);
    TEST_ASSERT_EACH_EQUAL_UINT8(0, gray + 1, last - 1);
}

static void test_low_contrast_uses_full_range(void)
{
    for (int i = 0; i < TICKET_PHOTO_BYTES; i++) {
        gray[i] = (uint8_t)(100 + i % TICKET_WIDTH * 51 / TICKET_WIDTH);
    }
    photo_stretch_contrast(gray);
    TEST_ASSERT_EQUAL_UINT8(0, gray[0]);
    TEST_ASSERT_EQUAL_UINT8(255, gray[TICKET_WIDTH - 1]);
    for (int x = 1; x < TICKET_WIDTH; x++) {
        TEST_ASSERT_GREATER_OR_EQUAL_UINT8(gray[x - 1], gray[x]);
    }
}

static void test_dither_keeps_brightness(void)
{
    memset(gray, 64, sizeof(gray));
    photo_dither(gray);
    int white = 0;
    for (int i = 0; i < TICKET_PHOTO_BYTES; i++) {
        TEST_ASSERT_TRUE(gray[i] == 0 || gray[i] == 255);
        white += gray[i] == 255;
    }
    TEST_ASSERT_INT_WITHIN(TICKET_PHOTO_BYTES / 100, TICKET_PHOTO_BYTES * 64 / 255, white);
}

static void test_even_pictures(void)
{
    for (int level = 0; level < 256; level += 5) {
        fill(0, PHOTO_WIDTH, level, level, level);
        TEST_ASSERT_TRUE(ticket_draw(&PHOTO, gray, dots));
    }
    fill(0, PHOTO_WIDTH, 255, 255, 255);
    TEST_ASSERT_TRUE(ticket_draw(&PHOTO, gray, dots));
}

static void test_text_width(void)
{
    const int width = text_width(&FONT_NORMAL, "Ü");
    TEST_ASSERT_GREATER_THAN(0, width);
    TEST_ASSERT_EQUAL(2 * width, text_width(&FONT_NORMAL, "ÜÜ"));
    TEST_ASSERT_GREATER_THAN(0, text_width(&FONT_BOLD, "–"));
    TEST_ASSERT_EQUAL(0, text_width(&FONT_NORMAL, ""));
}

static void test_text_errors(void)
{
    TEST_ASSERT_EQUAL(-1, text_width(&FONT_NORMAL, "a€"));    // No glyph.
    TEST_ASSERT_EQUAL(-1, text_width(&FONT_NORMAL, "\xFF"));  // Not UTF-8.
    TEST_ASSERT_EQUAL(-1, text_width(&FONT_NORMAL, "\xC3"));  // Cut off.
}

// "Ü" must differ from "U" above the letter, otherwise the dots are missing.
static void test_umlaut_has_dots(void)
{
    static uint8_t other[TICKET_DOTS_BYTES];
    memset(dots, 0, sizeof(dots));
    memset(other, 0, sizeof(other));
    text_draw(&FONT_NORMAL, "U", 0, 0, dots);
    text_draw(&FONT_NORMAL, "Ü", 0, 0, other);
    TEST_ASSERT_NOT_EQUAL(0, memcmp(dots, other, sizeof(dots)));
    int first = 0;
    int first_other = 0;
    while (dots[first] == 0) {
        first++;
    }
    while (other[first_other] == 0) {
        first_other++;
    }
    TEST_ASSERT_LESS_THAN(first / TICKET_ROW_BYTES, first_other / TICKET_ROW_BYTES);
}

static void test_checkbox(void)
{
    const int x = 5;  // Not at the edge of a byte.
    const int y = 7;
    const int end = CHECKBOX_SIZE - 2;
    memset(dots, 0, sizeof(dots));
    checkbox_draw(dots, x, y);
    for (int v = 0; v < TICKET_HEIGHT; v++) {
        for (int u = 0; u < TICKET_WIDTH; u++) {
            const bool in_box =
                u >= x && u < x + CHECKBOX_SIZE && v >= y && v < y + CHECKBOX_SIZE;
            const bool inside = u >= x + 2 && u < x + end && v >= y + 2 && v < y + end;
            TEST_ASSERT_EQUAL(in_box && !inside, is_black(dots, u, v));
        }
    }
}

static void test_margins(void)
{
    TEST_ASSERT_TRUE(ticket_draw(&PHOTO, gray, dots));
    const int end = TICKET_HEIGHT - TICKET_MARGIN_BOTTOM;
    TEST_ASSERT_EACH_EQUAL_UINT8(0, dots, TICKET_MARGIN_TOP * TICKET_ROW_BYTES);
    TEST_ASSERT_EACH_EQUAL_UINT8(0, dots + end * TICKET_ROW_BYTES,
                                 TICKET_MARGIN_BOTTOM * TICKET_ROW_BYTES);
    // The photo is black here and fills its area, so nothing else is drawn over it.
    TEST_ASSERT_TRUE(is_black(dots, 0, TICKET_PHOTO_Y));
    TEST_ASSERT_TRUE(
        is_black(dots, TICKET_WIDTH - 1, TICKET_PHOTO_Y + TICKET_PHOTO_HEIGHT - 1));
}

static void test_tickets_differ_only_in_the_photo(void)
{
    static uint8_t other[TICKET_DOTS_BYTES];
    fill(0, 400, 255, 255, 255);
    TEST_ASSERT_TRUE(ticket_draw(&PHOTO, gray, dots));
    fill(0, 400, 0, 0, 0);
    fill(400, 800, 255, 255, 255);
    TEST_ASSERT_TRUE(ticket_draw(&PHOTO, gray, other));
    const size_t start = TICKET_PHOTO_Y * TICKET_ROW_BYTES;
    const size_t end = start + TICKET_PHOTO_HEIGHT * TICKET_ROW_BYTES;
    TEST_ASSERT_EQUAL_MEMORY(dots, other, start);
    TEST_ASSERT_EQUAL_MEMORY(dots + end, other + end, sizeof(dots) - end);
    TEST_ASSERT_FALSE(is_black(dots, 10, TICKET_PHOTO_Y + 10));
    TEST_ASSERT_TRUE(is_black(other, 10, TICKET_PHOTO_Y + 10));
}

static char zpl[TICKET_DOTS_BYTES * 2 + 200];
static size_t zpl_length;

static bool collect(void *context, const char *data, size_t length)
{
    (void)context;
    TEST_ASSERT_LESS_THAN(sizeof(zpl), zpl_length + length);
    memcpy(zpl + zpl_length, data, length);
    zpl_length += length;
    zpl[zpl_length] = '\0';
    return true;
}

static bool stop_at_third(void *context, const char *data, size_t length)
{
    (void)data;
    (void)length;
    return ++*(int *)context < 3;
}

static void test_zpl_has_the_same_dots(void)
{
    for (int x = 0; x < PHOTO_WIDTH; x++) {
        fill(x, x + 1, x * 255 / PHOTO_WIDTH, 128, 0);
    }
    TEST_ASSERT_TRUE(ticket_draw(&PHOTO, gray, dots));
    zpl_length = 0;
    TEST_ASSERT_TRUE(ticket_write_zpl(dots, collect, NULL));

    int total;
    int bytes;
    int row;
    int start = 0;
    TEST_ASSERT_EQUAL(3, sscanf(zpl, "^XA^PW384^LL1032^LH0,0^FO0,0^GFA,%d,%d,%d,%n", &total,
                                &bytes, &row, &start));
    TEST_ASSERT_EQUAL(sizeof(dots), total);
    TEST_ASSERT_EQUAL(sizeof(dots), bytes);
    TEST_ASSERT_EQUAL(TICKET_ROW_BYTES, row);
    for (size_t i = 0; i < sizeof(dots); i++) {
        const char digits[] = {zpl[start + (int)i * 2], zpl[start + (int)i * 2 + 1], '\0'};
        char *end;
        TEST_ASSERT_EQUAL_UINT8(dots[i], strtol(digits, &end, 16));
        TEST_ASSERT_EQUAL_PTR(digits + 2, end);
    }
    TEST_ASSERT_EQUAL_STRING("^FS^PQ1^XZ", zpl + start + sizeof(dots) * 2);
}

static void test_zpl_stops_when_writing_fails(void)
{
    int calls = 0;
    TEST_ASSERT_FALSE(ticket_write_zpl(dots, stop_at_third, &calls));
    TEST_ASSERT_EQUAL(3, calls);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_shrink_colours);
    RUN_TEST(test_shrink_edges);
    RUN_TEST(test_low_contrast_uses_full_range);
    RUN_TEST(test_dither_keeps_brightness);
    RUN_TEST(test_even_pictures);
    RUN_TEST(test_text_width);
    RUN_TEST(test_text_errors);
    RUN_TEST(test_umlaut_has_dots);
    RUN_TEST(test_checkbox);
    RUN_TEST(test_margins);
    RUN_TEST(test_tickets_differ_only_in_the_photo);
    RUN_TEST(test_zpl_has_the_same_dots);
    RUN_TEST(test_zpl_stops_when_writing_fails);
    return UNITY_END();
}
