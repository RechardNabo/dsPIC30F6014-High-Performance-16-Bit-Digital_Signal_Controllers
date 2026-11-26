/* test_hall_linear_b_app.c — 3 tests: flap-proof hysteresis (dsPIC).
 * ADC injection primes DONE + buffer before every step — the mock models
 * instant conversion completion, and each read consumes it. */
#include "unity.h"
#include "xc.h"
#include "hall_linear_b_app.h"
#include "../../drivers/devices/kit/kit.h"

static hall_linear_b_app_t app;

void setUp(void)
{
    mock_sfr_reset();
    hall_linear_b_app_init(&app, 0U);
}
void tearDown(void) {}

static bool step_with(uint16_t raw)
{
    ADCON1 |= 1U;     /* DONE pre-armed — instant-completion mock model */
    ADCBUF0 = raw;
    return hall_linear_b_app_step(&app);
}

static void test_crossing_high_threshold_fires_one_event(void)
{
    (void)step_with(1000U);
    TEST_ASSERT_EQUAL_UINT32(0U, hall_linear_b_app_events(&app));
    TEST_ASSERT_TRUE(step_with(3000U));
    TEST_ASSERT_EQUAL_UINT32(1U, hall_linear_b_app_events(&app));
    TEST_ASSERT_FALSE(step_with(3000U));
    TEST_ASSERT_EQUAL_UINT32(1U, hall_linear_b_app_events(&app));
}

static void test_noise_inside_deadband_does_not_flap(void)
{
    (void)step_with(3000U);
    TEST_ASSERT_EQUAL_UINT32(1U, hall_linear_b_app_events(&app));
    int i;
    for (i = 0; i < 10; i++) (void)step_with(2000U);
    TEST_ASSERT_EQUAL_UINT32(1U, hall_linear_b_app_events(&app));
    for (i = 0; i < 5; i++) (void)step_with(3000U);
    TEST_ASSERT_EQUAL_UINT32(1U, hall_linear_b_app_events(&app));
}

static void test_full_drop_below_low_rearms(void)
{
    (void)step_with(3000U);
    (void)step_with(500U);
    TEST_ASSERT_TRUE(step_with(3000U));
    TEST_ASSERT_EQUAL_UINT32(2U, hall_linear_b_app_events(&app));
}

#ifndef UNIT_TEST_NO_MAIN
int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_crossing_high_threshold_fires_one_event);
    RUN_TEST(test_noise_inside_deadband_does_not_flap);
    RUN_TEST(test_full_drop_below_low_rearms);
    return UNITY_END();
}
#endif
