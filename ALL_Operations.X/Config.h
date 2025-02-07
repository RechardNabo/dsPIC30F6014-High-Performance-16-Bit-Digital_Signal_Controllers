
// DSPIC30F6014 Configuration Bit Settings
#pragma config FPR = XT_PLL16           // Primary Oscillator Mode (XT w/PLL 16x)
#pragma config FOS = PRI                // Oscillator Source (Primary Oscillator)
#pragma config FCKSMEN = CSW_FSCM_OFF   // Clock Switching and Monitor (Sw Disabled, Mon Disabled)
#pragma config FWPSB = WDTPSB_1         // WDT Prescaler B (1:1)
#pragma config FWPSA = WDTPSA_1         // WDT Prescaler A (1:1)
#pragma config WDT = WDT_OFF            // Watchdog Timer (Disabled)
#pragma config FPWRT = PWRT_OFF         // POR Timer Value (Timer Disabled)
#pragma config BODENV = NONE            // Brown Out Voltage (Reserved)
#pragma config BOREN = PBOR_OFF         // PBOR Enable (Disabled)
#pragma config MCLRE = MCLR_EN          // Master Clear Enable (Enabled)
#pragma config GWRP = GWRP_OFF          // General Code Segment Write Protect (Disabled)
#pragma config GCP = CODE_PROT_OFF      // General Segment Code Protection (Disabled)
#pragma config ICS = ICS_PGD            // Comm Channel Select (Use PGC/EMUC and PGD/EMUD)

#include <stdio.h>
#include <stdlib.h>
#include <xc.h>

#define _XTAL_FREQ                      (7372800)
#define TRUE                            (0x01)
#define FALSE                           (0x00)
#define GPIO_INPUT                      (0x01)
#define GPIO_OUTPUT                     (0x00)
#define GPIO_ON                         (0x01)
#define GPIO_OFF                        (0x00)


void delay_ms(uint16_t milliseconds);

void delay_ms(uint16_t milliseconds){
    uint16_t i;
    while(milliseconds--) {
        for(i = 0; i < 1599; i++) {
            Nop(); 
        }
    }
}
