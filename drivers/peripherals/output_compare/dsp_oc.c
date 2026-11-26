/* dsp_oc.c — see dsp_oc.h. Same OCxR+OCxRS startup-write rule as PIC32. */
#include <xc.h>

#include "dsp_oc.h"

#define OCCON_ON      (1U << 15)
#define OCCON_OCTSEL  (1U << 3)

typedef struct { volatile uint16_t *con, *r, *rs; } dsp_oc_regs_t;

static const dsp_oc_regs_t tbl[DSP_OC_COUNT] = {
    { &OC1CON, &OC1R, &OC1RS }, { &OC2CON, &OC2R, &OC2RS }, { &OC3CON, &OC3R, &OC3RS },
    { &OC4CON, &OC4R, &OC4RS }, { &OC5CON, &OC5R, &OC5RS }, { &OC6CON, &OC6R, &OC6RS },
    { &OC7CON, &OC7R, &OC7RS }, { &OC8CON, &OC8R, &OC8RS },
};

static const dsp_oc_regs_t *regmap(dsp_oc_channel_t ch)
{
    return ((unsigned int)ch >= (unsigned int)DSP_OC_COUNT) ? 0 : &tbl[ch];
}

static uint16_t ocm_bits(dsp_oc_mode_t mode)
{
    switch (mode) {
    case DSP_OC_MODE_PWM: return 6U;
    case DSP_OC_MODE_PWM_FAULT: return 7U;
    case DSP_OC_MODE_SINGLE_PULSE: return 4U;
    default: return 3U;
    }
}

dsp_oc_status_t dsp_oc_init(dsp_oc_channel_t ch, const dsp_oc_config_t *config)
{
    const dsp_oc_regs_t *regs = regmap(ch);
    uint16_t con_bits;
    if (regs == 0) return DSP_OC_STATUS_INVALID_CHANNEL;
    if (config == 0) return DSP_OC_STATUS_INVALID_PARAM;
    *regs->con = 0U;
    *regs->r = config->initial_compare;
    *regs->rs = config->initial_compare;
    con_bits = ocm_bits(config->mode);
    if (config->timer == DSP_OC_TIMER3) con_bits |= OCCON_OCTSEL;
    *regs->con = con_bits;
    *regs->con |= OCCON_ON;
    return DSP_OC_STATUS_OK;
}

dsp_oc_status_t dsp_oc_set_compare(dsp_oc_channel_t ch, uint16_t value)
{
    const dsp_oc_regs_t *regs = regmap(ch);
    if (regs == 0) return DSP_OC_STATUS_INVALID_CHANNEL;
    *regs->rs = value;
    return DSP_OC_STATUS_OK;
}

dsp_oc_status_t dsp_oc_set_pwm_permille(dsp_oc_channel_t ch, uint32_t permille, uint16_t timer_period)
{
    const dsp_oc_regs_t *regs = regmap(ch);
    if (regs == 0) return DSP_OC_STATUS_INVALID_CHANNEL;
    if (permille > 1000U || timer_period == 0U) return DSP_OC_STATUS_INVALID_PARAM;
    *regs->rs = (uint16_t)((permille * timer_period) / 1000U);
    return DSP_OC_STATUS_OK;
}
