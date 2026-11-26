/* dsp_spi.c — see dsp_spi.h. */
#include <xc.h>

#include "dsp_spi.h"
#include "../../bsp/dsp_board.h"

/* SPI1CON bits */
#define SCON_PPRE_SHIFT  0U   /* bits 1:0 — 11=1:1 10=4:1 01=16:1 00=64:1 */
#define SCON_SPRE_SHIFT  2U   /* bits 4:2 — 111=1:1 … 000=8:1 */
#define SCON_MSTEN   (1U << 5)
#define SCON_CKP     (1U << 6)
#define SCON_CKE     (1U << 8)
#define SCON_SMP     (1U << 9)
#define SCON_MODE16  (1U << 10)

/* SPI1STAT bits */
#define SSTAT_SPIEN   (1U << 15)
#define SSTAT_SPIROV  (1U << 6)
#define SSTAT_SPITBF  (1U << 1)
#define SSTAT_SPIRBF  (1U << 0)

static const uint8_t ppre_vals[4] = { 64U, 16U, 4U, 1U };   /* indexed by PPRE encoding */

uint32_t dsp_spi_closest_clock(uint32_t fcy_hz, uint32_t requested)
{
    uint32_t best = 0U;
    uint32_t best_err = 0xFFFFFFFFUL;
    for (uint8_t p = 0U; p < 4U; p++) {
        for (uint8_t s = 1U; s <= 8U; s++) {
            const uint32_t clk = fcy_hz / ((uint32_t)ppre_vals[p] * s);
            const uint32_t err = (clk > requested) ? clk - requested : requested - clk;
            /* never round UP above requested — overclocking a device is worse */
            if (clk <= requested && err < best_err) {
                best_err = err;
                best = clk;
            }
        }
    }
    return best;
}

static bool prescaler_bits(uint32_t fcy_hz, uint32_t actual, uint8_t *ppre_enc, uint8_t *spre_enc)
{
    for (int p = 3; p >= 0; p--) {
        for (uint8_t s = 1U; s <= 8U; s++) {
            if (fcy_hz / ((uint32_t)ppre_vals[p] * s) == actual) {
                /* PPRE encoding: index inverts the table order */
                /* encoding is identity: 00=64 01=16 10=4 11=1 ? the inverted
             * mapping the first version had would mis-clock every device */
            *ppre_enc = p;
                *spre_enc = (uint8_t)(8U - s);
                return true;
            }
        }
    }
    return false;
}

dsp_spi_status_t dsp_spi_init(const dsp_spi_config_t *config)
{
    uint32_t actual;
    uint8_t ppre, spre;
    uint16_t con = 0U;

    if (!DSP_SPI_PRESENT) return DSP_SPI_STATUS_INVALID_PARAM;
    if (config == 0 || config->clock_hz == 0U || config->fcy_hz == 0U)
        return DSP_SPI_STATUS_INVALID_PARAM;

    actual = dsp_spi_closest_clock(config->fcy_hz, config->clock_hz);
    if (actual == 0U || !prescaler_bits(config->fcy_hz, actual, &ppre, &spre))
        return DSP_SPI_STATUS_INVALID_CLOCK;

    switch (config->mode) {
    case DSP_SPI_MODE_0: con |= SCON_CKE; break;
    case DSP_SPI_MODE_1: break;
    case DSP_SPI_MODE_2: con |= SCON_CKP | SCON_CKE; break;
    default:             con |= SCON_CKP; break;
    }
    con |= SCON_MSTEN | SCON_SMP;
    if (config->width16) con |= SCON_MODE16;
    con |= (uint16_t)ppre << SCON_PPRE_SHIFT;
    con |= (uint16_t)spre << SCON_SPRE_SHIFT;

    SPI1STAT = 0U;
    (void)SPI1BUF;
    SPI1CON = con;
    SPI1STAT = SSTAT_SPIEN;
    return DSP_SPI_STATUS_OK;
}

dsp_spi_status_t dsp_spi_exchange(uint16_t tx, uint16_t *rx_out)
{
    uint32_t spin = DSP_SPI_EXCHANGE_TIMEOUT;
    if ((SPI1STAT & SSTAT_SPIRBF) != 0U) {
        (void)SPI1BUF;
    }
    SPI1BUF = tx;
    while ((SPI1STAT & SSTAT_SPIRBF) == 0U) {
        if (--spin == 0U) return DSP_SPI_STATUS_BUSY;
    }
    if (rx_out != 0) *rx_out = SPI1BUF; else (void)SPI1BUF;
    return DSP_SPI_STATUS_OK;
}

bool dsp_spi_overflowed(void)
{
    return (SPI1STAT & SSTAT_SPIROV) != 0U;
}
