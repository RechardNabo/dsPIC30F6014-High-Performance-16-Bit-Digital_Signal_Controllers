/* devpal.c — see devpal.h. */
#include "devpal.h"

bool devpal_pin_input(uint8_t pinid)
{
    return dsp_gpio_set_input(DEVPAL_PORT_OF(pinid), DEVPAL_MASK_OF(pinid)) == DSP_GPIO_STATUS_OK;
}

bool devpal_pin_output(uint8_t pinid)
{
    return dsp_gpio_set_output(DEVPAL_PORT_OF(pinid), DEVPAL_MASK_OF(pinid)) == DSP_GPIO_STATUS_OK;
}

void devpal_pin_write(uint8_t pinid, bool high)
{
    dsp_gpio_write(DEVPAL_PORT_OF(pinid), DEVPAL_MASK_OF(pinid), high ? 0xFFFFU : 0U);
}

bool devpal_pin_read(uint8_t pinid)
{
    uint16_t port_value = 0U;
    dsp_gpio_read(DEVPAL_PORT_OF(pinid), &port_value);
    return (port_value & DEVPAL_MASK_OF(pinid)) != 0U;
}
