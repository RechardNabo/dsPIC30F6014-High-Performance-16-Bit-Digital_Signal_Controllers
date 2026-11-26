/* test_dsp_i2c.c — host tests for I2C. The divisor formula differs from
 * PIC32 — porting the wrong one is the exact cross-family bug pinned here. */
#include "unity.h"
#include "xc.h"

#include "dsp_i2c.h"

#define FCY  29491200UL

static dsp_i2c_config_t cfg(void)
{
    dsp_i2c_config_t c = { FCY, 400000UL };
    return c;
}

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_divisor_family_manual_formula(void)
{
    /* (FCY/F − FCY/1111111) − 1 = 73.728−26.54−1: integer division per term:
     * 29491200/400000 = 73, 29491200/1111111 = 26 → 73−26−1 = 46 */
    TEST_ASSERT_EQUAL_UINT32(46U, dsp_i2c_divisor(FCY, 400000UL));
}

void test_init_writes_brg_and_enables(void)
{
    dsp_i2c_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_I2C_STATUS_OK, dsp_i2c_init(&c));
    TEST_ASSERT_EQUAL_UINT16(46U, I2CBRG);
    TEST_ASSERT_TRUE((I2CCON & (1U << 15)) != 0U);
}

void test_start_sets_sen_unless_collision(void)
{
    dsp_i2c_config_t c = cfg();
    (void)dsp_i2c_init(&c);
    TEST_ASSERT_EQUAL(DSP_I2C_STATUS_OK, dsp_i2c_start());
    TEST_ASSERT_TRUE((I2CCON & 1U) != 0U);
    I2CSTAT |= (1U << 10);
    TEST_ASSERT_EQUAL(DSP_I2C_STATUS_BUS_COLLISION, dsp_i2c_start());
}

void test_write_byte_loads_trn_unless_tbf(void)
{
    dsp_i2c_config_t c = cfg();
    (void)dsp_i2c_init(&c);
    TEST_ASSERT_EQUAL(DSP_I2C_STATUS_OK, dsp_i2c_write_byte(0x55U));
    TEST_ASSERT_EQUAL_UINT16(0x55U, I2CTRN);
    I2CSTAT |= 1U;
    TEST_ASSERT_EQUAL(DSP_I2C_STATUS_BUSY, dsp_i2c_write_byte(0x55U));
}

void test_read_byte_final_nack(void)
{
    dsp_i2c_config_t c = cfg();
    (void)dsp_i2c_init(&c);
    I2CRCV = 0x99U;
    I2CSTAT |= (1U << 1);
    uint8_t b = 0U;
    TEST_ASSERT_EQUAL(DSP_I2C_STATUS_OK, dsp_i2c_read_byte(&b, true));
    TEST_ASSERT_EQUAL_UINT8(0x99U, b);
    TEST_ASSERT_TRUE((I2CCON & (1U << 5)) != 0U);   /* ACKDT — NACK */
    TEST_ASSERT_TRUE((I2CCON & (1U << 4)) != 0U);   /* ACKEN */
}

void test_ackdt_bit_position_differs_from_pic32(void)
{
    /* PIC32 ACKDT is bit 6, dsPIC bit 5 — the port would compile either way,
     * only the bit-exact test catches it */
    dsp_i2c_config_t c = cfg();
    (void)dsp_i2c_init(&c);
    I2CRCV = 0U;
    I2CSTAT |= (1U << 1);
    uint8_t b = 0U;
    (void)dsp_i2c_read_byte(&b, false);
    TEST_ASSERT_EQUAL_UINT16(0U, I2CCON & (1U << 5));   /* cleared for ACK */
}

/* gcc-mirror entry point — Ceedling generates its own runner and never
 * compiles with UNIT_TEST_HOST_STANDALONE, so no duplicate main(). */
#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dsp_i2c.c");
    RUN_TEST(test_divisor_family_manual_formula);
    RUN_TEST(test_init_writes_brg_and_enables);
    RUN_TEST(test_start_sets_sen_unless_collision);
    RUN_TEST(test_write_byte_loads_trn_unless_tbf);
    RUN_TEST(test_read_byte_final_nack);
    RUN_TEST(test_ackdt_bit_position_differs_from_pic32);
    return UnityEnd();
}
#endif
