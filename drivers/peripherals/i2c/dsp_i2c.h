/* dsp_i2c.h — I2C master driver for dsPIC30F6014 (single I2C instance).
 * BRG formula differs from PIC32: I2CBRG = (FCY/Fscl − FCY/1.111MHz) − 1
 * per family manual — using the PIC32 formula here is the cross-port bug. */
#ifndef DSP_I2C_H
#define DSP_I2C_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    DSP_I2C_STATUS_OK = 0,
    DSP_I2C_STATUS_INVALID_PARAM,
    DSP_I2C_STATUS_INVALID_CLOCK,
    DSP_I2C_STATUS_BUSY,
    DSP_I2C_STATUS_BUS_COLLISION
} dsp_i2c_status_t;

typedef struct { uint32_t fcy_hz; uint32_t clock_hz; } dsp_i2c_config_t;

#define DSP_I2C_TIMEOUT  100000U

dsp_i2c_status_t dsp_i2c_init(const dsp_i2c_config_t *config);
dsp_i2c_status_t dsp_i2c_start(void);
dsp_i2c_status_t dsp_i2c_repeated_start(void);
dsp_i2c_status_t dsp_i2c_stop(void);
dsp_i2c_status_t dsp_i2c_write_byte(uint8_t byte);
dsp_i2c_status_t dsp_i2c_read_byte(uint8_t *byte_out, bool final);
bool dsp_i2c_collided(void);
uint32_t dsp_i2c_divisor(uint32_t fcy_hz, uint32_t clock_hz);

#endif
