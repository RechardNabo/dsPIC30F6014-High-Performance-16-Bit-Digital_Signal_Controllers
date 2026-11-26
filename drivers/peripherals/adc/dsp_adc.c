/* dsp_adc.c — see dsp_adc.h. */
#include <xc.h>

#include "dsp_adc.h"
#include "../../bsp/dsp_board.h"

/* ADCON1 bits */
#define AC1_ADON   (1U << 15)
#define AC1_ASAM   (1U << 2)
#define AC1_SAMP   (1U << 1)
#define AC1_DONE   (1U << 0)
/* ADCON3: SAMC bits 12:8, ADCS bits 5:0 */
#define AC3_SAMC_SHIFT  8U
/* ADCHS: CH0SA bits 7:4 for dsPIC positive input mux A select */
#define ACHS_CH0SA_SHIFT  4U

uint8_t dsp_adc_adcs_value(uint32_t fcy_hz)
{
    /* Tad = Tcy·(ADCS+1)/2 ≥ 154ns → ADCS+1 ≥ 2·154ns·fcy/1e9.
     * 64-bit intermediate — same overflow class as the PIC32 suite caught. */
    const uint64_t num = ((uint64_t)fcy_hz * 2UL * DSP_ADC_TAD_MIN_NS + 999999999UL) / 1000000000UL;
    const uint32_t adcs1 = (uint32_t)num;
    return (uint8_t)(adcs1 > 0U ? adcs1 - 1U : 0U);
}

dsp_adc_status_t dsp_adc_init(const dsp_adc_config_t *config)
{
    if (!DSP_ADC_PRESENT) return DSP_ADC_STATUS_INVALID_PARAM;
    if (config == 0 || config->fcy_hz == 0U || config->sample_cycles > 31U)
        return DSP_ADC_STATUS_INVALID_PARAM;

    ADCON1 = 0U;
    ADCON2 = 0U;     /* AVdd/AVss reference, MUX A, no scan */
    ADCON3 = ((uint16_t)config->sample_cycles << AC3_SAMC_SHIFT)
           | (uint16_t)dsp_adc_adcs_value(config->fcy_hz);
    ADPCFG = 0xFFFFU;   /* all digital by default — inputs configured per-read */
    ADCSSL = 0U;
    ADCON1 |= AC1_ADON;
    return DSP_ADC_STATUS_OK;
}

dsp_adc_status_t dsp_adc_read_input(uint8_t input, uint16_t *result_out)
{
    uint32_t spin;
    if (input >= 16U || result_out == 0) return DSP_ADC_STATUS_INVALID_CHANNEL;

    /* mark the pin analog in ADPCFG, select on MUX A, sample, convert */
    ADPCFG &= ~(1U << input);
    ADCHS = (uint16_t)input << ACHS_CH0SA_SHIFT;
    ADCON1 |= AC1_SAMP;
    for (spin = 0; spin < 16U; spin++) {
        __asm__ volatile ("nop");
    }
    ADCON1 &= ~AC1_SAMP;

    spin = DSP_ADC_TIMEOUT;
    while ((ADCON1 & AC1_DONE) == 0U) {
        if (--spin == 0U) return DSP_ADC_STATUS_BUSY;
    }
    *result_out = ADCBUF0 & 0x0FFFU;
    return DSP_ADC_STATUS_OK;
}
