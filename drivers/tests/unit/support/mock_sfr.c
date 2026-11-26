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
volatile uint16_t SPI1CON;
volatile uint16_t SPI1STAT;
volatile uint16_t SPI1BUF;
volatile uint16_t ADCON1;
volatile uint16_t ADCON2;
volatile uint16_t ADCON3;
volatile uint16_t ADCHS;
volatile uint16_t ADPCFG;
volatile uint16_t ADCSSL;
volatile uint16_t ADCBUF0;
volatile uint16_t T1CON;
volatile uint16_t TMR1;
volatile uint16_t PR1;
volatile uint16_t T2CON;
volatile uint16_t TMR2;
volatile uint16_t PR2;
volatile uint16_t T3CON;
volatile uint16_t TMR3;
volatile uint16_t PR3;
volatile uint16_t T4CON;
volatile uint16_t TMR4;
volatile uint16_t PR4;
volatile uint16_t T5CON;
volatile uint16_t TMR5;
volatile uint16_t PR5;
volatile uint16_t IC1CON;
volatile uint16_t IC1BUF;
volatile uint16_t IC2CON;
volatile uint16_t IC2BUF;
volatile uint16_t IC3CON;
volatile uint16_t IC3BUF;
volatile uint16_t IC4CON;
volatile uint16_t IC4BUF;
volatile uint16_t IC5CON;
volatile uint16_t IC5BUF;
volatile uint16_t IC6CON;
volatile uint16_t IC6BUF;
volatile uint16_t IC7CON;
volatile uint16_t IC7BUF;
volatile uint16_t IC8CON;
volatile uint16_t IC8BUF;
volatile uint16_t OC1CON;
volatile uint16_t OC1R;
volatile uint16_t OC1RS;
volatile uint16_t OC2CON;
volatile uint16_t OC2R;
volatile uint16_t OC2RS;
volatile uint16_t OC3CON;
volatile uint16_t OC3R;
volatile uint16_t OC3RS;
volatile uint16_t OC4CON;
volatile uint16_t OC4R;
volatile uint16_t OC4RS;
volatile uint16_t OC5CON;
volatile uint16_t OC5R;
volatile uint16_t OC5RS;
volatile uint16_t OC6CON;
volatile uint16_t OC6R;
volatile uint16_t OC6RS;
volatile uint16_t OC7CON;
volatile uint16_t OC7R;
volatile uint16_t OC7RS;
volatile uint16_t OC8CON;
volatile uint16_t OC8R;
volatile uint16_t OC8RS;
volatile uint16_t C1CTRL;
volatile uint16_t C1CFG1;
volatile uint16_t C1CFG2;
volatile uint16_t C1TX0CON;
volatile uint16_t C1TX0SID;
volatile uint16_t C1TX0EID;
volatile uint16_t C1TX0DLC;
volatile uint16_t C1TX0B1;
volatile uint16_t C1TX0B2;
volatile uint16_t C1TX0B3;
volatile uint16_t C1TX0B4;
volatile uint16_t C1RX0CON;
volatile uint16_t C1RX0SID;
volatile uint16_t C1RX0EID;
volatile uint16_t C1RX0DLC;
volatile uint16_t C1RX0B1;
volatile uint16_t C1RX0B2;
volatile uint16_t C1RX0B3;
volatile uint16_t C1RX0B4;
volatile uint16_t I2CCON;
volatile uint16_t I2CSTAT;
volatile uint16_t I2CBRG;
volatile uint16_t I2CTRN;
volatile uint16_t I2CRCV;
volatile uint16_t DCICON1;
volatile uint16_t DCICON2;
volatile uint16_t DCICON3;
volatile uint16_t TXBUF0;
volatile uint16_t RXBUF0;
volatile uint16_t TXSTAT0;
volatile uint16_t RXSTAT0;

void mock_sfr_reset(void)
{
    volatile uint16_t *all[] = {
        &TRISA, &PORTA, &LATA, &TRISB, &PORTB, &LATB,
        &TRISC, &PORTC, &LATC, &TRISD, &PORTD, &LATD,
        &TRISE, &PORTE, &LATE, &TRISF, &PORTF, &LATF,
        &TRISG, &PORTG, &LATG, &U1MODE, &U1STA, &U1TXREG,
        &U1RXREG, &U1BRG, &U2MODE, &U2STA, &U2TXREG, &U2RXREG,
        &U2BRG, &SPI1CON, &SPI1STAT, &SPI1BUF, &ADCON1, &ADCON2,
        &ADCON3, &ADCHS, &ADPCFG, &ADCSSL, &ADCBUF0, &T1CON,
        &TMR1, &PR1, &T2CON, &TMR2, &PR2, &T3CON,
        &TMR3, &PR3, &T4CON, &TMR4, &PR4, &T5CON,
        &TMR5, &PR5, &IC1CON, &IC1BUF, &IC2CON, &IC2BUF,
        &IC3CON, &IC3BUF, &IC4CON, &IC4BUF, &IC5CON, &IC5BUF,
        &IC6CON, &IC6BUF, &IC7CON, &IC7BUF, &IC8CON, &IC8BUF,
        &OC1CON, &OC1R, &OC1RS, &OC2CON, &OC2R, &OC2RS,
        &OC3CON, &OC3R, &OC3RS, &OC4CON, &OC4R, &OC4RS,
        &OC5CON, &OC5R, &OC5RS, &OC6CON, &OC6R, &OC6RS,
        &OC7CON, &OC7R, &OC7RS, &OC8CON, &OC8R, &OC8RS,
        &C1CTRL, &C1CFG1, &C1CFG2, &C1TX0CON, &C1TX0SID, &C1TX0EID,
        &C1TX0DLC, &C1TX0B1, &C1TX0B2, &C1TX0B3, &C1TX0B4, &C1RX0CON,
        &C1RX0SID, &C1RX0EID, &C1RX0DLC, &C1RX0B1, &C1RX0B2, &C1RX0B3,
        &C1RX0B4, &I2CCON, &I2CSTAT, &I2CBRG, &I2CTRN, &I2CRCV,
        &DCICON1, &DCICON2, &DCICON3, &TXBUF0, &RXBUF0, &TXSTAT0,
        &RXSTAT0,
    };
    for (unsigned int i = 0; i < sizeof(all) / sizeof(all[0]); i++) {
        *all[i] = 0U;
    }
}
