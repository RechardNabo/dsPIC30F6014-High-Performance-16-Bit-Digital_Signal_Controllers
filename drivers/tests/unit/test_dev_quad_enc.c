/* test_dev_quad_enc.c — host tests, dsPIC device layer. */
#include "unity.h"
#include "xc.h"

#include "quad_enc.h"
#include "devpal.h"

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

/* encoder pins: CLK=RB8 (bit2 of cur), DT=RB9 (bit1) — injection helper */
static void set_enc(uint8_t ab)
{
    /* ab bit1=A(bit2 of state) bit0=B — map to PORTB bits 8/9 */
    PORTB = (PORTB & ~0x0300U)
          | ((ab & 0x02U) ? 0x0100U : 0U)   /* A -> RB8 */
          | ((ab & 0x01U) ? 0x0200U : 0U);  /* B -> RB9 */
}

void test_full_detent_cycle_counts_four_steps(void)
{
    quad_enc_t q;
    quad_enc_config_t c = { DEVPAL_PIN(DSP_PORTB, 8), DEVPAL_PIN(DSP_PORTB, 9), 1 };
    int i;
    /* CW cycle: 00-01-11-10-00 = 4 steps = 1 detent */
    const uint8_t cw[5] = { 0x00U, 0x01U, 0x03U, 0x02U, 0x00U };
    TEST_ASSERT_EQUAL(QUAD_ENC_STATUS_OK, quad_enc_init(&q, &c));
    set_enc(cw[0]);
    quad_enc_sample(&q);
    for (i = 1; i < 5; i++) {
        set_enc(cw[i]);
        quad_enc_sample(&q);
    }
    TEST_ASSERT_EQUAL_INT32(4, quad_enc_count(&q));
    TEST_ASSERT_EQUAL_INT32(1, quad_enc_detents(&q));
}

void test_two_bit_jump_is_noise_rejected(void)
{
    quad_enc_t q;
    quad_enc_config_t c = { DEVPAL_PIN(DSP_PORTB, 8), DEVPAL_PIN(DSP_PORTB, 9), 1 };
    quad_enc_init(&q, &c);
    set_enc(0x00U);
    quad_enc_sample(&q);
    set_enc(0x03U);   /* 00 -> 11 impossible in one real step */
    quad_enc_sample(&q);
    TEST_ASSERT_EQUAL_INT32(0, quad_enc_count(&q));
}

void test_ccw_counts_negative(void)
{
    quad_enc_t q;
    quad_enc_config_t c = { DEVPAL_PIN(DSP_PORTB, 8), DEVPAL_PIN(DSP_PORTB, 9), 1 };
    const uint8_t ccw[5] = { 0x00U, 0x02U, 0x03U, 0x01U, 0x00U };
    int i;
    quad_enc_init(&q, &c);
    set_enc(ccw[0]);
    quad_enc_sample(&q);
    for (i = 1; i < 5; i++) {
        set_enc(ccw[i]);
        quad_enc_sample(&q);
    }
    TEST_ASSERT_EQUAL_INT32(-4, quad_enc_count(&q));
}

#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dev_quad_enc.c");
    RUN_TEST(test_full_detent_cycle_counts_four_steps);
    RUN_TEST(test_two_bit_jump_is_noise_rejected);
    RUN_TEST(test_ccw_counts_negative);
    return UnityEnd();
}
#endif
