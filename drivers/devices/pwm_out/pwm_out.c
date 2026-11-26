/* pwm_out.c — see pwm_out.h. Frequency fit: OC timers are 16-bit, so
 * low frequencies need prescaler escalation — same lesson as RP2040's
 * 16-bit TOP, different silicon encoding. */
#include "pwm_out.h"
#include "../../peripherals/timer/dsp_tim.h"

static const uint16_t prescalers[4] = { 1U, 8U, 64U, 256U };

uint16_t pwm_out_solve_timer(uint32_t fcy_hz, uint32_t frequency,
                             uint16_t *prescaler_out, uint16_t *period_out)
{
    uint8_t i;
    if (frequency == 0U || prescaler_out == 0 || period_out == 0) return 0U;
    for (i = 0U; i < 4U; i++) {
        /* 64-bit intermediate — the PIC32 overflow lesson applies here too */
        const uint32_t period = (uint32_t)(((uint64_t)fcy_hz + ((uint64_t)frequency * prescalers[i] / 2U))
                                           / ((uint64_t)frequency * prescalers[i]));
        if (period >= 1U && period <= 65536U) {
            *prescaler_out = prescalers[i];
            *period_out = (uint16_t)period;
            return prescalers[i];
        }
    }
    return 0U;
}

static pwm_out_status_t config_timer(dsp_oc_timer_t timer, uint32_t fcy_hz, uint32_t frequency,
                                     uint16_t *period_out)
{
    dsp_tim_config_t tcfg;
    uint16_t prescaler, period;
    if (pwm_out_solve_timer(fcy_hz, frequency, &prescaler, &period) == 0U)
        return PWM_OUT_STATUS_INVALID_CONFIG;
    tcfg.prescaler = prescaler;
    tcfg.period_counts = period;
    if (dsp_tim_init(timer == DSP_OC_TIMER2 ? DSP_TIM2 : DSP_TIM3, &tcfg) != DSP_TIM_STATUS_OK)
        return PWM_OUT_STATUS_INVALID_CONFIG;
    dsp_tim_start(timer == DSP_OC_TIMER2 ? DSP_TIM2 : DSP_TIM3);
    *period_out = period;
    return PWM_OUT_STATUS_OK;
}

pwm_out_status_t pwm_out_init_channel(pwm_out_channel_t *ch, uint8_t oc_channel,
                                      dsp_oc_timer_t timer, uint32_t fcy_hz, uint32_t frequency)
{
    dsp_oc_config_t ocfg;
    uint16_t period;
    if (ch == 0 || oc_channel >= 8U) return PWM_OUT_STATUS_INVALID_CONFIG;
    if (config_timer(timer, fcy_hz, frequency, &period) != PWM_OUT_STATUS_OK)
        return PWM_OUT_STATUS_INVALID_CONFIG;
    ocfg.mode = DSP_OC_MODE_PWM;
    ocfg.timer = timer;
    ocfg.initial_compare = 0U;
    if (dsp_oc_init(oc_channel, &ocfg) != DSP_OC_STATUS_OK) return PWM_OUT_STATUS_INVALID_CONFIG;
    ch->oc_channel = oc_channel;
    ch->timer = timer;
    ch->timer_period = period;
    return PWM_OUT_STATUS_OK;
}

pwm_out_status_t pwm_out_set_permille(const pwm_out_channel_t *ch, uint32_t permille)
{
    if (ch == 0 || permille > 1000U) return PWM_OUT_STATUS_INVALID_PARAM;
    if (dsp_oc_set_pwm_permille(ch->oc_channel, permille, ch->timer_period) != DSP_OC_STATUS_OK)
        return PWM_OUT_STATUS_INVALID_CONFIG;
    return PWM_OUT_STATUS_OK;
}

pwm_out_status_t rgb_led_init(rgb_led_t *dev, uint8_t r_oc, uint8_t g_oc, uint8_t b_oc,
                              uint32_t fcy_hz, uint32_t frequency)
{
    if (dev == 0) return PWM_OUT_STATUS_INVALID_CONFIG;
    /* all three channels share TMR2 — same frequency, independent duty */
    if (pwm_out_init_channel(&dev->r, r_oc, DSP_OC_TIMER2, fcy_hz, frequency) != PWM_OUT_STATUS_OK)
        return PWM_OUT_STATUS_INVALID_CONFIG;
    if (pwm_out_init_channel(&dev->g, g_oc, DSP_OC_TIMER2, fcy_hz, frequency) != PWM_OUT_STATUS_OK)
        return PWM_OUT_STATUS_INVALID_CONFIG;
    if (pwm_out_init_channel(&dev->b, b_oc, DSP_OC_TIMER2, fcy_hz, frequency) != PWM_OUT_STATUS_OK)
        return PWM_OUT_STATUS_INVALID_CONFIG;
    return rgb_led_off(dev);
}

pwm_out_status_t rgb_led_set(rgb_led_t *dev, uint8_t red, uint8_t green, uint8_t blue)
{
    if (dev == 0) return PWM_OUT_STATUS_INVALID_CONFIG;
    pwm_out_set_permille(&dev->r, ((uint32_t)red * 1000UL) / 255UL);
    pwm_out_set_permille(&dev->g, ((uint32_t)green * 1000UL) / 255UL);
    pwm_out_set_permille(&dev->b, ((uint32_t)blue * 1000UL) / 255UL);
    return PWM_OUT_STATUS_OK;
}

pwm_out_status_t rgb_led_off(rgb_led_t *dev)
{
    return rgb_led_set(dev, 0U, 0U, 0U);
}

pwm_out_status_t buzzer_init(buzzer_t *dev, uint8_t oc_channel, dsp_oc_timer_t timer, uint32_t fcy_hz)
{
    pwm_out_channel_t tmp;
    if (dev == 0 || oc_channel >= 8U) return PWM_OUT_STATUS_INVALID_CONFIG;
    /* init at idle 2kHz — silent because duty 0 */
    if (pwm_out_init_channel(&tmp, oc_channel, timer, fcy_hz, 2000UL) != PWM_OUT_STATUS_OK)
        return PWM_OUT_STATUS_INVALID_CONFIG;
    dev->oc_channel = oc_channel;
    dev->timer = timer;
    dev->fcy_hz = fcy_hz;
    dev->sounding = false;
    dsp_oc_set_pwm_permille(oc_channel, 0U, tmp.timer_period);
    return PWM_OUT_STATUS_OK;
}

pwm_out_status_t buzzer_tone(buzzer_t *dev, uint32_t frequency)
{
    uint16_t period;
    if (dev == 0 || frequency == 0U) return PWM_OUT_STATUS_INVALID_PARAM;
    if (config_timer(dev->timer, dev->fcy_hz, frequency, &period) != PWM_OUT_STATUS_OK)
        return PWM_OUT_STATUS_INVALID_PARAM;
    /* 50% duty — maximum volume at the resonant transducer */
    dsp_oc_set_pwm_permille(dev->oc_channel, 500U, period);
    dev->sounding = true;
    return PWM_OUT_STATUS_OK;
}

pwm_out_status_t buzzer_off(buzzer_t *dev)
{
    if (dev == 0) return PWM_OUT_STATUS_INVALID_CONFIG;
    dsp_oc_set_pwm_permille(dev->oc_channel, 0U, 1000U);
    dev->sounding = false;
    return PWM_OUT_STATUS_OK;
}
