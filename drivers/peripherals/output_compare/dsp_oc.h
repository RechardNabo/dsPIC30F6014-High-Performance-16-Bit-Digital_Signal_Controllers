/* dsp_oc.h — output compare/PWM driver for dsPIC30F6014 (OC1-OC8). */
#ifndef DSP_OC_H
#define DSP_OC_H

#include <stdint.h>
#include <stdbool.h>

typedef enum { DSP_OC1 = 0, DSP_OC2, DSP_OC3, DSP_OC4, DSP_OC5, DSP_OC6, DSP_OC7, DSP_OC8, DSP_OC_COUNT } dsp_oc_channel_t;
typedef enum { DSP_OC_STATUS_OK = 0, DSP_OC_STATUS_INVALID_CHANNEL, DSP_OC_STATUS_INVALID_PARAM } dsp_oc_status_t;
typedef enum { DSP_OC_MODE_PWM = 0, DSP_OC_MODE_PWM_FAULT, DSP_OC_MODE_SINGLE_PULSE, DSP_OC_MODE_CONTINUOUS_PULSES } dsp_oc_mode_t;
typedef enum { DSP_OC_TIMER2 = 0, DSP_OC_TIMER3 } dsp_oc_timer_t;

typedef struct { dsp_oc_mode_t mode; dsp_oc_timer_t timer; uint16_t initial_compare; } dsp_oc_config_t;

dsp_oc_status_t dsp_oc_init(dsp_oc_channel_t ch, const dsp_oc_config_t *config);
dsp_oc_status_t dsp_oc_set_compare(dsp_oc_channel_t ch, uint16_t value);
dsp_oc_status_t dsp_oc_set_pwm_permille(dsp_oc_channel_t ch, uint32_t permille, uint16_t timer_period);

#endif
