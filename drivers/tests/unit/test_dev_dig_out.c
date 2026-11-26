/* test_dev_dig_out.c — host tests, dsPIC device layer. */
#include "unity.h"
#include "xc.h"

#include "dig_out.h"
#include "devpal.h"

#define RELAY_PIN  DEVPAL_PIN(DSP_PORTD, 8)   /* 0x38 */

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_active_low_relay_inactive_at_power_on(void)
{
    dig_out_t r;
    dig_out_config_t c = { RELAY_PIN, DIG_OUT_ACTIVE_LOW };
    LATD = 0x0000U;   /* simulate boot state: pin LOW = coil ENERGIZED trap */
    TEST_ASSERT_EQUAL(DIG_OUT_STATUS_OK, dig_out_init(&r, &c));
    /* init must drive INACTIVE immediately: active-low inactive = HIGH */
    TEST_ASSERT_EQUAL_HEX16(0x0100U, LATD & 0x0100U);
    TEST_ASSERT_FALSE(dig_out_is_on(&r));
    TEST_ASSERT_EQUAL_HEX16(0x0000U, TRISD & 0x0100U);   /* output direction */
}

void test_active_low_set_on_drives_low(void)
{
    dig_out_t r;
    dig_out_config_t c = { RELAY_PIN, DIG_OUT_ACTIVE_LOW };
    dig_out_init(&r, &c);
    dig_out_set(&r, true);
    TEST_ASSERT_EQUAL_HEX16(0x0000U, LATD & 0x0100U);   /* coil energized = pin low */
    TEST_ASSERT_TRUE(dig_out_is_on(&r));
}

void test_active_high_laser(void)
{
    dig_out_t l;
    dig_out_config_t c = { DEVPAL_PIN(DSP_PORTD, 10), DIG_OUT_ACTIVE_HIGH };
    dig_out_init(&l, &c);
    dig_out_set(&l, true);
    TEST_ASSERT_EQUAL_HEX16(0x0400U, LATD & 0x0400U);
    dig_out_toggle(&l);
    TEST_ASSERT_EQUAL_HEX16(0x0000U, LATD & 0x0400U);
}

#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dev_dig_out.c");
    RUN_TEST(test_active_low_relay_inactive_at_power_on);
    RUN_TEST(test_active_low_set_on_drives_low);
    RUN_TEST(test_active_high_laser);
    return UnityEnd();
}
#endif
