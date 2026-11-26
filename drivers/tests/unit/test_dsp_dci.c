/* test_dsp_dci.c — host tests for the DCI codec interface. */
#include "unity.h"
#include "xc.h"

#include "dsp_dci.h"

static dsp_dci_config_t cfg(void)
{
    dsp_dci_config_t c;
    c.format = DSP_DCI_FORMAT_I2S;
    c.data_words = 2U;    /* stereo */
    c.word_length = 16U;
    c.frame_clocks = 16U; /* Si3000 frame width */
    return c;
}

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_init_encodes_ws_minus_one(void)
{
    dsp_dci_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_DCI_STATUS_OK, dsp_dci_init(&c));
    TEST_ASSERT_EQUAL_UINT16(15U, DCICON2 & 0xFU);        /* WS = length−1 */
    TEST_ASSERT_EQUAL_UINT16(15U, (DCICON2 >> 4) & 0xFU); /* COFSG = clocks−1 */
}

void test_init_enables_dci(void)
{
    dsp_dci_config_t c = cfg();
    (void)dsp_dci_init(&c);
    TEST_ASSERT_TRUE((DCICON1 & (1U << 15)) != 0U);
}

void test_rejects_frame_narrower_than_payload(void)
{
    dsp_dci_config_t c = cfg();
    c.frame_clocks = 8U;   /* narrower than one 16-bit word ? illegal */
    c.data_words = 2U;
    c.word_length = 16U;
    TEST_ASSERT_EQUAL(DSP_DCI_STATUS_INVALID_PARAM, dsp_dci_init(&c));
}

void test_rejects_word_length_over_16(void)
{
    dsp_dci_config_t c = cfg();
    c.word_length = 17U;
    c.frame_clocks = 16U;
    c.data_words = 1U;
    TEST_ASSERT_EQUAL(DSP_DCI_STATUS_INVALID_PARAM, dsp_dci_init(&c));
}

void test_write_sample_lands_in_txbuf(void)
{
    dsp_dci_config_t c = cfg();
    (void)dsp_dci_init(&c);
    TEST_ASSERT_EQUAL(DSP_DCI_STATUS_OK, dsp_dci_write_sample(0x5A5AU));
    TEST_ASSERT_EQUAL_UINT16(0x5A5AU, TXBUF0);
}

void test_read_sample_when_rx_full(void)
{
    RXBUF0 = 0x1234U;
    RXSTAT0 |= 1U;
    uint16_t s = 0U;
    TEST_ASSERT_TRUE(dsp_dci_read_sample(&s));
    TEST_ASSERT_EQUAL_UINT16(0x1234U, s);
}

void test_read_false_when_empty(void)
{
    uint16_t s = 0xEEU;
    TEST_ASSERT_FALSE(dsp_dci_read_sample(&s));
    TEST_ASSERT_EQUAL_UINT16(0xEEU, s);
}


/* gcc-mirror entry point — Ceedling generates its own runner and never
 * compiles with UNIT_TEST_HOST_STANDALONE, so no duplicate main(). */
#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dsp_dci.c");
    RUN_TEST(test_init_encodes_ws_minus_one);
    RUN_TEST(test_init_enables_dci);
    RUN_TEST(test_rejects_frame_narrower_than_payload);
    RUN_TEST(test_rejects_word_length_over_16);
    RUN_TEST(test_write_sample_lands_in_txbuf);
    RUN_TEST(test_read_sample_when_rx_full);
    RUN_TEST(test_read_false_when_empty);
    return UnityEnd();
}
#endif
