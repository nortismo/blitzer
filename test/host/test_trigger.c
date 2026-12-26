#include <stdlib.h>

#include "debounce.h"
#include "press_length.h"
#include "press_rules.h"
#include "ready_light.h"
#include "sequence.h"
#include "unity.h"

void setUp(void)
{
}

void tearDown(void)
{
}

// A signal as a list of times in microseconds at which the contact changes, starting open.
typedef struct {
    int count;
    int edges[32];
} signal_t;

static bool level_at(const signal_t *signal, int time_us)
{
    bool closed = false;
    for (int i = 0; i < signal->count && signal->edges[i] <= time_us; i++) {
        closed = !closed;
    }
    return closed;
}

// Counts presses for one position of the samples relative to the signal.
static int count_presses(const signal_t *signal, int offset_us, int duration_ms)
{
    debounce_t button;
    debounce_init(&button, level_at(signal, offset_us), 0);
    int presses = 0;
    for (int ms = DEBOUNCE_SAMPLE_MS; ms < duration_ms; ms += DEBOUNCE_SAMPLE_MS) {
        presses +=
            debounce_sample(&button, level_at(signal, ms * 1000 + offset_us), (uint32_t)ms);
    }
    return presses;
}

// The result must not depend on when the samples happen to be taken.
static void expect_presses(int expected, const signal_t *signal, int duration_ms)
{
    for (int offset = 0; offset < DEBOUNCE_SAMPLE_MS * 1000; offset += 50) {
        TEST_ASSERT_EQUAL(expected, count_presses(signal, offset, duration_ms));
    }
}

static void test_bouncing_contact(void)
{
    // 7 ms of bounce with pauses of up to 1.3 ms, when pressed and when released.
    const signal_t signal = {
        26, {50000,  50400,  51700,  51800,  53100,  54200,  55500,  56700,  57000,
             150000, 150100, 151400, 151700, 153000, 153100, 154400, 154900, 156000,
             156100, 156200, 156900, 157000, 157000, 157000, 157000, 157000}};
    expect_presses(1, &signal, 400);
}

static void test_short_press(void)
{
    const signal_t signal = {2, {50000, 109000}};
    expect_presses(1, &signal, 300);
}

static void test_fast_presses(void)
{
    // The shortest press and the shortest pause that were measured.
    const signal_t signal = {6, {50000, 109000, 202000, 261000, 354000, 413000}};
    expect_presses(3, &signal, 600);
}

static void test_long_press(void)
{
    const signal_t signal = {2, {50000, 3050000}};
    expect_presses(1, &signal, 3500);
}

static void test_short_disturbance(void)
{
    const signal_t signal = {4, {50000, 50100, 100000, 109900}};
    expect_presses(0, &signal, 300);
}

static void test_held_during_start(void)
{
    signal_t signal = {2, {0, 500000}};
    expect_presses(0, &signal, 1000);
    signal = (signal_t){4, {0, 500000, 700000, 800000}};
    expect_presses(1, &signal, 1000);
}

// Checks which presses are reported, and that a long one is reported before the release.
static void expect_lengths(int shorts, int longs, const signal_t *signal, int duration_ms)
{
    for (int offset = 0; offset < DEBOUNCE_SAMPLE_MS * 1000; offset += 50) {
        press_length_t button;
        press_length_init(&button, level_at(signal, offset), 0);
        int counts[4] = {0};
        for (int ms = DEBOUNCE_SAMPLE_MS; ms < duration_ms; ms += DEBOUNCE_SAMPLE_MS) {
            const bool pressed = level_at(signal, ms * 1000 + offset);
            const press_event_t event = press_length_sample(&button, pressed, (uint32_t)ms);
            counts[event]++;
            if (event == PRESS_SHORT || event == PRESS_LONG) {
                TEST_ASSERT_EQUAL(event == PRESS_LONG, pressed);
            }
        }
        TEST_ASSERT_EQUAL(shorts + longs, counts[PRESS_BEGINS]);
        TEST_ASSERT_EQUAL(shorts, counts[PRESS_SHORT]);
        TEST_ASSERT_EQUAL(longs, counts[PRESS_LONG]);
    }
}

static void test_press_lengths(void)
{
    signal_t signal = {2, {50000, 109000}};
    expect_lengths(1, 0, &signal, 4000);
    signal = (signal_t){2, {50000, 1450000}};
    expect_lengths(1, 0, &signal, 4000);
    signal = (signal_t){2, {50000, 1650000}};
    expect_lengths(0, 1, &signal, 4000);
    signal = (signal_t){2, {50000, 3050000}};
    expect_lengths(0, 1, &signal, 7000);
    signal = (signal_t){4, {50000, 3050000, 3200000, 3300000}};
    expect_lengths(1, 1, &signal, 7000);
}

static void test_length_with_disturbances(void)
{
    // Bounce at both ends and a short opening while the button is held.
    const signal_t signal = {
        8, {50000, 51300, 52000, 1000000, 1005000, 3050000, 3051000, 3057000}};
    expect_lengths(0, 1, &signal, 6000);
    const signal_t spikes = {4, {50000, 50100, 100000, 109900}};
    expect_lengths(0, 0, &spikes, 4000);
}

static void test_length_held_during_start(void)
{
    signal_t signal = {2, {0, 5000000}};
    expect_lengths(0, 0, &signal, 6000);
    signal = (signal_t){4, {0, 3000000, 3200000, 3300000}};
    expect_lengths(1, 0, &signal, 6000);
}

static press_t short_press(press_rules_t *rules)
{
    return press_rules_press(rules, press_rules_judge(rules));
}

static void test_no_printer(void)
{
    press_rules_t rules = {STATE_READY, false};
    TEST_ASSERT_EQUAL(PRESS_IGNORED_NO_PRINTER, short_press(&rules));
    // The ignored press leaves nothing behind when the printer joins.
    rules.printer_connected = true;
    TEST_ASSERT_EQUAL(STATE_READY, rules.state);
    TEST_ASSERT_EQUAL(PRESS_ACCEPTED, short_press(&rules));
}

static void test_busy(void)
{
    press_rules_t rules = {STATE_READY, true};
    TEST_ASSERT_EQUAL(PRESS_ACCEPTED, short_press(&rules));
    TEST_ASSERT_EQUAL(PRESS_IGNORED_BUSY, short_press(&rules));
    rules.printer_connected = false;
    TEST_ASSERT_EQUAL(PRESS_IGNORED_BUSY, short_press(&rules));
    rules = (press_rules_t){STATE_READY, true};
    TEST_ASSERT_EQUAL(PRESS_ACCEPTED, short_press(&rules));
}

static void test_held_from_busy_to_ready(void)
{
    press_rules_t rules = {STATE_BUSY, true};
    const press_t begin = press_rules_judge(&rules);
    rules.state = STATE_READY;  // The ticket was sent; the button is still held.
    TEST_ASSERT_EQUAL(PRESS_IGNORED_BUSY, press_rules_press(&rules, begin));
    TEST_ASSERT_EQUAL(STATE_READY, rules.state);
    TEST_ASSERT_EQUAL(PRESS_ACCEPTED, short_press(&rules));
}

static void test_printer_changes_during_press(void)
{
    press_rules_t rules = {STATE_READY, false};
    press_t begin = press_rules_judge(&rules);
    rules.printer_connected = true;
    TEST_ASSERT_EQUAL(PRESS_IGNORED_NO_PRINTER, press_rules_press(&rules, begin));
    begin = press_rules_judge(&rules);
    rules.printer_connected = false;
    TEST_ASSERT_EQUAL(PRESS_IGNORED_NO_PRINTER, press_rules_press(&rules, begin));
    TEST_ASSERT_EQUAL(STATE_READY, rules.state);
}

static void test_light(void)
{
    for (int state = STATE_STARTING; state <= STATE_FAILED; state++) {
        for (int printer = 0; printer < 2; printer++) {
            press_rules_t rules = {(state_t)state, printer};
            const bool light = press_rules_light(&rules);
            TEST_ASSERT_EQUAL(state == STATE_READY && printer, light);
            TEST_ASSERT_EQUAL(light, short_press(&rules) == PRESS_ACCEPTED);
        }
    }
}

static void test_light_modes(void)
{
    TEST_ASSERT_EQUAL(LIGHT_OFF, ready_light_mode(false, false));
    TEST_ASSERT_EQUAL(LIGHT_OFF, ready_light_mode(false, true));
    TEST_ASSERT_EQUAL(LIGHT_BLINKING, ready_light_mode(true, false));
    TEST_ASSERT_EQUAL(LIGHT_ON, ready_light_mode(true, true));
}

static void test_steady_light(void)
{
    ready_light_t light = {.mode = LIGHT_OFF};
    for (uint32_t ms = 0; ms < 3000; ms += 10) {
        TEST_ASSERT_FALSE(ready_light_sample(&light, LIGHT_OFF, ms));
    }
    for (uint32_t ms = 3000; ms < 6000; ms += 10) {
        TEST_ASSERT_TRUE(ready_light_sample(&light, LIGHT_ON, ms));
    }
}

static void check_blinking(ready_light_t *light, uint32_t start_ms)
{
    for (uint32_t ms = 0; ms < 3000; ms += 10) {
        TEST_ASSERT_EQUAL(ms % 1000 < 500,
                          ready_light_sample(light, LIGHT_BLINKING, start_ms + ms));
    }
}

static void test_blinking_light(void)
{
    ready_light_t light = {.mode = LIGHT_OFF};
    check_blinking(&light, 12340);
    // The pause ends during a dark phase.
    TEST_ASSERT_FALSE(ready_light_sample(&light, LIGHT_BLINKING, 12340 + 3600));
    TEST_ASSERT_TRUE(ready_light_sample(&light, LIGHT_ON, 12340 + 3610));
}

static void test_blinking_restarts_after_ticket(void)
{
    ready_light_t light = {.mode = LIGHT_OFF};
    check_blinking(&light, 1000);
    TEST_ASSERT_FALSE(ready_light_sample(&light, LIGHT_OFF, 4000));
    check_blinking(&light, 6780);
}

static void test_blinking_while_time_overflows(void)
{
    ready_light_t light = {.mode = LIGHT_OFF};
    check_blinking(&light, UINT32_MAX - 1200);
}

typedef struct {
    bool photo_works;
    bool sending_works;
    int photos;
    int sent;
} fake_t;

static bool fake_photo(void *context)
{
    fake_t *fake = context;
    fake->photos++;
    return fake->photo_works;
}

static bool fake_send(void *context)
{
    fake_t *fake = context;
    fake->sent++;
    return fake->sending_works;
}

static void test_sequence(void)
{
    fake_t fake = {true, true, 0, 0};
    const steps_t steps = {fake_photo, fake_send, &fake};
    TEST_ASSERT_EQUAL(TICKET_SENT, sequence_run(&steps));
    TEST_ASSERT_EQUAL(1, fake.photos);
    TEST_ASSERT_EQUAL(1, fake.sent);
}

static void test_no_photo_no_ticket(void)
{
    fake_t fake = {false, true, 0, 0};
    const steps_t steps = {fake_photo, fake_send, &fake};
    TEST_ASSERT_EQUAL(TICKET_NO_PHOTO, sequence_run(&steps));
    TEST_ASSERT_EQUAL(0, fake.sent);
}

static void test_failed_ticket_is_dropped(void)
{
    fake_t fake = {true, false, 0, 0};
    const steps_t steps = {fake_photo, fake_send, &fake};
    TEST_ASSERT_EQUAL(TICKET_NOT_SENT, sequence_run(&steps));
    TEST_ASSERT_EQUAL(1, fake.sent);
    fake.sending_works = true;
    TEST_ASSERT_EQUAL(TICKET_SENT, sequence_run(&steps));
    TEST_ASSERT_EQUAL(2, fake.photos);  // A new photo, not the dropped one.
    TEST_ASSERT_EQUAL(2, fake.sent);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_bouncing_contact);
    RUN_TEST(test_short_press);
    RUN_TEST(test_fast_presses);
    RUN_TEST(test_long_press);
    RUN_TEST(test_short_disturbance);
    RUN_TEST(test_held_during_start);
    RUN_TEST(test_press_lengths);
    RUN_TEST(test_length_with_disturbances);
    RUN_TEST(test_length_held_during_start);
    RUN_TEST(test_no_printer);
    RUN_TEST(test_busy);
    RUN_TEST(test_held_from_busy_to_ready);
    RUN_TEST(test_printer_changes_during_press);
    RUN_TEST(test_light);
    RUN_TEST(test_light_modes);
    RUN_TEST(test_steady_light);
    RUN_TEST(test_blinking_light);
    RUN_TEST(test_blinking_restarts_after_ticket);
    RUN_TEST(test_blinking_while_time_overflows);
    RUN_TEST(test_sequence);
    RUN_TEST(test_no_photo_no_ticket);
    RUN_TEST(test_failed_ticket_is_dropped);
    return UNITY_END();
}
