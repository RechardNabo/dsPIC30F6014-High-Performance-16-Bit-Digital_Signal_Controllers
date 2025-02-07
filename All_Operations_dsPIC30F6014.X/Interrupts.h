
void GPIO_Toogle(void){
    LATDbits.LATD0 ^= 1;      // Toggle LED
    //LATDbits.LATD4 ^= 1;      // Toggle LED    
}

void __attribute__((interrupt, no_auto_psv)) _T1Interrupt(void) {
    
    IFS0bits.T1IF = 0;        // Clear interrupt flag
}

// Timer2 ISR
void __attribute__((interrupt, no_auto_psv)) _T2Interrupt(void) {
    GPIO_Toogle();
    IFS0bits.T2IF = 0;        // Clear interrupt flag
}

// Timer3 ISR
void __attribute__((interrupt, no_auto_psv)) _T3Interrupt(void) {
    GPIO_Toogle();
    IFS0bits.T3IF = 0;        // Clear interrupt flag
}

// Timer4 ISR
void __attribute__((interrupt, no_auto_psv)) _T4Interrupt(void) {

    IFS1bits.T4IF = 0;        // Clear interrupt flag
}

// Timer5 ISR
void __attribute__((interrupt, no_auto_psv)) _T5Interrupt(void) {

    IFS1bits.T5IF = 0;        // Clear interrupt flag
}

// Input Capture Interrupt Service Routine
void __attribute((interrupt, auto_psv)) _IC1Interrupt(void) {
    IFS0bits.IC1IF = 0;       // Clear interrupt flag
}

// Output Capture Interrupt Service Routine
void __attribute((interrupt, auto_psv)) _OC1Interrupt(void) {
    IFS2bits.OC5IF = 0;       // Clear interrupt flag
}
