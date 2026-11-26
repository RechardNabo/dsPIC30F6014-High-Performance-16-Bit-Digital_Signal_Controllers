/* dsp_gpio.c — see dsp_gpio.h for the contract.
 * dsPIC30F6014 GPIO: writing PORTx writes the latch on this family —
 * LATx exists and is the correct write target; PORTx reads pins. */
#include <xc.h>

#include "dsp_gpio.h"

typedef struct {
    volatile uint16_t *tris;
    volatile uint16_t *port;
    volatile uint16_t *lat;
} dsp_gpio_regs_t;

static const dsp_gpio_regs_t regs_tbl[DSP_PORT_COUNT] = {
    { &TRISA, &PORTA, &LATA },
    { &TRISB, &PORTB, &LATB },
    { &TRISC, &PORTC, &LATC },
    { &TRISD, &PORTD, &LATD },
    { &TRISE, &PORTE, &LATE },
    { &TRISF, &PORTF, &LATF },
    { &TRISG, &PORTG, &LATG },
};

static const dsp_gpio_regs_t *regmap(dsp_gpio_port_t port)
{
    return ((unsigned int)port >= (unsigned int)DSP_PORT_COUNT) ? 0 : &regs_tbl[port];
}

dsp_gpio_status_t dsp_gpio_set_output(dsp_gpio_port_t port, uint16_t mask)
{
    const dsp_gpio_regs_t *regs = regmap(port);
    if (regs == 0) return DSP_GPIO_STATUS_INVALID_PORT;
    *regs->tris &= ~mask;
    return DSP_GPIO_STATUS_OK;
}

dsp_gpio_status_t dsp_gpio_set_input(dsp_gpio_port_t port, uint16_t mask)
{
    const dsp_gpio_regs_t *regs = regmap(port);
    if (regs == 0) return DSP_GPIO_STATUS_INVALID_PORT;
    *regs->tris |= mask;
    return DSP_GPIO_STATUS_OK;
}

dsp_gpio_status_t dsp_gpio_write(dsp_gpio_port_t port, uint16_t mask, uint16_t value)
{
    const dsp_gpio_regs_t *regs = regmap(port);
    if (regs == 0) return DSP_GPIO_STATUS_INVALID_PORT;
    *regs->lat = (*regs->lat & ~mask) | (value & mask);
    return DSP_GPIO_STATUS_OK;
}

dsp_gpio_status_t dsp_gpio_read(dsp_gpio_port_t port, uint16_t *value_out)
{
    const dsp_gpio_regs_t *regs = regmap(port);
    if (regs == 0 || value_out == 0) return DSP_GPIO_STATUS_INVALID_PORT;
    *value_out = *regs->port;
    return DSP_GPIO_STATUS_OK;
}

dsp_gpio_status_t dsp_gpio_toggle(dsp_gpio_port_t port, uint16_t mask)
{
    const dsp_gpio_regs_t *regs = regmap(port);
    if (regs == 0) return DSP_GPIO_STATUS_INVALID_PORT;
    *regs->lat ^= mask;
    return DSP_GPIO_STATUS_OK;
}
