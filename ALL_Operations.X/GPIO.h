void GPIO_Init(void){
    TRISDbits.TRISD0 = GPIO_OUTPUT;
    TRISDbits.TRISD1 = GPIO_OUTPUT;
    TRISDbits.TRISD2 = GPIO_OUTPUT;
    TRISDbits.TRISD3 = GPIO_OUTPUT;
    TRISAbits.TRISA12 = GPIO_INPUT;
    
        LATDbits.LATD0 = 1;
        LATDbits.LATD1 = 1;
        LATDbits.LATD2 = 1;
        LATDbits.LATD3 = 1;
}
void GPIO_Blink(void){
        LATDbits.LATD0 = 0;
        LATDbits.LATD1 = 0;
        LATDbits.LATD2 = 0;
        LATDbits.LATD3 = 0;
        delay_ms(500);

        LATDbits.LATD0 = 1;
        LATDbits.LATD1 = 1;
        LATDbits.LATD2 = 1;
        LATDbits.LATD3 = 1;
        delay_ms(500);
}
void GPIO_Input(){
    while(PORTAbits.RA12 == 0){
                LATDbits.LATD0 = 0;
                delay_ms(500);
                LATDbits.LATD0 = 1;
                delay_ms(500);
            }
}