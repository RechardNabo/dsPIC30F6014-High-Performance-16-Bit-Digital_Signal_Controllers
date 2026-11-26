/* dsp_can.c — see dsp_can.h.
 * C1CTRL: REQOP bits 10:8 (000 normal, 010 disable, 011 loopback, 101 listen-only).
 * C1CFG1: SJW bits 7:6 (0-based: value−1), BRP bits 5:0 (0-based).
 * C1CFG2: bits 2:0 PS1 (0-based), bits 6:4 PS2 (0-based), bits 10:8 PropSeg (0-based),
 *         bit 15 WAKFIL. */
#include <xc.h>

#include "dsp_can.h"

#define CCTRL_REQOP_SHIFT  8U
#define CCTRL_REQOP_NORMAL    0U
#define CCTRL_REQOP_DISABLE   2U
#define CCTRL_REQOP_LOOPBACK  3U
#define CCTRL_REQOP_LISTEN    5U
#define CCTRL_CANEN    (1U << 15)  /* wait — on dsPIC30F CAN enable is inverse: REQOP!=disable + CANCKS */
#define CCFG2_PS1_SHIFT   0U
#define CCFG2_PS2_SHIFT   4U
#define CCFG2_PROP_SHIFT  8U

/* TX buffer 0 registers */
#define TXREQ_BIT  (1U << 3)   /* C1TX0CON TXREQ */

bool dsp_can_compute_timing(uint32_t fcy_hz, uint32_t bitrate,
                            uint8_t *brp, uint8_t *prop_seg,
                            uint8_t *ps1, uint8_t *ps2)
{
    /* Exact integer timing often does not exist ? 250 kbit on a 7.3728 MHz
     * crystal is the classic case (Fcy/2/bitrate = 58.9824 Tq?BRP products,
     * never integer). CAN tolerates deviation when the sample point is well
     * placed: find the closest legal solution within 1%, reject beyond.
     * Error computed in fixed point: |fcy ? needed| ? 100 / needed. */
    uint32_t best_err_x100 = 101UL;
    uint32_t best_b = 0U, best_tq = 0U;
    for (uint32_t b = 1U; b <= 64U; b++) {
        for (uint32_t tq = 8U; tq <= 25U; tq++) {
            const uint32_t needed = bitrate * 2U * b * tq;   /* fcy this combo implies */
            const uint32_t err = (needed > fcy_hz) ? needed - fcy_hz : fcy_hz - needed;
            const uint32_t err_x100 = (uint32_t)(((uint64_t)err * 100UL) / needed);
            if (err_x100 < best_err_x100) {
                best_err_x100 = err_x100;
                best_b = b;
                best_tq = tq;
            }
        }
    }
    if (best_err_x100 > 1UL) return false;   /* nothing within 1% ? honestly impossible */
    {
        const uint32_t rest = best_tq - 1U;
        const uint32_t ps2v = (rest / 3U >= 2U) ? rest / 3U : 2U;
        const uint32_t ps1v = (rest - ps2v) / 2U;
        const uint32_t prop = rest - ps1v - ps2v;
        if (ps1v < 1U || ps1v > 8U || ps2v < 2U || ps2v > 8U || prop < 1U || prop > 8U) return false;
        *brp = (uint8_t)(best_b - 1U);
        *prop_seg = (uint8_t)(prop - 1U);
        *ps1 = (uint8_t)(ps1v - 1U);
        *ps2 = (uint8_t)(ps2v - 1U);
    }
    return true;
}

dsp_can_status_t dsp_can_init(const dsp_can_config_t *config)
{
    uint8_t brp, prop, ps1, ps2;
    uint16_t reqop;

    if (config == 0 || config->bitrate == 0U || config->fcy_hz == 0U)
        return DSP_CAN_STATUS_INVALID_PARAM;
    if (!dsp_can_compute_timing(config->fcy_hz, config->bitrate, &brp, &prop, &ps1, &ps2))
        return DSP_CAN_STATUS_TIMING_IMPOSSIBLE;

    /* configuration mode first — bit timing registers are locked otherwise */
    C1CTRL = CCTRL_REQOP_DISABLE << CCTRL_REQOP_SHIFT;
    C1CFG1 = (uint16_t)brp;   /* SJW=1 → bits 7:6 stay 0 */
    C1CFG2 = ((uint16_t)prop << CCFG2_PROP_SHIFT)
           | ((uint16_t)ps2 << CCFG2_PS2_SHIFT)
           | ((uint16_t)ps1 << CCFG2_PS1_SHIFT);

    switch (config->mode) {
    case DSP_CAN_MODE_LOOPBACK:    reqop = CCTRL_REQOP_LOOPBACK; break;
    case DSP_CAN_MODE_LISTEN_ONLY: reqop = CCTRL_REQOP_LISTEN; break;
    case DSP_CAN_MODE_DISABLED:    reqop = CCTRL_REQOP_DISABLE; break;
    default:                       reqop = CCTRL_REQOP_NORMAL; break;
    }
    C1CTRL = (C1CTRL & ~(0x7U << CCTRL_REQOP_SHIFT)) | (reqop << CCTRL_REQOP_SHIFT);
    return DSP_CAN_STATUS_OK;
}

dsp_can_status_t dsp_can_send(const dsp_can_frame_t *frame)
{
    uint16_t sid_word;
    uint16_t eid_hi = 0U, eid_lo = 0U;

    if (frame == 0 || frame->dlc > 8U) return DSP_CAN_STATUS_INVALID_PARAM;
    if ((C1TX0CON & TXREQ_BIT) != 0U) return DSP_CAN_STATUS_NO_TX_BUFFER;

    /* pack identifier per dsPIC30F layout: SID bits 10:0 in TXxSID 15:5,
     * extended: EXIDE bit 4, EID 17:0 split across TXxEID/TXxDLC high bits */
    if (frame->extended) {
        sid_word = (uint16_t)(((frame->id >> 18U) & 0x7FFU) << 5U) | (1U << 4);
        eid_hi = (uint16_t)((frame->id >> 6U) & 0xFFFU);
        eid_lo = (uint16_t)((frame->id & 0x3FU) << 10U);
    } else {
        sid_word = (uint16_t)((frame->id & 0x7FFU) << 5U);
    }
    C1TX0SID = sid_word;
    C1TX0EID = eid_hi;
    C1TX0DLC = eid_lo | (uint16_t)frame->dlc;
    C1TX0B1 = (uint16_t)frame->data[0] | ((uint16_t)frame->data[1] << 8U);
    C1TX0B2 = (uint16_t)frame->data[2] | ((uint16_t)frame->data[3] << 8U);
    C1TX0B3 = (uint16_t)frame->data[4] | ((uint16_t)frame->data[5] << 8U);
    C1TX0B4 = (uint16_t)frame->data[6] | ((uint16_t)frame->data[7] << 8U);
    C1TX0CON |= TXREQ_BIT;
    return DSP_CAN_STATUS_OK;
}

dsp_can_status_t dsp_can_receive(dsp_can_frame_t *frame_out)
{
    if (frame_out == 0) return DSP_CAN_STATUS_INVALID_PARAM;
    if ((C1RX0CON & 1U) == 0U) return DSP_CAN_STATUS_NO_MESSAGE;   /* RXFUL bit 0 */

    {
        const uint16_t sid = C1RX0SID;
        frame_out->extended = (sid & (1U << 4)) != 0U;
        if (frame_out->extended) {
            frame_out->id = (((uint32_t)(sid >> 5U) & 0x7FFU) << 18U)
                          | ((uint32_t)(C1RX0EID & 0xFFFU) << 6U)
                          | ((uint32_t)(C1RX0DLC >> 10U) & 0x3FU);
        } else {
            frame_out->id = (uint32_t)((sid >> 5U) & 0x7FFU);
        }
        frame_out->dlc = (uint8_t)(C1RX0DLC & 0xFU);
        frame_out->data[0] = (uint8_t)(C1RX0B1 & 0xFFU);
        frame_out->data[1] = (uint8_t)(C1RX0B1 >> 8U);
        frame_out->data[2] = (uint8_t)(C1RX0B2 & 0xFFU);
        frame_out->data[3] = (uint8_t)(C1RX0B2 >> 8U);
        frame_out->data[4] = (uint8_t)(C1RX0B3 & 0xFFU);
        frame_out->data[5] = (uint8_t)(C1RX0B3 >> 8U);
        frame_out->data[6] = (uint8_t)(C1RX0B4 & 0xFFU);
        frame_out->data[7] = (uint8_t)(C1RX0B4 >> 8U);
    }
    C1RX0CON &= ~1U;   /* release the buffer */
    return DSP_CAN_STATUS_OK;
}
