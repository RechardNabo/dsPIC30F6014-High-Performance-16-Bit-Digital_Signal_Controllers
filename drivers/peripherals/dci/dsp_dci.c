/* dsp_dci.c — see dsp_dci.h.
 * DCICON1: DCIEN bit15, COFSD bit8 (frame sync direction), CSCKD bit9.
 * DCICON2: WS bits 3:0 (word length−1), COFSG bits 7:4 (frame clocks−1).
 * DCICON3: buffer control. TXBUF0/RXBUF0 data registers. */
#include <xc.h>

#include "dsp_dci.h"

#define DC1_DCIEN   (1U << 15)
#define DC1_COFSD   (1U << 8)   /* 0 = output frame sync (codec master typical) */
#define DC1_CSCKD   (1U << 9)
#define DC2_WS_SHIFT   0U
#define DC2_COFSG_SHIFT  4U
#define DC3_BCG_SHIFT  0U

/* TXSTAT/RXSTAT bit positions for buffer occupancy */
#define DCI_TXMPTY  (1U << 0)
#define DCI_RXFULL  (1U << 0)

dsp_dci_status_t dsp_dci_init(const dsp_dci_config_t *config)
{
    uint16_t con2;

    if (config == 0 || config->data_words == 0U
        || config->word_length < 4U || config->word_length > 16U
        || config->frame_clocks == 0U || config->frame_clocks > 16U)
        return DSP_DCI_STATUS_INVALID_PARAM;
    /* frame-sync period must carry one word ? in I2S the sync toggles
     * per channel, so the period is one word wide, not the full payload */
    if ((uint16_t)config->frame_clocks < (uint16_t)config->word_length)
        return DSP_DCI_STATUS_INVALID_PARAM;

    DCICON1 = 0U;
    con2 = (uint16_t)((config->word_length - 1U) << DC2_WS_SHIFT)
         | (uint16_t)((config->frame_clocks - 1U) << DC2_COFSG_SHIFT);
    DCICON2 = con2;
    DCICON3 = 0U;
    DCICON1 = DC1_DCIEN;   /* codec supplies clock+sync: CSCKD/COFSD stay input */
    return DSP_DCI_STATUS_OK;
}

dsp_dci_status_t dsp_dci_write_sample(uint16_t sample)
{
    TXBUF0 = sample;
    return DSP_DCI_STATUS_OK;
}

bool dsp_dci_read_sample(uint16_t *sample_out)
{
    if (sample_out == 0) return false;
    if ((RXSTAT0 & DCI_RXFULL) == 0U) return false;
    *sample_out = RXBUF0;
    return true;
}
