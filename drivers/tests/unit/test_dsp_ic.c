/* test_dsp_ic.c — host tests for input capture (8 channels). */
#include "unity.h"
#include "xc.h"

#include "dsp_ic.h"

static dsp_ic_config_t cfg(void)
{
    dsp_ic_config_t c = { DSP_IC_EDGE_RISING, DSP_IC_TIMER3 };
    return c;
}

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_rising_encodes_icm3_and_on(void)
{
    dsp_ic_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_IC_STATUS_OK, dsp_ic_init(DSP_IC1, &c));
    TEST_ASSERT_EQUAL_UINT16(3U, IC1CON & 0x7U);
    TEST_ASSERT_TRUE((IC1CON & (1U << 15)) != 0U);
}

void test_edge_encodings(void)
{
    dsp_ic_config_t c = cfg();
    c.edge = DSP_IC_EDGE_FALLING; (void)dsp_ic_init(DSP_IC1, &c);
    TEST_ASSERT_EQUAL_UINT16(2U, IC1CON & 0x7U);
    c.edge = DSP_IC_EDGE_EVERY; (void)dsp_ic_init(DSP_IC1, &c);
    TEST_ASSERT_EQUAL_UINT16(1U, IC1CON & 0x7U);
    c.edge = DSP_IC_EDGE_RISING_DIV16; (void)dsp_ic_init(DSP_IC1, &c);
    TEST_ASSERT_EQUAL_UINT16(5U, IC1CON & 0x7U);
}

void test_timer2_sets_ictmr(void)
{
    dsp_ic_config_t c = cfg();
    c.timer = DSP_IC_TIMER2;
    (void)dsp_ic_init(DSP_IC5, &c);
    TEST_ASSERT_TRUE((IC5CON & (1U << 7)) != 0U);
}

void test_read_pops_when_icbne(void)
{
    dsp_ic_config_t c = cfg();
    (void)dsp_ic_init(DSP_IC8, &c);
    IC8BUF = 31337U;
    IC8CON |= (1U << 3);
    uint16_t cap = 0U;
    TEST_ASSERT_TRUE(dsp_ic_read(DSP_IC8, &cap));
    TEST_ASSERT_EQUAL_UINT16(31337U, cap);
}

void test_read_false_when_empty(void)
{
    dsp_ic_config_t c = cfg();
    (void)dsp_ic_init(DSP_IC1, &c);
    uint16_t cap = 0xEEU;
    TEST_ASSERT_FALSE(dsp_ic_read(DSP_IC1, &cap));
    TEST_ASSERT_EQUAL_UINT16(0xEEU, cap);
}

void test_channel_8_valid_channel_9_invalid(void)
{
    /* 6014 has EIGHT capture modules — the count differs from PIC32's five */
    dsp_ic_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_IC_STATUS_OK, dsp_ic_init(DSP_IC8, &c));
    TEST_ASSERT_EQUAL(DSP_IC_STATUS_INVALID_CHANNEL,
                      dsp_ic_init((dsp_ic_channel_t)DSP_IC_COUNT, &c));
}

void test_overflow_flag(void)
{
    TEST_ASSERT_FALSE(dsp_ic_overflowed(DSP_IC1));
    IC1CON |= (1U << 4);
    TEST_ASSERT_TRUE(dsp_ic_overflowed(DSP_IC1));
}

/* gcc-mirror entry point — Ceedling generates its own runner and never
 * compiles with UNIT_TEST_HOST_STANDALONE, so no duplicate main(). */
#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dsp_ic.c");
    RUN_TEST(test_rising_encodes_icm3_and_on);
    RUN_TEST(test_edge_encodings);
    RUN_TEST(test_timer2_sets_ictmr);
    RUN_TEST(test_read_pops_when_icbne);
    RUN_TEST(test_read_false_when_empty);
    RUN_TEST(test_channel_8_valid_channel_9_invalid);
    RUN_TEST(test_overflow_flag);
    return UnityEnd();
}
#endif
