/* test_dev_analog_in.c — host tests, dsPIC device layer. */
#include "unity.h"
#include "xc.h"

#include "analog_in.h"
#include "../../devices/kit/kit.h"

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

static void prime_adc(uint16_t raw)
{
    ADCON1 |= 1U;     /* DONE pre-armed — instant-completion mock model */
    ADCBUF0 = raw;
}

void test_lm35_scaling_exact(void)
{
    analog_in_t s;
    analog_in_config_t c = kit_analog_config(KIT_LM35, 0U);
    int32_t centic = 0;
    TEST_ASSERT_EQUAL(ANALOG_IN_STATUS_OK, analog_in_init(&s, &c));
    prime_adc(124U);   /* 124/4095 * 3300mV /10mV-per-C = 9.99C -> 999 centi */
    TEST_ASSERT_EQUAL(ANALOG_IN_STATUS_OK, analog_in_read_scaled(&s, &centic));
    TEST_ASSERT_EQUAL_INT32(999, centic);
}

void test_joystick_permille_full_scale(void)
{
    analog_in_t s;
    analog_in_config_t c = kit_analog_config(KIT_JOYSTICK, 0U);
    int32_t permille = 0;
    analog_in_init(&s, &c);
    prime_adc(4095U);
    analog_in_read_scaled(&s, &permille);
    TEST_ASSERT_EQUAL_INT32(1000, permille);
}

void test_invalid_channel_rejected(void)
{
    analog_in_t s;
    analog_in_config_t c = { 16U, 1, 1, 0 };   /* dsPIC: inputs 0-15 only */
    TEST_ASSERT_EQUAL(ANALOG_IN_STATUS_INVALID_CONFIG, analog_in_init(&s, &c));
}

#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dev_analog_in.c");
    RUN_TEST(test_lm35_scaling_exact);
    RUN_TEST(test_joystick_permille_full_scale);
    RUN_TEST(test_invalid_channel_rejected);
    return UnityEnd();
}
#endif
