/* dsp_tim.c — see dsp_tim.h. */
#include <xc.h>

#include "dsp_tim.h"

#define TCON_TON    (1U << 15)
#define TCON_T32    (1U << 3)
#define TCON_TCKPS_SHIFT  4U   /* bits 5:4 — NOT 6:4 like PIC32 */

typedef struct {
    volatile uint16_t *con;
    volatile uint16_t *tmr;
    volatile uint16_t *pr;
    bool type_a;
} dsp_tim_regs_t;

static const dsp_tim_regs_t tbl[DSP_TIM_COUNT] = {
    { &T1CON, &TMR1, &PR1, true  },
    { &T2CON, &TMR2, &PR2, false },
    { &T3CON, &TMR3, &PR3, false },
    { &T4CON, &TMR4, &PR4, false },
    { &T5CON, &TMR5, &PR5, false },
};

static const dsp_tim_regs_t *regmap(dsp_tim_channel_t ch)
{
    return ((unsigned int)ch >= (unsigned int)DSP_TIM_COUNT) ? 0 : &tbl[ch];
}

uint8_t dsp_tim_prescaler_bits(dsp_tim_channel_t ch, uint16_t prescaler)
{
    const dsp_tim_regs_t *regs = regmap(ch);
    if (regs == 0) return 0xFFU;
    /* dsPIC30F reality: TCKPS is a TWO-bit field on both timer types ?
     * 00=1:1 01=1:8 10=1:64 11=1:256. The 8-value table is a PIC32-ism;
     * prescalers 2/4/16/32 do not exist on this silicon. */
    (void)regs;
    switch (prescaler) {
    case 1U: return 0U;
    case 8U: return 1U;
    case 64U: return 2U;
    case 256U: return 3U;
    default: return 0xFFU;
    }
}

static dsp_tim_status_t program(dsp_tim_channel_t ch, const dsp_tim_config_t *config, bool pair32)
{
    const dsp_tim_regs_t *regs = regmap(ch);
    uint8_t tckps;
    uint16_t con_bits;
    if (regs == 0) return DSP_TIM_STATUS_INVALID_CHANNEL;
    if (config == 0 || config->period_counts == 0U
        || config->period_counts > (pair32 ? 0xFFFFFFFFUL : 65536UL))
        return DSP_TIM_STATUS_INVALID_PARAM;
    tckps = dsp_tim_prescaler_bits(ch, config->prescaler);
    if (tckps == 0xFFU) return DSP_TIM_STATUS_UNSUPPORTED_PRESCALER;

    con_bits = (uint16_t)((uint16_t)tckps << TCON_TCKPS_SHIFT);
    if (pair32) con_bits |= TCON_T32;

    *regs->con = 0U;
    *regs->tmr = 0U;
    *regs->pr = (uint16_t)(config->period_counts - 1U);
    *regs->con = con_bits;
    return DSP_TIM_STATUS_OK;
}

dsp_tim_status_t dsp_tim_init(dsp_tim_channel_t ch, const dsp_tim_config_t *config)
{
    return program(ch, config, false);
}

dsp_tim_status_t dsp_tim_init_32bit(dsp_tim_channel_t pair_base, const dsp_tim_config_t *config)
{
    if (pair_base != DSP_TIM2 && pair_base != DSP_TIM4) return DSP_TIM_STATUS_INVALID_CHANNEL;
    return program(pair_base, config, true);
}

dsp_tim_status_t dsp_tim_start(dsp_tim_channel_t ch)
{
    const dsp_tim_regs_t *regs = regmap(ch);
    if (regs == 0) return DSP_TIM_STATUS_INVALID_CHANNEL;
    *regs->con |= TCON_TON;
    return DSP_TIM_STATUS_OK;
}

dsp_tim_status_t dsp_tim_stop(dsp_tim_channel_t ch)
{
    const dsp_tim_regs_t *regs = regmap(ch);
    if (regs == 0) return DSP_TIM_STATUS_INVALID_CHANNEL;
    *regs->con &= ~TCON_TON;
    return DSP_TIM_STATUS_OK;
}

uint32_t dsp_tim_count(dsp_tim_channel_t ch)
{
    const dsp_tim_regs_t *regs = regmap(ch);
    return (regs == 0) ? 0U : *regs->tmr;
}

void dsp_tim_reset_count(dsp_tim_channel_t ch)
{
    const dsp_tim_regs_t *regs = regmap(ch);
    if (regs != 0) *regs->tmr = 0U;
}
