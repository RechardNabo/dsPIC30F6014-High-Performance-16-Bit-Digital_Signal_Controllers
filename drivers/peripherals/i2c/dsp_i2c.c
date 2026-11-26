/* dsp_i2c.c — see dsp_i2c.h. */
#include <xc.h>

#include "dsp_i2c.h"

#define ICON_I2CEN   (1U << 15)
#define ICON_ACKDT   (1U << 5)
#define ICON_ACKEN   (1U << 4)
#define ICON_RCEN    (1U << 3)
#define ICON_PEN     (1U << 2)
#define ICON_RSEN    (1U << 1)
#define ICON_SEN     (1U << 0)

#define ISTAT_BCL    (1U << 10)
#define ISTAT_IWCOL  (1U << 7)
#define ISTAT_RBF    (1U << 1)
#define ISTAT_TBF    (1U << 0)

uint32_t dsp_i2c_divisor(uint32_t fcy_hz, uint32_t clock_hz)
{
    /* (FCY/Fscl − FCY/1111111) − 1 — family manual formula, NOT the PIC32 one.
     * Integer math in 64-bit where products can overflow. */
    return (fcy_hz / clock_hz) - (fcy_hz / 1111111UL) - 1UL;
}

dsp_i2c_status_t dsp_i2c_init(const dsp_i2c_config_t *config)
{
    uint32_t d;
    if (config == 0 || config->clock_hz == 0U || config->fcy_hz == 0U)
        return DSP_I2C_STATUS_INVALID_PARAM;
    d = dsp_i2c_divisor(config->fcy_hz, config->clock_hz);
    if (d > 65535UL) return DSP_I2C_STATUS_INVALID_CLOCK;
    I2CCON = 0U;
    I2CBRG = (uint16_t)d;
    I2CCON |= ICON_I2CEN;
    return DSP_I2C_STATUS_OK;
}

dsp_i2c_status_t dsp_i2c_start(void)
{
    if ((I2CSTAT & ISTAT_BCL) != 0U) return DSP_I2C_STATUS_BUS_COLLISION;
    I2CCON |= ICON_SEN;
    return DSP_I2C_STATUS_OK;
}

dsp_i2c_status_t dsp_i2c_repeated_start(void)
{
    I2CCON |= ICON_RSEN;
    return DSP_I2C_STATUS_OK;
}

dsp_i2c_status_t dsp_i2c_stop(void)
{
    I2CCON |= ICON_PEN;
    return DSP_I2C_STATUS_OK;
}

dsp_i2c_status_t dsp_i2c_write_byte(uint8_t byte)
{
    if ((I2CSTAT & ISTAT_TBF) != 0U) return DSP_I2C_STATUS_BUSY;
    I2CTRN = byte;
    return DSP_I2C_STATUS_OK;
}

dsp_i2c_status_t dsp_i2c_read_byte(uint8_t *byte_out, bool final)
{
    uint32_t spin;
    if (byte_out == 0) return DSP_I2C_STATUS_INVALID_PARAM;
    I2CCON |= ICON_RCEN;
    spin = DSP_I2C_TIMEOUT;
    while ((I2CSTAT & ISTAT_RBF) == 0U) {
        if (--spin == 0U) return DSP_I2C_STATUS_BUSY;
    }
    *byte_out = (uint8_t)(I2CRCV & 0xFFU);
    if (final) I2CCON |= ICON_ACKDT; else I2CCON &= ~ICON_ACKDT;
    I2CCON |= ICON_ACKEN;
    return DSP_I2C_STATUS_OK;
}

bool dsp_i2c_collided(void)
{
    return (I2CSTAT & (ISTAT_BCL | ISTAT_IWCOL)) != 0U;
}
