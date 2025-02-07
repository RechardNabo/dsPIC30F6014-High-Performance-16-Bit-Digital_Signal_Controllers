#define _08BIT_                 (0xFF)
#define _10BIT_                 (0x3FF)
#define _12BIT_                 (0xFFF)
#define _16BIT_                 (0xFFFF)

void Timer1_Init(void) {
    T1CONbits.TCS = 0x00;
    T1CONbits.TSYNC = 0x00;
    T1CONbits.TCKPS0 = 0x01;
    T1CONbits.TCKPS1 = 0x01;
    T1CONbits.TGATE = 0x00;
    T1CONbits.TSIDL = 0x00;
    T1CONbits.TON = 0x01;
    
    PR1 = _10BIT_;         // Set period register for 5s interval
    IFS0bits.T1IF = 0;        // Clear interrupt flag
    IEC0bits.T1IE = 1;        // Enable Timer1 interrupt
}

void Timer2_Init(void) {
    T2CONbits.TCS = 0x00;
    T2CONbits.T32 = 0x00;
    T2CONbits.TCKPS0 = 0x01;
    T2CONbits.TCKPS1 = 0x01;
    T2CONbits.TGATE = 0x00;
    T2CONbits.TSIDL = 0x00;
    T2CONbits.TON = 0x01;
    
    PR2 = _12BIT_ ;         // Set period register for 5s interval
    IFS0bits.T2IF = 0;        // Clear interrupt flag
    IEC0bits.T2IE = 1;        // Enable Timer2 interrupt
}

void Timer3_Init(void) {
    T3CONbits.TCS = 0x00;
    T3CONbits.TCKPS0 = 0x01;
    T3CONbits.TCKPS1 = 0x01;
    T3CONbits.TGATE = 0x00;
    T3CONbits.TSIDL = 0x00;
    T3CONbits.TON = 0x01;

    PR3 = _10BIT_;         // Set period register for 5s interval
    IFS0bits.T3IF = 0;        // Clear interrupt flag
    IEC0bits.T3IE = 1;        // Enable Timer3 interrupt
}

void Timer4_Init(void) {
    T4CONbits.TCS = 0x00;
    T4CONbits.T32 = 0x00;
    T4CONbits.TCKPS0 = 0x01;
    T4CONbits.TCKPS1 = 0x01;
    T4CONbits.TGATE = 0x00;
    T4CONbits.TSIDL = 0x00;
    T4CONbits.TON = 0x01;
    
    PR4 = _10BIT_;         // Set period register for 5s interval
    IFS1bits.T4IF = 0;        // Clear interrupt flag
    IEC1bits.T4IE = 1;        // Enable Timer4 interrupt
}

void Timer5_Init(void) {
    T5CONbits.TCS = 0x00;
    T5CONbits.TCKPS0 = 0x01;
    T5CONbits.TCKPS1 = 0x01;
    T5CONbits.TGATE = 0x00;
    T5CONbits.TSIDL = 0x00;
    T5CONbits.TON = 0x01;
    
    PR5 = _12BIT_;         // Set period register for 5s interval
    IFS1bits.T5IF = 0;        // Clear interrupt flag
    IEC1bits.T5IE = 1;        // Enable Timer5 interrupt
}