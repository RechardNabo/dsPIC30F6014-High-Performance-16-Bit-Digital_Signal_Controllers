/* dsp_spi.h — SPI driver for dsPIC30F6014.
 * This silicon has NO baud divisor register — clock is a two-stage
 * prescaler: PPRE (1/4/16/64) × SPRE (1..8). 32 combinations, not every
 * frequency reachable: init picks the closest legal pair and reports the
 * actual clock — silent approximation is how SPI devices get overclocked. */
#ifndef DSP_SPI_H
#define DSP_SPI_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    DSP_SPI_STATUS_OK = 0,
    DSP_SPI_STATUS_INVALID_CLOCK,
    DSP_SPI_STATUS_INVALID_PARAM,
    DSP_SPI_STATUS_BUSY
} dsp_spi_status_t;

typedef enum { DSP_SPI_MODE_0 = 0, DSP_SPI_MODE_1, DSP_SPI_MODE_2, DSP_SPI_MODE_3 } dsp_spi_mode_t;

typedef struct {
    uint32_t       fcy_hz;
    uint32_t       clock_hz;
    dsp_spi_mode_t mode;
    bool           width16;
} dsp_spi_config_t;

#define DSP_SPI_EXCHANGE_TIMEOUT  100000U

dsp_spi_status_t dsp_spi_init(const dsp_spi_config_t *config);
dsp_spi_status_t dsp_spi_exchange(uint16_t tx, uint16_t *rx_out);
bool dsp_spi_overflowed(void);
/* closest legal clock the two-stage prescaler can make — exposed for tests */
uint32_t dsp_spi_closest_clock(uint32_t fcy_hz, uint32_t requested);

#endif
