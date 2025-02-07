void initIO(void) {
    TRISDbits.TRISD0 = 0; // Set RD0 as output for LED
    LATDbits.LATD0 = 0;   // Initial state of RD0 to low (LED off)
}

void initTimer1(void) {
    T1CONbits.TON = 0;    // Turn off Timer1 to configure

    T1CONbits.TSIDL = 0;  // Continue operation in Idle mode
    T1CONbits.TGATE = 0;  // Gated time accumulation disabled
    // Prescaler 1:256
    T1CONbits.TCKPS0 = 1;
    T1CONbits.TCKPS1 = 1;
    T1CONbits.TSYNC = 0;  // Do not synchronize external clock input
    T1CONbits.TCS = 0;    // Internal clock source (Fosc/4)

    PR1 = 31250;    // Set period register to generate 1-second interrupt
    TMR1 = 0;       // Clear Timer1 register
    IFS0bits.T1IF = 0; // Clear Timer1 interrupt flag
    IEC0bits.T1IE = 1; // Enable Timer1 interrupt
    IPC0bits.T1IP = 4; // Set Timer1 interrupt priority (1 to 7, 7 is highest)

    T1CONbits.TON = 1;    // Turn on Timer1
}
// Timer1 interrupt service routine
void __attribute__((__interrupt__, auto_psv)) _T1Interrupt(void) {
    LATDbits.LATD0 = !LATDbits.LATD0; // Toggle LED state
    IFS0bits.T1IF = 0; // Clear Timer1 interrupt flag
}
