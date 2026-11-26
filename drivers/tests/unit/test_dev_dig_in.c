/* test_dev_dig_in.c — host tests, dsPIC device layer. */
#include "unity.h"
#include "xc.h"

#include "dig_in.h"
#include "devpal.h"

#define BTN_PIN  DEVPAL_PIN(DSP_PORTF, 0)   /* 0x40 */

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_active_low_button_debounces(void)
{
    dig_in_t d;
    dig_in_config_t c = { BTN_PIN, DIG_IN_ACTIVE_LOW, 3U };
    TEST_ASSERT_EQUAL(DIG_IN_STATUS_OK, dig_in_init(&d, &c));
    TEST_ASSERT_EQUAL_HEX16(0x0001U, TRISF & 0x0001U);   /* pin configured input */
    PORTF |= 0x0001U;   /* released (high) */
    dig_in_sample(&d);
    TEST_ASSERT_FALSE(dig_in_state(&d));
    PORTF &= ~0x0001U;  /* pressed (low) — needs 3 consecutive samples */
    dig_in_sample(&d);
    TEST_ASSERT_FALSE(dig_in_state(&d));
    dig_in_sample(&d);
    TEST_ASSERT_FALSE(dig_in_state(&d));
    dig_in_sample(&d);
    TEST_ASSERT_TRUE(dig_in_state(&d));
}

void test_noise_spike_rejected(void)
{
    dig_in_t d;
    dig_in_config_t c = { BTN_PIN, DIG_IN_ACTIVE_LOW, 3U };
    dig_in_init(&d, &c);
    PORTF |= 0x0001U;
    dig_in_sample(&d); dig_in_sample(&d); dig_in_sample(&d);
    PORTF &= ~0x0001U;  /* one low spike… */
    dig_in_sample(&d);
    PORTF |= 0x0001U;   /* …then back high */
    dig_in_sample(&d);
    TEST_ASSERT_FALSE(dig_in_state(&d));   /* spike must not flip state */
}

void test_active_high_touch_no_debounce(void)
{
    dig_in_t d;
    dig_in_config_t c = { DEVPAL_PIN(DSP_PORTF, 1), DIG_IN_ACTIVE_HIGH, 0U };
    dig_in_init(&d, &c);
    PORTF |= 0x0002U;
    dig_in_sample(&d);
    TEST_ASSERT_TRUE(dig_in_state(&d));   /* immediate — comparator output is clean */
}

#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dev_dig_in.c");
    RUN_TEST(test_active_low_button_debounces);
    RUN_TEST(test_noise_spike_rejected);
    RUN_TEST(test_active_high_touch_no_debounce);
    return UnityEnd();
}
#endif
