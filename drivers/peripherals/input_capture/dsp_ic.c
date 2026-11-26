/* dsp_ic.c — see dsp_ic.h. ICM encoding: 011 rise, 010 fall, 001 every,
 * 100 div4, 101 div16 — same as PIC32, bits differ: ICTMR is bit 7 here. */
#include <xc.h>

#include "dsp_ic.h"

#define ICCON_ON     (1U << 15)
#define ICCON_ICTMR  (1U << 7)
#define ICCON_ICOV   (1U << 4)
#define ICCON_ICBNE  (1U << 3)

typedef struct { volatile uint16_t *con, *buf; } dsp_ic_regs_t;

static const dsp_ic_regs_t tbl[DSP_IC_COUNT] = {
    { &IC1CON, &IC1BUF }, { &IC2CON, &IC2BUF }, { &IC3CON, &IC3BUF }, { &IC4CON, &IC4BUF },
    { &IC5CON, &IC5BUF }, { &IC6CON, &IC6BUF }, { &IC7CON, &IC7BUF }, { &IC8CON, &IC8BUF },
};

static const dsp_ic_regs_t *regmap(dsp_ic_channel_t ch)
{
    return ((unsigned int)ch >= (unsigned int)DSP_IC_COUNT) ? 0 : &tbl[ch];
}

static uint16_t icm_bits(dsp_ic_edge_t edge)
{
    switch (edge) {
    case DSP_IC_EDGE_RISING: return 3U;
    case DSP_IC_EDGE_FALLING: return 2U;
    case DSP_IC_EDGE_EVERY: return 1U;
    case DSP_IC_EDGE_RISING_DIV4: return 4U;
    default: return 5U;
    }
}

dsp_ic_status_t dsp_ic_init(dsp_ic_channel_t ch, const dsp_ic_config_t *config)
{
    const dsp_ic_regs_t *regs = regmap(ch);
    uint16_t con_bits;
    if (regs == 0) return DSP_IC_STATUS_INVALID_CHANNEL;
    if (config == 0) return DSP_IC_STATUS_INVALID_PARAM;
    *regs->con = 0U;
    con_bits = icm_bits(config->edge);
    if (config->timer == DSP_IC_TIMER2) con_bits |= ICCON_ICTMR;
    *regs->con = con_bits;
    *regs->con |= ICCON_ON;
    return DSP_IC_STATUS_OK;
}

bool dsp_ic_has_data(dsp_ic_channel_t ch)
{
    const dsp_ic_regs_t *regs = regmap(ch);
    return regs != 0 && (*regs->con & ICCON_ICBNE) != 0U;
}

bool dsp_ic_read(dsp_ic_channel_t ch, uint16_t *capture_out)
{
    const dsp_ic_regs_t *regs = regmap(ch);
    if (regs == 0 || capture_out == 0) return false;
    if ((*regs->con & ICCON_ICBNE) == 0U) return false;
    *capture_out = *regs->buf;
    return true;
}

bool dsp_ic_overflowed(dsp_ic_channel_t ch)
{
    const dsp_ic_regs_t *regs = regmap(ch);
    return regs != 0 && (*regs->con & ICCON_ICOV) != 0U;
}
