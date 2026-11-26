/* pwm_out.h — PWM-output device class for RGB LED + passive buzzer, dsPIC.
 * Built on Output Compare: frequency lives in the shared timer (TMR2 or
 * TMR3), duty in each channel's OCxRS. RGB shares one timer (same frequency,
 * independent duty); the buzzer gets the other timer so retuning pitch
 * never disturbs the LED color. */
#ifndef PWM_OUT_H
#define PWM_OUT_H

#include <stdint.h>
#include <stdbool.h>
#include "../../peripherals/output_compare/dsp_oc.h"

typedef enum {
    PWM_OUT_STATUS_OK = 0,
    PWM_OUT_STATUS_INVALID_CONFIG,
    PWM_OUT_STATUS_INVALID_PARAM
} pwm_out_status_t;

typedef struct {
    uint8_t oc_channel;     /* 0-7 */
    dsp_oc_timer_t timer;   /* which shared timebase */
    uint16_t timer_period;  /* resolved PRx+1 — duty math needs it */
} pwm_out_channel_t;

typedef struct {
    pwm_out_channel_t r, g, b;
} rgb_led_t;

typedef struct {
    uint8_t oc_channel;
    dsp_oc_timer_t timer;
    uint32_t fcy_hz;
    bool sounding;
} buzzer_t;

pwm_out_status_t pwm_out_init_channel(pwm_out_channel_t *ch, uint8_t oc_channel,
                                      dsp_oc_timer_t timer, uint32_t fcy_hz, uint32_t frequency);
pwm_out_status_t pwm_out_set_permille(const pwm_out_channel_t *ch, uint32_t permille);

pwm_out_status_t rgb_led_init(rgb_led_t *dev, uint8_t r_oc, uint8_t g_oc, uint8_t b_oc,
                              uint32_t fcy_hz, uint32_t frequency);
pwm_out_status_t rgb_led_set(rgb_led_t *dev, uint8_t red, uint8_t green, uint8_t blue);
pwm_out_status_t rgb_led_off(rgb_led_t *dev);

pwm_out_status_t buzzer_init(buzzer_t *dev, uint8_t oc_channel, dsp_oc_timer_t timer, uint32_t fcy_hz);
pwm_out_status_t buzzer_tone(buzzer_t *dev, uint32_t frequency);
pwm_out_status_t buzzer_off(buzzer_t *dev);

/* exposed for tests: prescaler+period solver. Returns prescaler or 0 if impossible. */
uint16_t pwm_out_solve_timer(uint32_t fcy_hz, uint32_t frequency,
                             uint16_t *prescaler_out, uint16_t *period_out);

#endif
