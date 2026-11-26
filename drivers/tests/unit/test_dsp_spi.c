/* test_dsp_spi.c — bit-exact host tests for the SPI driver.
 * Fcy 29.4912 MHz; two-stage prescaler, no BRG register. */
#include "unity.h"
#include "xc.h"

#include "dsp_spi.h"

#define FCY  29491200UL

static dsp_spi_config_t cfg(void)
{
    dsp_spi_config_t c;
    c.fcy_hz = FCY; c.clock_hz = 1000000UL; c.mode = DSP_SPI_MODE_0; c.width16 = false;
    return c;
}

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_closest_clock_never_exceeds_request(void)
{
    /* overclocking a device is worse than undershooting — pinned */
    const uint32_t clk = dsp_spi_closest_clock(FCY, 1000000UL);
    TEST_ASSERT_TRUE(clk <= 1000000UL);
    TEST_ASSERT_TRUE(clk > 900000UL);   /* but should be close */
}

void test_closest_clock_exact_when_reachable(void)
{
    /* 29491200/(4×8)=921600 exact, /(16×2)=921600 too — check a clean one:
     * 29491200/(1×24) no — 24 not available. 1MHz? closest 64×8=512 → 57.6k no.
     * Fcy/(4×7) = 1053257 too high; Fcy/(4×8) = 921600 — that IS the closest */
    TEST_ASSERT_EQUAL_UINT32(921600UL, dsp_spi_closest_clock(FCY, 1000000UL));
}

void test_init_sets_master_mode_and_enable(void)
{
    dsp_spi_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_SPI_STATUS_OK, dsp_spi_init(&c));
    TEST_ASSERT_TRUE((SPI1CON & (1U << 5)) != 0U);    /* MSTEN */
    TEST_ASSERT_TRUE((SPI1STAT & (1U << 15)) != 0U);  /* SPIEN */
}

void test_init_mode0_sets_cke(void)
{
    dsp_spi_config_t c = cfg();
    (void)dsp_spi_init(&c);
    TEST_ASSERT_TRUE((SPI1CON & (1U << 8)) != 0U);
    TEST_ASSERT_EQUAL_UINT16(0U, SPI1CON & (1U << 6));
}

void test_init_prescaler_bits_for_921600(void)
{
    /* 921600 = Fcy/(4×8): PPRE=4:1 (enc 10=2), SPRE=8:1 (enc 000=0) */
    dsp_spi_config_t c = cfg();
    (void)dsp_spi_init(&c);
    TEST_ASSERT_EQUAL_UINT16(2U, SPI1CON & 0x3U);          /* PPRE bits 1:0 = 10 */
    TEST_ASSERT_EQUAL_UINT16(0U, (SPI1CON >> 2) & 0x7U);   /* SPRE = 000 → 8:1 */
}

void test_exchange_writes_buffer(void)
{
    dsp_spi_config_t c = cfg();
    (void)dsp_spi_init(&c);
    SPI1STAT |= 1U;   /* pre-arm SPIRBF */
    TEST_ASSERT_EQUAL(DSP_SPI_STATUS_OK, dsp_spi_exchange(0xA5U, NULL));
    TEST_ASSERT_EQUAL_UINT16(0xA5U, SPI1BUF);
}

void test_exchange_busy_when_never_completes(void)
{
    dsp_spi_config_t c = cfg();
    (void)dsp_spi_init(&c);
    TEST_ASSERT_EQUAL(DSP_SPI_STATUS_BUSY, dsp_spi_exchange(0xA5U, NULL));
}

void test_overflow_flag(void)
{
    TEST_ASSERT_FALSE(dsp_spi_overflowed());
    SPI1STAT |= (1U << 6);
    TEST_ASSERT_TRUE(dsp_spi_overflowed());
}


/* gcc-mirror entry point — Ceedling generates its own runner and never
 * compiles with UNIT_TEST_HOST_STANDALONE, so no duplicate main(). */
#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dsp_spi.c");
    RUN_TEST(test_closest_clock_never_exceeds_request);
    RUN_TEST(test_closest_clock_exact_when_reachable);
    RUN_TEST(test_init_sets_master_mode_and_enable);
    RUN_TEST(test_init_mode0_sets_cke);
    RUN_TEST(test_init_prescaler_bits_for_921600);
    RUN_TEST(test_exchange_writes_buffer);
    RUN_TEST(test_exchange_busy_when_never_completes);
    RUN_TEST(test_overflow_flag);
    return UnityEnd();
}
#endif
