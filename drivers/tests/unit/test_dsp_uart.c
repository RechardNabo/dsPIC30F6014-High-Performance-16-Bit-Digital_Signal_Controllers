/* test_dsp_uart.c — bit-exact host tests for the UART driver.
 * Fcy = 7.3728 MHz × 16 / 4 = 29.4912 MHz — the crystal-friendly clock
 * that makes standard bauds land exactly. */
#include "unity.h"
#include "xc.h"

#include "dsp_uart.h"

#define FCY  29491200UL

static dsp_uart_config_t cfg(void)
{
    dsp_uart_config_t c;
    c.fcy_hz = FCY;
    c.baud = 115200UL;
    c.high_speed = false;
    c.flow_control = false;
    return c;
}

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_init_rejects_invalid_channel(void)
{
    dsp_uart_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_UART_STATUS_INVALID_CHANNEL,
                      dsp_uart_init((dsp_uart_channel_t)DSP_UART_CHANNEL_COUNT, &c));
}

void test_init_115200_exact_divisor(void)
{
    /* 29491200/(16×115200) − 1 = 15 exactly — zero error, the reason
     * this crystal exists */
    dsp_uart_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_UART_STATUS_OK, dsp_uart_init(DSP_UART1, &c));
    TEST_ASSERT_EQUAL_UINT16(15U, U1BRG);
    TEST_ASSERT_EQUAL_UINT32(115200UL, dsp_uart_actual_baud(&c));
}

void test_init_sets_uanble_after_format(void)
{
    dsp_uart_config_t c = cfg();
    (void)dsp_uart_init(DSP_UART1, &c);
    TEST_ASSERT_TRUE((U1MODE & (1U << 15)) != 0U);   /* UARTEN */
    TEST_ASSERT_EQUAL_UINT16(0U, U1MODE & (0x3U << 1));  /* 8N1 PDSEL=00 */
    TEST_ASSERT_TRUE((U1STA & (1U << 10)) != 0U);    /* UTXEN */
}

void test_flow_control_sets_uen_bits(void)
{
    dsp_uart_config_t c = cfg();
    c.flow_control = true;
    (void)dsp_uart_init(DSP_UART2, &c);
    TEST_ASSERT_TRUE((U2MODE & (1U << 11)) != 0U);
}

void test_high_speed_sets_brgh_and_quarters_divisor(void)
{
    dsp_uart_config_t c = cfg();
    c.high_speed = true;
    (void)dsp_uart_init(DSP_UART1, &c);
    /* 29491200/(4×115200) − 1 = 63 */
    TEST_ASSERT_EQUAL_UINT16(63U, U1BRG);
    TEST_ASSERT_TRUE((U1MODE & (1U << 3)) != 0U);
}

void test_init_rejects_impossible_baud(void)
{
    dsp_uart_config_t c = cfg();
    c.baud = 100UL;   /* divisor 18431 fits actually — use 50: 36863 fits too.
                         truly impossible: baud=28 → 65794 > 65535 */
    c.baud = 28UL;
    TEST_ASSERT_EQUAL(DSP_UART_STATUS_INVALID_BAUD, dsp_uart_init(DSP_UART1, &c));
}

void test_write_byte_lands_in_txreg(void)
{
    dsp_uart_config_t c = cfg();
    (void)dsp_uart_init(DSP_UART2, &c);
    TEST_ASSERT_TRUE(dsp_uart_write_byte(DSP_UART2, 0x5AU));
    TEST_ASSERT_EQUAL_UINT16(0x5AU, U2TXREG);
}

void test_write_refused_when_utxbf(void)
{
    dsp_uart_config_t c = cfg();
    (void)dsp_uart_init(DSP_UART2, &c);
    U2STA |= (1U << 9);
    TEST_ASSERT_FALSE(dsp_uart_write_byte(DSP_UART2, 0x5AU));
    TEST_ASSERT_EQUAL_UINT16(0U, U2TXREG);
}

void test_read_byte_pops_rxreg(void)
{
    dsp_uart_config_t c = cfg();
    (void)dsp_uart_init(DSP_UART1, &c);
    U1RXREG = 0x42U;
    U1STA |= 1U;
    uint8_t byte = 0U;
    TEST_ASSERT_TRUE(dsp_uart_read_byte(DSP_UART1, &byte));
    TEST_ASSERT_EQUAL_UINT8(0x42U, byte);
}

void test_errors_map_and_clear_oerr(void)
{
    dsp_uart_config_t c = cfg();
    (void)dsp_uart_init(DSP_UART1, &c);
    U1STA |= (1U << 1) | (1U << 2) | (1U << 3);
    TEST_ASSERT_EQUAL_UINT8(DSP_UART_ERR_OERR | DSP_UART_ERR_FERR | DSP_UART_ERR_PERR,
                            dsp_uart_errors(DSP_UART1));
    dsp_uart_clear_errors(DSP_UART1);
    TEST_ASSERT_EQUAL_UINT16(0U, U1STA & (1U << 1));
    TEST_ASSERT_TRUE((U1STA & (1U << 2)) != 0U);
}

/* gcc-mirror entry point — Ceedling generates its own runner and never
 * compiles with UNIT_TEST_HOST_STANDALONE, so no duplicate main(). */
#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dsp_uart.c");
    RUN_TEST(test_init_rejects_invalid_channel);
    RUN_TEST(test_init_115200_exact_divisor);
    RUN_TEST(test_init_sets_uanble_after_format);
    RUN_TEST(test_flow_control_sets_uen_bits);
    RUN_TEST(test_high_speed_sets_brgh_and_quarters_divisor);
    RUN_TEST(test_init_rejects_impossible_baud);
    RUN_TEST(test_write_byte_lands_in_txreg);
    RUN_TEST(test_write_refused_when_utxbf);
    RUN_TEST(test_read_byte_pops_rxreg);
    RUN_TEST(test_errors_map_and_clear_oerr);
    return UnityEnd();
}
#endif
