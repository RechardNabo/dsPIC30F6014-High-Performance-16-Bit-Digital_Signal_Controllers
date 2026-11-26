/* Host-test mock for <xc.h> — dsPIC30F6014 SFRs as host memory, 16-bit wide. */
#ifndef XC_H
#define XC_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* GPIO — seven ports */
extern volatile uint16_t TRISA, PORTA, LATA;
extern volatile uint16_t TRISB, PORTB, LATB;
extern volatile uint16_t TRISC, PORTC, LATC;
extern volatile uint16_t TRISD, PORTD, LATD;
extern volatile uint16_t TRISE, PORTE, LATE;
extern volatile uint16_t TRISF, PORTF, LATF;
extern volatile uint16_t TRISG, PORTG, LATG;

/* UART x2 */
extern volatile uint16_t U1MODE, U1STA, U1TXREG, U1RXREG, U1BRG;
extern volatile uint16_t U2MODE, U2STA, U2TXREG, U2RXREG, U2BRG;

void mock_sfr_reset(void);

#ifdef __cplusplus
}
#endif

#endif /* XC_H */
