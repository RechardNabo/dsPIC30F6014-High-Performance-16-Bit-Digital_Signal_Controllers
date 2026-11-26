/* Host-test mock for <xc.h> ? dsPIC30F6014 SFRs, 16-bit wide. GENERATED. */
#ifndef XC_H
#define XC_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* GPIO */
extern volatile uint16_t TRISA, PORTA, LATA, TRISB, PORTB, LATB;
extern volatile uint16_t TRISC, PORTC, LATC, TRISD, PORTD, LATD;
extern volatile uint16_t TRISE, PORTE, LATE, TRISF, PORTF, LATF;
extern volatile uint16_t TRISG, PORTG, LATG;

/* UART x2 */
extern volatile uint16_t U1MODE, U1STA, U1TXREG, U1RXREG, U1BRG, U2MODE;
extern volatile uint16_t U2STA, U2TXREG, U2RXREG, U2BRG;

/* SPI1 */
extern volatile uint16_t SPI1CON, SPI1STAT, SPI1BUF;

/* ADC */
extern volatile uint16_t ADCON1, ADCON2, ADCON3, ADCHS, ADPCFG, ADCSSL;
extern volatile uint16_t ADCBUF0;

/* Timers x5 */
extern volatile uint16_t T1CON, TMR1, PR1, T2CON, TMR2, PR2;
extern volatile uint16_t T3CON, TMR3, PR3, T4CON, TMR4, PR4;
extern volatile uint16_t T5CON, TMR5, PR5;

/* IC x8 */
extern volatile uint16_t IC1CON, IC1BUF, IC2CON, IC2BUF, IC3CON, IC3BUF;
extern volatile uint16_t IC4CON, IC4BUF, IC5CON, IC5BUF, IC6CON, IC6BUF;
extern volatile uint16_t IC7CON, IC7BUF, IC8CON, IC8BUF;

/* OC x8 */
extern volatile uint16_t OC1CON, OC1R, OC1RS, OC2CON, OC2R, OC2RS;
extern volatile uint16_t OC3CON, OC3R, OC3RS, OC4CON, OC4R, OC4RS;
extern volatile uint16_t OC5CON, OC5R, OC5RS, OC6CON, OC6R, OC6RS;
extern volatile uint16_t OC7CON, OC7R, OC7RS, OC8CON, OC8R, OC8RS;

/* CAN1 */
extern volatile uint16_t C1CTRL, C1CFG1, C1CFG2, C1TX0CON, C1TX0SID, C1TX0EID;
extern volatile uint16_t C1TX0DLC, C1TX0B1, C1TX0B2, C1TX0B3, C1TX0B4, C1RX0CON;
extern volatile uint16_t C1RX0SID, C1RX0EID, C1RX0DLC, C1RX0B1, C1RX0B2, C1RX0B3;
extern volatile uint16_t C1RX0B4;

/* I2C */
extern volatile uint16_t I2CCON, I2CSTAT, I2CBRG, I2CTRN, I2CRCV;

/* DCI */
extern volatile uint16_t DCICON1, DCICON2, DCICON3, TXBUF0, RXBUF0, TXSTAT0;
extern volatile uint16_t RXSTAT0;

void mock_sfr_reset(void);

#ifdef __cplusplus
}
#endif

#endif /* XC_H */
