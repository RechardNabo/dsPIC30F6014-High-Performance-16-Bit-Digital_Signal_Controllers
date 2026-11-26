/* dsp_adc.h — 12-bit ADC driver for dsPIC30F6014.
 * dsPIC trap the driver absorbs: pins default to ANALOG at reset — ADPCFG
 * must explicitly configure digital vs analog or GPIO reads return zero.
 * Tad = Tcy·(ADCS+1)/2; minimum Tad for 12-bit is 154ns on this silicon —
 * enforced, not assumed. */
#ifndef DSP_ADC_H
#define DSP_ADC_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    DSP_ADC_STATUS_OK = 0,
    DSP_ADC_STATUS_INVALID_PARAM,
    DSP_ADC_STATUS_INVALID_CHANNEL,
    DSP_ADC_STATUS_BUSY
} dsp_adc_status_t;

typedef struct {
    uint32_t fcy_hz;
    uint8_t  sample_cycles;   /* SAMC, 1-31 Tad */
} dsp_adc_config_t;

#define DSP_ADC_TAD_MIN_NS  154UL
#define DSP_ADC_TIMEOUT     100000U

dsp_adc_status_t dsp_adc_init(const dsp_adc_config_t *config);
dsp_adc_status_t dsp_adc_read_input(uint8_t input, uint16_t *result_out);
uint8_t dsp_adc_adcs_value(uint32_t fcy_hz);

#endif
