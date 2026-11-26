/* test_dev_pwm_out.c — host tests, dsPIC device layer. */
#include "unity.h"
#include "xc.h"

#include "pwm_out.h"

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

#define FCY  29491200UL

void test_timer_solver_picks_prescaler_one_when_fits(void)
{
    uint16_t pre = 0U, per = 0U;
    /* 1kHz at 29.49MHz: 29491200/1000 = 29491 fits 16 bits at prescaler 1 */
    TEST_ASSERT_EQUAL_HEX16(1U, pwm_out_solve_timer(FCY, 1000UL, &pre, &per));
    TEST_ASSERT_EQUAL_HEX16(1U, pre);
    TEST_ASSERT_EQUAL_UINT16(29491U, per);
}

void test_timer_solver_escalates_for_low_frequency(void)
{
    uint16_t pre = 0U, per = 0U;
    /* 10Hz: impossible at presc 1 (2.9M counts) — must escalate */
    const uint16_t result = pwm_out_solve_timer(FCY, 10UL, &pre, &per);
    TEST_ASSERT_TRUE(result > 1U);   /* escalated beyond prescaler 1 */
    TEST_ASSERT_TRUE(per >= 1000U);  /* and the period is a sane count */
}

void test_timer_solver_rejects_zero_frequency(void)
{
    uint16_t pre = 0U, per = 0U;
    TEST_ASSERT_EQUAL_HEX16(0U, pwm_out_solve_timer(FCY, 0UL, &pre, &per));
}

void test_rgb_channel_init_programs_oc(void)
{
    pwm_out_channel_t ch;
    TEST_ASSERT_EQUAL(PWM_OUT_STATUS_OK,
        pwm_out_init_channel(&ch, 0U, DSP_OC_TIMER2, FCY, 1000UL));
    /* OC1CON low 3 bits = 110 for PWM mode without fault pin */
    TEST_ASSERT_EQUAL_HEX16(0x0006U, OC1CON & 0x0007U);
    /* TMR2 running at prescaler 1 with 1kHz period */
    TEST_ASSERT_EQUAL_UINT16(29491U - 1U, PR2);   /* PRx is period-1 */
}

void test_permille_maps_to_ocrs(void)
{
    pwm_out_channel_t ch;
    pwm_out_init_channel(&ch, 0U, DSP_OC_TIMER2, FCY, 1000UL);
    pwm_out_set_permille(&ch, 500U);
    /* half of period 29491 -> OC1RS ~14745 or 14746 */
    TEST_ASSERT_TRUE(OC1RS >= 14745U && OC1RS <= 14746U);
}

void test_permille_over_range_rejected(void)
{
    pwm_out_channel_t ch;
    pwm_out_init_channel(&ch, 0U, DSP_OC_TIMER2, FCY, 1000UL);
    TEST_ASSERT_EQUAL(PWM_OUT_STATUS_INVALID_PARAM, pwm_out_set_permille(&ch, 1001U));
}

#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dev_pwm_out.c");
    RUN_TEST(test_timer_solver_picks_prescaler_one_when_fits);
    RUN_TEST(test_timer_solver_escalates_for_low_frequency);
    RUN_TEST(test_timer_solver_rejects_zero_frequency);
    RUN_TEST(test_rgb_channel_init_programs_oc);
    RUN_TEST(test_permille_maps_to_ocrs);
    RUN_TEST(test_permille_over_range_rejected);
    return UnityEnd();
}
#endif
