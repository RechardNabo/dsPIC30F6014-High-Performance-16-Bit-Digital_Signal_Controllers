/*
 * dsp_gpio.h — GPIO driver for dsPIC30F6014.
 * TRISx direction, LATx write, PORTx read — 16-bit ports. The board layer
 * encodes the LED/button map; this driver is the raw silicon primitive.
 */
#ifndef DSP_GPIO_H
#define DSP_GPIO_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    DSP_PORTA = 0, DSP_PORTB, DSP_PORTC, DSP_PORTD,
    DSP_PORTE, DSP_PORTF, DSP_PORTG, DSP_PORT_COUNT
} dsp_gpio_port_t;

typedef enum {
    DSP_GPIO_STATUS_OK = 0,
    DSP_GPIO_STATUS_INVALID_PORT
} dsp_gpio_status_t;

/* mask selects which pins the operation affects — never whole-port
 * collateral damage on shared pins like RD0/RD1 (CAN/LED conflict). */
dsp_gpio_status_t dsp_gpio_set_output(dsp_gpio_port_t port, uint16_t mask);
dsp_gpio_status_t dsp_gpio_set_input(dsp_gpio_port_t port, uint16_t mask);
dsp_gpio_status_t dsp_gpio_write(dsp_gpio_port_t port, uint16_t mask, uint16_t value);
dsp_gpio_status_t dsp_gpio_read(dsp_gpio_port_t port, uint16_t *value_out);
dsp_gpio_status_t dsp_gpio_toggle(dsp_gpio_port_t port, uint16_t mask);

#endif /* DSP_GPIO_H */
