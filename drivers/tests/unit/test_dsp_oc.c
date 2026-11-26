/* test_dsp_oc.c — host tests for output compare (8 channels). */
#include "unity.h"
#include "xc.h"

#include "dsp_oc.h"

static dsp_oc_config_t cfg(void)
{
    dsp_oc_config_t c = { DSP_OC_MODE_PWM, DSP_OC_TIMER2, 230U };
    return c;
}

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_pwm_encodes_ocm6_and_on(void)
{
    dsp_oc_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_OC_STATUS_OK, dsp_oc_init(DSP_OC1, &c));
    TEST_ASSERT_EQUAL_UINT16(6U, OC1CON & 0x7U);
    TEST_ASSERT_TRUE((OC1CON & (1U << 15)) != 0U);
}

void test_startup_writes_r_and_rs(void)
{
    dsp_oc_config_t c = cfg();
    (void)dsp_oc_init(DSP_OC1, &c);
    TEST_ASSERT_EQUAL_UINT16(230U, OC1R);
    TEST_ASSERT_EQUAL_UINT16(230U, OC1RS);
}

void test_duty_update_writes_rs_only(void)
{
    dsp_oc_config_t c = cfg();
    (void)dsp_oc_init(DSP_OC1, &c);
    (void)dsp_oc_set_compare(DSP_OC1, 100U);
    TEST_ASSERT_EQUAL_UINT16(100U, OC1RS);
    TEST_ASSERT_EQUAL_UINT16(230U, OC1R);
}

void test_timer3_octsel(void)
{
    dsp_oc_config_t c = cfg();
    c.timer = DSP_OC_TIMER3;
    (void)dsp_oc_init(DSP_OC4, &c);
    TEST_ASSERT_TRUE((OC4CON & (1U << 3)) != 0U);
}

void test_pwm_permille_math(void)
{
    dsp_oc_config_t c = cfg();
    (void)dsp_oc_init(DSP_OC1, &c);
    (void)dsp_oc_set_pwm_permille(DSP_OC1, 250U, 460U);
    TEST_ASSERT_EQUAL_UINT16(115U, OC1RS);
}

void test_permille_over_1000_rejected(void)
{
    TEST_ASSERT_EQUAL(DSP_OC_STATUS_INVALID_PARAM,
                      dsp_oc_set_pwm_permille(DSP_OC1, 1001U, 460U));
}

void test_channel_8_valid(void)
{
    dsp_oc_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_OC_STATUS_OK, dsp_oc_init(DSP_OC8, &c));
    TEST_ASSERT_EQUAL_UINT16(230U, OC8RS);
    TEST_ASSERT_EQUAL_UINT16(0U, OC2RS);   /* channel isolation */
}


/* gcc-mirror entry point — Ceedling generates its own runner and never
 * compiles with UNIT_TEST_HOST_STANDALONE, so no duplicate main(). */
#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dsp_oc.c");
    RUN_TEST(test_pwm_encodes_ocm6_and_on);
    RUN_TEST(test_startup_writes_r_and_rs);
    RUN_TEST(test_duty_update_writes_rs_only);
    RUN_TEST(test_timer3_octsel);
    RUN_TEST(test_pwm_permille_math);
    RUN_TEST(test_permille_over_1000_rejected);
    RUN_TEST(test_channel_8_valid);
    return UnityEnd();
}
#endif
