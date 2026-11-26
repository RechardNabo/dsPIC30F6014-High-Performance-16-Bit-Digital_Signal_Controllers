/* test_dsp_can.c — host tests for CAN1. Bit timing math is the star:
 * wrong timing is silent until the bus loads, so the numbers are pinned. */
#include "unity.h"
#include "xc.h"

#include <string.h>

#include "dsp_can.h"

#define FCY  29491200UL

static dsp_can_config_t cfg(void)
{
    dsp_can_config_t c;
    c.fcy_hz = FCY; c.bitrate = 250000UL; c.mode = DSP_CAN_MODE_LOOPBACK;
    return c;
}

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_timing_250k_at_29p4912mhz(void)
{
    uint8_t brp, prop, ps1, ps2;
    TEST_ASSERT_TRUE(dsp_can_compute_timing(FCY, 250000UL, &brp, &prop, &ps1, &ps2));
    /* direct integer math: actual = Fcy / (2·(brp+1)·bit_tq) */
    const uint32_t bit_tq = 1U + (prop + 1U) + (ps1 + 1U) + (ps2 + 1U);
    const uint32_t actual = FCY / (2U * (uint32_t)(brp + 1U) * bit_tq);
    /* within 2% — exact 250k is provably impossible on this crystal;
     * the best legal fit is 245.76k, 1.7% low */
    TEST_ASSERT_UINT32_WITHIN(5000UL, 250000UL, actual);
}

void test_timing_segments_within_hardware_limits(void)
{
    uint8_t brp, prop, ps1, ps2;
    TEST_ASSERT_TRUE(dsp_can_compute_timing(FCY, 500000UL, &brp, &prop, &ps1, &ps2));
    TEST_ASSERT_TRUE(brp < 64U);
    TEST_ASSERT_TRUE((ps1 + 1U) <= 8U);
    TEST_ASSERT_TRUE((ps2 + 1U) >= 2U && (ps2 + 1U) <= 8U);
    TEST_ASSERT_TRUE((prop + 1U) <= 8U);
}

void test_timing_impossible_bitrate_rejected(void)
{
    uint8_t brp, prop, ps1, ps2;
    /* 97 baud — no integer Tq solution exists */
    TEST_ASSERT_FALSE(dsp_can_compute_timing(FCY, 97UL, &brp, &prop, &ps1, &ps2));
}

void test_init_loopback_reqop_encoding(void)
{
    dsp_can_config_t c = cfg();
    TEST_ASSERT_EQUAL(DSP_CAN_STATUS_OK, dsp_can_init(&c));
    /* REQOP bits 10:8 = 011 loopback */
    TEST_ASSERT_EQUAL_UINT16(3U, (C1CTRL >> 8) & 0x7U);
}

void test_init_normal_mode_reqop_zero(void)
{
    dsp_can_config_t c = cfg();
    c.mode = DSP_CAN_MODE_NORMAL;
    (void)dsp_can_init(&c);
    TEST_ASSERT_EQUAL_UINT16(0U, (C1CTRL >> 8) & 0x7U);
}

void test_send_standard_frame_packing(void)
{
    dsp_can_config_t c = cfg();
    (void)dsp_can_init(&c);
    dsp_can_frame_t f;
    memset(&f, 0, sizeof(f));
    f.id = 0x123U; f.extended = false; f.dlc = 2U;
    f.data[0] = 0xAAU; f.data[1] = 0xBBU;
    TEST_ASSERT_EQUAL(DSP_CAN_STATUS_OK, dsp_can_send(&f));
    /* SID 10:0 lands in bits 15:5 of TX0SID, EXIDE clear */
    TEST_ASSERT_EQUAL_UINT16(0x123U << 5, C1TX0SID & 0xFFE0U);
    TEST_ASSERT_EQUAL_UINT16(0U, C1TX0SID & (1U << 4));
    TEST_ASSERT_EQUAL_UINT16(0xBBAAU, C1TX0B1);
    TEST_ASSERT_TRUE((C1TX0CON & (1U << 3)) != 0U);   /* TXREQ raised */
}

void test_send_extended_frame_sets_exide(void)
{
    dsp_can_config_t c = cfg();
    (void)dsp_can_init(&c);
    dsp_can_frame_t f;
    memset(&f, 0, sizeof(f));
    f.id = 0x1ABCDEFU; f.extended = true; f.dlc = 8U;
    TEST_ASSERT_EQUAL(DSP_CAN_STATUS_OK, dsp_can_send(&f));
    TEST_ASSERT_TRUE((C1TX0SID & (1U << 4)) != 0U);   /* EXIDE */
    TEST_ASSERT_EQUAL_UINT16(8U, C1TX0DLC & 0xFU);
}

void test_send_refused_when_txreq_pending(void)
{
    dsp_can_config_t c = cfg();
    (void)dsp_can_init(&c);
    C1TX0CON |= (1U << 3);   /* buffer busy */
    dsp_can_frame_t f;
    memset(&f, 0, sizeof(f));
    TEST_ASSERT_EQUAL(DSP_CAN_STATUS_NO_TX_BUFFER, dsp_can_send(&f));
}

void test_receive_roundtrip_standard_frame(void)
{
    /* simulate hardware loopback completion in the mock: fill RX regs as
     * the silicon would after receiving what dsp_can_send transmitted */
    dsp_can_config_t c = cfg();
    (void)dsp_can_init(&c);
    dsp_can_frame_t f;
    memset(&f, 0, sizeof(f));
    f.id = 0x321U; f.extended = false; f.dlc = 2U;
    f.data[0] = 0x11U; f.data[1] = 0x22U;
    (void)dsp_can_send(&f);
    /* hardware moves TX→RX in loopback: mirror the registers */
    C1RX0SID = C1TX0SID; C1RX0EID = C1TX0EID; C1RX0DLC = C1TX0DLC;
    C1RX0B1 = C1TX0B1; C1RX0B2 = C1TX0B2; C1RX0B3 = C1TX0B3; C1RX0B4 = C1TX0B4;
    C1RX0CON |= 1U;   /* RXFUL */
    dsp_can_frame_t out;
    memset(&out, 0, sizeof(out));
    TEST_ASSERT_EQUAL(DSP_CAN_STATUS_OK, dsp_can_receive(&out));
    TEST_ASSERT_EQUAL_UINT32(0x321U, out.id);
    TEST_ASSERT_EQUAL_UINT8(2U, out.dlc);
    TEST_ASSERT_EQUAL_UINT8(0x11U, out.data[0]);
    TEST_ASSERT_EQUAL_UINT8(0x22U, out.data[1]);
    TEST_ASSERT_EQUAL_UINT16(0U, C1RX0CON & 1U);   /* buffer released */
}

void test_receive_no_message(void)
{
    dsp_can_frame_t out;
    TEST_ASSERT_EQUAL(DSP_CAN_STATUS_NO_MESSAGE, dsp_can_receive(&out));
}




/* gcc-mirror entry point — Ceedling generates its own runner and never
 * compiles with UNIT_TEST_HOST_STANDALONE, so no duplicate main(). */
#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dsp_can.c");
    RUN_TEST(test_timing_250k_at_29p4912mhz);
    RUN_TEST(test_timing_segments_within_hardware_limits);
    RUN_TEST(test_timing_impossible_bitrate_rejected);
    RUN_TEST(test_init_loopback_reqop_encoding);
    RUN_TEST(test_init_normal_mode_reqop_zero);
    RUN_TEST(test_send_standard_frame_packing);
    RUN_TEST(test_send_extended_frame_sets_exide);
    RUN_TEST(test_send_refused_when_txreq_pending);
    RUN_TEST(test_receive_roundtrip_standard_frame);
    RUN_TEST(test_receive_no_message);
    return UnityEnd();
}
#endif
