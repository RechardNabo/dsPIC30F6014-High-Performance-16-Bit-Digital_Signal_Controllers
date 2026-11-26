/*
 * dsp_uart.h — register-level UART driver for dsPIC30F6014.
 * 16-bit silicon: registers are 16 bits, no atomic shadows.
 * Baud: UxBRG = FCY/(16·baud) − 1 (BRGH=0) or FCY/(4·baud) − 1 (BRGH=1).
 */
#ifndef DSP_UART_H
#define DSP_UART_H

#include <stdint.h>
#include <stdbool.h>

typedef enum { DSP_UART1 = 0, DSP_UART2, DSP_UART_CHANNEL_COUNT } dsp_uart_channel_t;

typedef enum {
    DSP_UART_STATUS_OK = 0,
    DSP_UART_STATUS_INVALID_CHANNEL,
    DSP_UART_STATUS_NOT_PRESENT,
    DSP_UART_STATUS_INVALID_BAUD,
    DSP_UART_STATUS_INVALID_PARAM
} dsp_uart_status_t;

typedef struct {
    uint32_t fcy_hz;
    uint32_t baud;
    bool     high_speed;   /* BRGH=1 */
    bool     flow_control; /* UxMODE UEN bits — RTS/CTS (Port B hardware) */
} dsp_uart_config_t;

#define DSP_UART_BAUD_ERR_LIMIT_PCT  2

#define DSP_UART_ERR_OERR  0x01U
#define DSP_UART_ERR_FERR  0x02U
#define DSP_UART_ERR_PERR  0x04U

dsp_uart_status_t dsp_uart_init(dsp_uart_channel_t channel, const dsp_uart_config_t *config);
bool dsp_uart_write_byte(dsp_uart_channel_t channel, uint8_t byte);
bool dsp_uart_read_byte(dsp_uart_channel_t channel, uint8_t *byte_out);
uint8_t dsp_uart_errors(dsp_uart_channel_t channel);
void dsp_uart_clear_errors(dsp_uart_channel_t channel);
uint32_t dsp_uart_actual_baud(const dsp_uart_config_t *config);

#endif /* DSP_UART_H */
