/* dsp_tim.h — timer driver for dsPIC30F6014. Same Type A/B split as PIC32
 * (TMR1 async/prescaler 1/8/64/256, TMR2-5 with 1..256, pairable T32) but
 * TCKPS sits in bits 5:4 here, not 6:4 — cross-family assumptions die here. */
#ifndef DSP_TIM_H
#define DSP_TIM_H

#include <stdint.h>
#include <stdbool.h>

typedef enum { DSP_TIM1 = 0, DSP_TIM2, DSP_TIM3, DSP_TIM4, DSP_TIM5, DSP_TIM_COUNT } dsp_tim_channel_t;

typedef enum {
    DSP_TIM_STATUS_OK = 0,
    DSP_TIM_STATUS_INVALID_CHANNEL,
    DSP_TIM_STATUS_INVALID_PARAM,
    DSP_TIM_STATUS_UNSUPPORTED_PRESCALER
} dsp_tim_status_t;

typedef struct {
    uint16_t prescaler;
    uint32_t period_counts;   /* PRx + 1 */
} dsp_tim_config_t;

dsp_tim_status_t dsp_tim_init(dsp_tim_channel_t ch, const dsp_tim_config_t *config);
dsp_tim_status_t dsp_tim_start(dsp_tim_channel_t ch);
dsp_tim_status_t dsp_tim_stop(dsp_tim_channel_t ch);
uint32_t dsp_tim_count(dsp_tim_channel_t ch);
void dsp_tim_reset_count(dsp_tim_channel_t ch);
dsp_tim_status_t dsp_tim_init_32bit(dsp_tim_channel_t pair_base, const dsp_tim_config_t *config);
uint8_t dsp_tim_prescaler_bits(dsp_tim_channel_t ch, uint16_t prescaler);

#endif
