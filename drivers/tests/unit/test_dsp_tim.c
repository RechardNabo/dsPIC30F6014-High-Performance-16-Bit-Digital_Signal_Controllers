/* test_dsp_tim.c — bit-exact host tests for the timer driver. */
#include "unity.h"
#include "xc.h"

#include "dsp_tim.h"

static dsp_tim_config_t cfg(void)
{
    dsp_tim_config_t c;
    c.prescaler = 64U; c.period_counts = 461U;   /* ~1 kHz at 29.4912 MHz/64 */
    return c;
}

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_tckps_sits_in_bits_5_4_not_6_4(void)
{
    /* cross-family port trap — PIC32 uses 6:4, this silicon 5:4 */
    dsp_tim_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_TIM_STATUS_OK, dsp_tim_init(DSP_TIM2, &c));
    TEST_ASSERT_EQUAL_UINT16(2U, (T2CON >> 4) & 0x3U);   /* 64 = encoding 2, 2-bit field */
}

void test_period_minus_one(void)
{
    dsp_tim_config_t c = cfg();
    (void)dsp_tim_init(DSP_TIM2, &c);
    TEST_ASSERT_EQUAL_UINT16(460U, PR2);
}

void test_prescaler_encoding_shared_two_bit_field(void)
{
    /* dsPIC30F: same 2-bit encoding on every timer ? 1/8/64/256 only.
     * The 8-value PIC32 table does not exist here. */
    TEST_ASSERT_EQUAL_UINT8(2U, dsp_tim_prescaler_bits(DSP_TIM1, 64U));
    TEST_ASSERT_EQUAL_UINT8(2U, dsp_tim_prescaler_bits(DSP_TIM3, 64U));
    TEST_ASSERT_EQUAL_UINT8(0xFFU, dsp_tim_prescaler_bits(DSP_TIM2, 2U));
    TEST_ASSERT_EQUAL_UINT8(0xFFU, dsp_tim_prescaler_bits(DSP_TIM4, 16U));
}

void test_start_stop_toggle_ton(void)
{
    dsp_tim_config_t c = cfg();
    (void)dsp_tim_init(DSP_TIM2, &c);
    (void)dsp_tim_start(DSP_TIM2);
    TEST_ASSERT_TRUE((T2CON & (1U << 15)) != 0U);
    (void)dsp_tim_stop(DSP_TIM2);
    TEST_ASSERT_EQUAL_UINT16(0U, T2CON & (1U << 15));
}

void test_32bit_pair_sets_t32_even_only(void)
{
    dsp_tim_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_TIM_STATUS_OK, dsp_tim_init_32bit(DSP_TIM2, &c));
    TEST_ASSERT_TRUE((T2CON & (1U << 3)) != 0U);
    TEST_ASSERT_EQUAL(DSP_TIM_STATUS_INVALID_CHANNEL, dsp_tim_init_32bit(DSP_TIM3, &c));
}

void test_count_and_reset(void)
{
    TMR4 = 777U;
    TEST_ASSERT_EQUAL_UINT32(777U, dsp_tim_count(DSP_TIM4));
    dsp_tim_reset_count(DSP_TIM4);
    TEST_ASSERT_EQUAL_UINT32(0U, dsp_tim_count(DSP_TIM4));
}

void test_init_zeroes_count(void)
{
    TMR5 = 1234U;
    dsp_tim_config_t c = cfg();
    (void)dsp_tim_init(DSP_TIM5, &c);
    TEST_ASSERT_EQUAL_UINT16(0U, TMR5);
}



/* gcc-mirror entry point — Ceedling generates its own runner and never
 * compiles with UNIT_TEST_HOST_STANDALONE, so no duplicate main(). */
#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dsp_tim.c");
    RUN_TEST(test_tckps_sits_in_bits_5_4_not_6_4);
    RUN_TEST(test_period_minus_one);
    RUN_TEST(test_prescaler_encoding_shared_two_bit_field);
    RUN_TEST(test_start_stop_toggle_ton);
    RUN_TEST(test_32bit_pair_sets_t32_even_only);
    RUN_TEST(test_count_and_reset);
    RUN_TEST(test_init_zeroes_count);
    return UnityEnd();
}
#endif
