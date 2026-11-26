/* test_dsp_adc.c — bit-exact host tests for the ADC driver. */
#include "unity.h"
#include "xc.h"

#include "dsp_adc.h"

#define FCY  29491200UL

static dsp_adc_config_t cfg(void)
{
    dsp_adc_config_t c;
    c.fcy_hz = FCY; c.sample_cycles = 4U;
    return c;
}

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_adcs_meets_154ns_floor(void)
{
    /* Tad = Tcy(ADCS+1)/2 ≥ 154ns → ADCS+1 ≥ 2×154e-9×29.4912e6 = 9.08 → 10 → ADCS 9 */
    TEST_ASSERT_EQUAL_UINT8(9U, dsp_adc_adcs_value(FCY));
}

void test_init_configures_all_digital_first(void)
{
    dsp_adc_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_ADC_STATUS_OK, dsp_adc_init(&c));
    TEST_ASSERT_EQUAL_HEX16(0xFFFFU, ADPCFG);   /* the GPIO-killing default is defeated */
    TEST_ASSERT_TRUE((ADCON1 & (1U << 15)) != 0U);
}

void test_init_writes_samc_adcs(void)
{
    dsp_adc_config_t c = cfg();
    (void)dsp_adc_init(&c);
    TEST_ASSERT_EQUAL_UINT16(4U, (ADCON3 >> 8) & 0x1FU);
    TEST_ASSERT_EQUAL_UINT16(9U, ADCON3 & 0x3FU);
}

void test_read_marks_pin_analog(void)
{
    dsp_adc_config_t c = cfg();
    (void)dsp_adc_init(&c);
    ADCON1 |= 1U;   /* pre-arm DONE */
    uint16_t r = 0U;
    TEST_ASSERT_EQUAL(DSP_ADC_STATUS_OK, dsp_adc_read_input(5U, &r));
    TEST_ASSERT_EQUAL_HEX16(0xFFFFU & ~(1U << 5), ADPCFG);
}

void test_read_selects_mux_channel(void)
{
    dsp_adc_config_t c = cfg();
    (void)dsp_adc_init(&c);
    ADCON1 |= 1U;
    uint16_t r = 0U;
    (void)dsp_adc_read_input(5U, &r);
    TEST_ASSERT_EQUAL_UINT16(5U, (ADCHS >> 4) & 0xFU);
}

void test_read_returns_12bit_masked_result(void)
{
    dsp_adc_config_t c = cfg();
    (void)dsp_adc_init(&c);
    ADCON1 |= 1U;
    ADCBUF0 = 0xFFFFU;   /* high bits must be masked off — 12-bit silicon */
    uint16_t r = 0U;
    (void)dsp_adc_read_input(0U, &r);
    TEST_ASSERT_EQUAL_UINT16(0x0FFFU, r);
}

void test_read_busy_when_done_never_sets(void)
{
    dsp_adc_config_t c = cfg();
    (void)dsp_adc_init(&c);
    uint16_t r = 0U;
    TEST_ASSERT_EQUAL(DSP_ADC_STATUS_BUSY, dsp_adc_read_input(0U, &r));
}

void test_rejects_channel_16(void)
{
    uint16_t r = 0U;
    TEST_ASSERT_EQUAL(DSP_ADC_STATUS_INVALID_CHANNEL, dsp_adc_read_input(16U, &r));
}

/* gcc-mirror entry point — Ceedling generates its own runner and never
 * compiles with UNIT_TEST_HOST_STANDALONE, so no duplicate main(). */
#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dsp_adc.c");
    RUN_TEST(test_adcs_meets_154ns_floor);
    RUN_TEST(test_init_configures_all_digital_first);
    RUN_TEST(test_init_writes_samc_adcs);
    RUN_TEST(test_read_marks_pin_analog);
    RUN_TEST(test_read_selects_mux_channel);
    RUN_TEST(test_read_returns_12bit_masked_result);
    RUN_TEST(test_read_busy_when_done_never_sets);
    RUN_TEST(test_rejects_channel_16);
    return UnityEnd();
}
#endif
