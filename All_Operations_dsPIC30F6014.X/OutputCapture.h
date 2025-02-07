#include "Timers.h"
void Init_OutputCompare1(void){ 
    TRISDbits.TRISD4 = 0x00;
    Timer2_Init();

   
    OC5CONbits.OCM = 0b101; // Load new compare mode to OC1CON
    OC5CONbits.OCTSEL = 0x00;
    OC5CONbits.OCSIDL = 0x00;
    OC1R = 0xF; // Initialize Compare Register1 with 0x3000
    OC1RS = 0xF; // Initialize Secondary Compare Register1 with 0x3003

    IFS1bits.OC4IF = 0; // Clear Output Compare 1 interrupt flag
    IEC1bits.OC4IE = 1; // Enable Output Compare 1 interrupts
}