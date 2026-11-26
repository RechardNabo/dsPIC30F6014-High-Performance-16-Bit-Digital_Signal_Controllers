/* test_dsp_gpio.c — bit-exact host tests for the GPIO driver. */
#include "unity.h"
#include "xc.h"

#include "dsp_gpio.h"

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_set_output_clears_tris_bits(void)
{
    TRISD = 0xFFFFU;
    TEST_ASSERT_EQUAL(DSP_GPIO_STATUS_OK, dsp_gpio_set_output(DSP_PORTD, 0x000FU));
    TEST_ASSERT_EQUAL_HEX16(0xFFF0U, TRISD);
}

void test_set_input_sets_tris_bits(void)
{
    TRISA = 0x0000U;
    TEST_ASSERT_EQUAL(DSP_GPIO_STATUS_OK, dsp_gpio_set_input(DSP_PORTA, 0xF000U));
    TEST_ASSERT_EQUAL_HEX16(0xF000U, TRISA);
}

void test_write_masked_preserves_other_pins(void)
{
    /* RD0/RD1 are CAN-shared — LED writes must never touch them when masked */
    LATD = 0x0003U;
    TEST_ASSERT_EQUAL(DSP_GPIO_STATUS_OK, dsp_gpio_write(DSP_PORTD, 0x000CU, 0x0004U));
    TEST_ASSERT_EQUAL_HEX16(0x0007U, LATD);   /* bits 0-1 untouched, bit 2 set */
}

void test_write_clears_masked_bits(void)
{
    LATD = 0x000FU;
    (void)dsp_gpio_write(DSP_PORTD, 0x0003U, 0x0000U);
    TEST_ASSERT_EQUAL_HEX16(0x000CU, LATD);
}

void test_read_returns_port_not_latch(void)
{
    /* pins can differ from latch — reads must come from PORTx */
    PORTA = 0xA5A5U;
    LATA  = 0x0000U;
    uint16_t value = 0U;
    TEST_ASSERT_EQUAL(DSP_GPIO_STATUS_OK, dsp_gpio_read(DSP_PORTA, &value));
    TEST_ASSERT_EQUAL_HEX16(0xA5A5U, value);
}

void test_toggle_flips_masked_only(void)
{
    LATD = 0x0005U;
    (void)dsp_gpio_toggle(DSP_PORTD, 0x0003U);
    TEST_ASSERT_EQUAL_HEX16(0x0006U, LATD);
}

void test_invalid_port_rejected(void)
{
    TEST_ASSERT_EQUAL(DSP_GPIO_STATUS_INVALID_PORT,
                      dsp_gpio_set_output((dsp_gpio_port_t)DSP_PORT_COUNT, 1U));
    TEST_ASSERT_EQUAL(DSP_GPIO_STATUS_INVALID_PORT,
                      dsp_gpio_read((dsp_gpio_port_t)99, NULL));
}

/* gcc-mirror entry point — Ceedling generates its own runner and never
 * compiles with UNIT_TEST_HOST_STANDALONE, so no duplicate main(). */
#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dsp_gpio.c");
    RUN_TEST(test_set_output_clears_tris_bits);
    RUN_TEST(test_set_input_sets_tris_bits);
    RUN_TEST(test_write_masked_preserves_other_pins);
    RUN_TEST(test_write_clears_masked_bits);
    RUN_TEST(test_read_returns_port_not_latch);
    RUN_TEST(test_toggle_flips_masked_only);
    RUN_TEST(test_invalid_port_rejected);
    return UnityEnd();
}
#endif
