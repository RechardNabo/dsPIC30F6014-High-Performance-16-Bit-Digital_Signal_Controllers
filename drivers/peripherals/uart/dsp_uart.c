/* dsp_uart.c — see dsp_uart.h for the contract. */
#include <xc.h>

#include "dsp_uart.h"
#include "../../bsp/dsp_board.h"

/* UxMODE bits (16-bit registers on this silicon) */
#define UMODE_UARTEN  (1U << 15)
#define UMODE_UEN1    (1U << 11)   /* UEN1:0=01 enables RTS/CTS pins */
#define UMODE_BRGH    (1U << 3)
#define UMODE_PDSEL_8N  (0U << 1)
#define UMODE_STSEL   (1U << 0)

/* UxSTA bits */
#define USTA_URXEN  0U           /* RX is enabled by UARTEN on this family */
#define USTA_UTXEN  (1U << 10)
#define USTA_UTXBF  (1U << 9)
#define USTA_PERR   (1U << 3)
#define USTA_FERR   (1U << 2)
#define USTA_OERR   (1U << 1)
#define USTA_URXDA  (1U << 0)

#define UBRG_MAX  65535UL

typedef struct {
    volatile uint16_t *mode;
    volatile uint16_t *sta;
    volatile uint16_t *txreg;
    volatile uint16_t *rxreg;
    volatile uint16_t *brg;
} dsp_uart_regs_t;

static const dsp_uart_regs_t regs_tbl[DSP_UART_CHANNEL_COUNT] = {
    { &U1MODE, &U1STA, &U1TXREG, &U1RXREG, &U1BRG },
    { &U2MODE, &U2STA, &U2TXREG, &U2RXREG, &U2BRG },
};

static const dsp_uart_regs_t *regmap(dsp_uart_channel_t ch)
{
    return ((unsigned int)ch >= (unsigned int)DSP_UART_CHANNEL_COUNT) ? 0 : &regs_tbl[ch];
}

static uint32_t divisor(uint32_t fcy, uint32_t baud, bool hs)
{
    const uint32_t quantum = (hs ? 4UL : 16UL) * baud;
    return (fcy + quantum / 2U) / quantum - 1UL;
}

uint32_t dsp_uart_actual_baud(const dsp_uart_config_t *config)
{
    const uint32_t factor = config->high_speed ? 4UL : 16UL;
    const uint32_t d = divisor(config->fcy_hz, config->baud, config->high_speed);
    return config->fcy_hz / (factor * (d + 1UL));
}

dsp_uart_status_t dsp_uart_init(dsp_uart_channel_t ch, const dsp_uart_config_t *config)
{
    const dsp_uart_regs_t *regs = regmap(ch);
    uint32_t d;
    uint16_t mode_bits;
    uint32_t actual, delta;

    if (regs == 0) return DSP_UART_STATUS_INVALID_CHANNEL;
    if (config == 0 || config->baud == 0U || config->fcy_hz == 0U)
        return DSP_UART_STATUS_INVALID_PARAM;
    if (!bsp_uart_present((unsigned int)ch)) return DSP_UART_STATUS_NOT_PRESENT;

    d = divisor(config->fcy_hz, config->baud, config->high_speed);
    if (d > UBRG_MAX) return DSP_UART_STATUS_INVALID_BAUD;
    actual = config->fcy_hz / ((config->high_speed ? 4UL : 16UL) * (d + 1UL));
    delta = (actual > config->baud) ? actual - config->baud : config->baud - actual;
    if ((delta * 100U) / config->baud > DSP_UART_BAUD_ERR_LIMIT_PCT)
        return DSP_UART_STATUS_INVALID_BAUD;

    /* Module off, divisor, frame format, TX enable, then UARTEN last. */
    *regs->mode = 0U;
    *regs->sta = 0U;
    *regs->brg = (uint16_t)d;

    mode_bits = UMODE_PDSEL_8N;
    if (config->high_speed)   mode_bits |= UMODE_BRGH;
    if (config->flow_control) mode_bits |= UMODE_UEN1;
    *regs->mode = mode_bits;
    *regs->sta = USTA_UTXEN;
    *regs->mode |= UMODE_UARTEN;
    return DSP_UART_STATUS_OK;
}

bool dsp_uart_write_byte(dsp_uart_channel_t ch, uint8_t byte)
{
    const dsp_uart_regs_t *regs = regmap(ch);
    if (regs == 0) return false;
    if ((*regs->sta & USTA_UTXBF) != 0U) return false;
    *regs->txreg = byte;
    return true;
}

bool dsp_uart_read_byte(dsp_uart_channel_t ch, uint8_t *byte_out)
{
    const dsp_uart_regs_t *regs = regmap(ch);
    if (regs == 0 || byte_out == 0) return false;
    if ((*regs->sta & USTA_URXDA) == 0U) return false;
    *byte_out = (uint8_t)(*regs->rxreg & 0xFFU);
    return true;
}

uint8_t dsp_uart_errors(dsp_uart_channel_t ch)
{
    const dsp_uart_regs_t *regs = regmap(ch);
    uint8_t e = 0U;
    uint16_t sta;
    if (regs == 0) return 0U;
    sta = *regs->sta;
    if ((sta & USTA_OERR) != 0U) e |= DSP_UART_ERR_OERR;
    if ((sta & USTA_FERR) != 0U) e |= DSP_UART_ERR_FERR;
    if ((sta & USTA_PERR) != 0U) e |= DSP_UART_ERR_PERR;
    return e;
}

void dsp_uart_clear_errors(dsp_uart_channel_t ch)
{
    const dsp_uart_regs_t *regs = regmap(ch);
    if (regs == 0) return;
    *regs->sta &= ~USTA_OERR;   /* no shadow registers on 16-bit silicon */
}
