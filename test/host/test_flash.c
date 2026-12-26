#include "flash_rules.h"
#include "unity.h"

#define SECOND 1000000LL
#define START (3 * SECOND)
#define FLASH_LENGTH (SECOND / 5)

static flash_rules_t rules;

void setUp(void)
{
    flash_rules_init(&rules, START);
}

void tearDown(void)
{
}

static void test_pause_after_start(void)
{
    TEST_ASSERT_FALSE(flash_rules_fire(&rules, START));
    TEST_ASSERT_FALSE(flash_rules_fire(&rules, START + 15 * SECOND - 1));
    TEST_ASSERT_TRUE(flash_rules_fire(&rules, START + 15 * SECOND));
}

static void test_pause_counts_from_the_end_of_the_flash(void)
{
    const int64_t fired = START + 60 * SECOND;
    TEST_ASSERT_TRUE(flash_rules_fire(&rules, fired));
    const int64_t off = fired + FLASH_LENGTH;
    flash_rules_off(&rules, off);
    TEST_ASSERT_FALSE(flash_rules_fire(&rules, fired + 15 * SECOND));
    TEST_ASSERT_FALSE(flash_rules_fire(&rules, off + 15 * SECOND - 1));
    TEST_ASSERT_TRUE(flash_rules_fire(&rules, off + 15 * SECOND));
}

static void test_photos_without_flash_do_not_restart_the_pause(void)
{
    const int64_t fired = START + 60 * SECOND;
    TEST_ASSERT_TRUE(flash_rules_fire(&rules, fired));
    const int64_t off = fired + FLASH_LENGTH;
    flash_rules_off(&rules, off);
    for (int second = 3; second < 15; second += 3) {
        TEST_ASSERT_FALSE(flash_rules_fire(&rules, off + second * SECOND));
    }
    TEST_ASSERT_TRUE(flash_rules_fire(&rules, off + 15 * SECOND));
}

static void test_no_second_flash_while_on(void)
{
    const int64_t fired = START + 60 * SECOND;
    TEST_ASSERT_TRUE(flash_rules_fire(&rules, fired));
    TEST_ASSERT_FALSE(flash_rules_fire(&rules, fired + 60 * SECOND));
}

static void test_ready(void)
{
    TEST_ASSERT_FALSE(flash_rules_ready(&rules, START + 15 * SECOND - 1));
    const int64_t fired = START + 15 * SECOND;
    TEST_ASSERT_TRUE(flash_rules_ready(&rules, fired));
    TEST_ASSERT_TRUE(flash_rules_fire(&rules, fired));
    TEST_ASSERT_FALSE(flash_rules_ready(&rules, fired + 60 * SECOND));  // Still on.
    const int64_t off = fired + FLASH_LENGTH;
    flash_rules_off(&rules, off);
    TEST_ASSERT_FALSE(flash_rules_ready(&rules, off + 15 * SECOND - 1));
    TEST_ASSERT_TRUE(flash_rules_ready(&rules, off + 15 * SECOND));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_pause_after_start);
    RUN_TEST(test_pause_counts_from_the_end_of_the_flash);
    RUN_TEST(test_photos_without_flash_do_not_restart_the_pause);
    RUN_TEST(test_no_second_flash_while_on);
    RUN_TEST(test_ready);
    return UNITY_END();
}
