/*
 * dsp_board.h — board facts for the dsPICDEM 1.1 (dsPIC30F6014, 80-pin).
 * Extracted from the board schematics (114402 sheets 1-5). 16-bit silicon:
 * all SFRs are 16 bits wide and there are no atomic CLR/SET shadows —
 * direct RMW is the correct target idiom and the host mock matches it.
 */
#ifndef DSP_BOARD_H
#define DSP_BOARD_H

#include <stdint.h>
#include <stdbool.h>

/* Crystal: 7.3728 MHz primary oscillator (X2 on schematic). With PLLx16
 * and the /4 instruction clock: Fcy = 7.3728e6 * 16 / 4 = 29.4912 MHz.
 * Every baud/timing derivation in the driver library starts here. */
#define DSP_FOSC_HZ   7372800UL
#define DSP_PLL_MULT  16U
#define DSP_FCY_HZ    (DSP_FOSC_HZ * DSP_PLL_MULT / 4U)

/* ---- Human interface ----
 * LEDs: RD0-RD3 active high through 1.2k. BUT RD0/RD1 are shared with
 * C1RX/C1TX — CAN use and LED0/LED1 use are mutually exclusive.
 * Buttons: RA12-RA15, pulled down by 10k, press pulls high. */
#define DSP_LED_MASK        0x000FU   /* PORTD bits 0-3 */
#define DSP_BUTTON_MASK     0xF000U   /* PORTA bits 12-15 */

static inline bool bsp_led_conflicts_can(unsigned int led_index)
{
    return led_index < 2U;   /* LED0/LED1 live on the CAN pins */
}

/* ---- Communications ----
 * UART1: RF2(U1RX)/RF3(U1TX) — jumpered to RS-485 port (MAX485) or RS-232-B.
 * UART2: RF4(U2RX)/RF5(U2TX) — hardwired to RS-232 Port A (MAX232).
 * CAN1: RD0(C1RX)/RD1(C1TX) through MCP2551, 120R termination fitted.
 * SPI1: RG6(SCK1)/RG7(SDI1)/RG8(SDO1) — shared by MCP4922 DAC (CS=RG7? no:
 * CS lines are GPIO: DAC CS on RF1? — see note) and MCP41010 digital pot.
 * NOTE from schematic: both SPI devices share SCK/SDI; their CS lines are
 * discrete GPIOs — multi-device bus management is a required feature. */
#define DSP_UART_PRESENT_MASK   0x3U   /* U1+U2 both routed */
#define DSP_SPI_PRESENT         1
#define DSP_CAN_PRESENT         1
#define DSP_I2C_PRESENT         1      /* silicon yes; no onboard device — HIL skip */
#define DSP_ADC_PRESENT         1
#define DSP_DCI_PRESENT         1      /* Si3000 voice codec attached */

/* Analog sources wired onboard: TC1047A temp sensor, 2.2k potentiometer. */
#define DSP_ADC_TEMP_CHANNEL    0xFFU  /* channel TBD by jumper check — HIL resolves */
#define DSP_ADC_POT_PRESENT     1

static inline bool bsp_uart_present(unsigned int i)
{
    return i < 2U && (DSP_UART_PRESENT_MASK & (1U << i)) != 0U;
}

#endif /* DSP_BOARD_H */
