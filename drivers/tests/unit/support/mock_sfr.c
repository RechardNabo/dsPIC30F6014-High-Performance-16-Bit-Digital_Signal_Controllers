/* mock_sfr.c ? GENERATED from xc.h. */
#include "xc.h"

volatile uint16_t TRISA;
volatile uint16_t PORTA;
volatile uint16_t LATA;
volatile uint16_t TRISB;
volatile uint16_t PORTB;
volatile uint16_t LATB;
volatile uint16_t TRISC;
volatile uint16_t PORTC;
volatile uint16_t LATC;
volatile uint16_t TRISD;
volatile uint16_t PORTD;
volatile uint16_t LATD;
volatile uint16_t TRISE;
volatile uint16_t PORTE;
volatile uint16_t LATE;
volatile uint16_t TRISF;
volatile uint16_t PORTF;
volatile uint16_t LATF;
volatile uint16_t TRISG;
volatile uint16_t PORTG;
volatile uint16_t LATG;
volatile uint16_t U1MODE;
volatile uint16_t U1STA;
volatile uint16_t U1TXREG;
volatile uint16_t U1RXREG;
volatile uint16_t U1BRG;
volatile uint16_t U2MODE;
volatile uint16_t U2STA;
volatile uint16_t U2TXREG;
volatile uint16_t U2RXREG;
volatile uint16_t U2BRG;

void mock_sfr_reset(void)
{
    volatile uint16_t *all[] = {
        &TRISA, &PORTA, &LATA, &TRISB, &PORTB, &LATB,
        &TRISC, &PORTC, &LATC, &TRISD, &PORTD, &LATD,
        &TRISE, &PORTE, &LATE, &TRISF, &PORTF, &LATF,
        &TRISG, &PORTG, &LATG, &U1MODE, &U1STA, &U1TXREG,
        &U1RXREG, &U1BRG, &U2MODE, &U2STA, &U2TXREG, &U2RXREG,
        &U2BRG,
    };
    for (unsigned int i = 0; i < sizeof(all) / sizeof(all[0]); i++) {
        *all[i] = 0U;
    }
}
