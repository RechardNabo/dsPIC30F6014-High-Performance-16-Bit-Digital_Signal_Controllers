#include "Timers.h"
#define INPUT_CAPTURE_RD08_CHANNEL_01 0x01
#define INPUT_CAPTURE_RD09_CHANNEL_02 0x02
#define INPUT_CAPTURE_RD10_CHANNEL_03 0x03
#define INPUT_CAPTURE_RD11_CHANNEL_04 0x04
#define INPUT_CAPTURE_RD12_CHANNEL_05 0x05
#define INPUT_CAPTURE_RD13_CHANNEL_06 0x06
#define INPUT_CAPTURE_RD14_CHANNEL_07 0x07
#define INPUT_CAPTURE_RD15_CHANNEL_08 0x08

#define INPUT_CAPTURE_SOURCE_TIMER_02 0x01
#define INPUT_CAPTURE_SOURCE_TIMER_03 0x00

#define INPUT_EVERY_EDGE_DIABLED            (0b000)
#define INPUT_EVERY_EDGE_UP_DOWN            (0b001)
#define INPUT_EVERY_FALLING_EDGE            (0b010)
#define INPUT_EVERY_RISING_EDGE             (0b011)
#define INPUT_EVERY_4TH_RISING_EDGE         (0b100)
#define INPUT_EVERY_16TH_RISING_EDGE        (0b101)
#define INPUT_EVERY_4TH_FALLING_EDGE        (0b110)
#define INPUT_EVERY_16TH_FALLING_EDGE       (0b111)

#define SET_PIN_INPUT   0x01
#define OFF             0x00

void Init_Capture1(char channel , char timer, char mode) {
    switch(channel){
        case INPUT_CAPTURE_RD08_CHANNEL_01:
            TRISDbits.TRISD8 = SET_PIN_INPUT;
            break;
        case INPUT_CAPTURE_RD09_CHANNEL_02:
            TRISDbits.TRISD9 = SET_PIN_INPUT; 
            break;
        case INPUT_CAPTURE_RD10_CHANNEL_03:
            TRISDbits.TRISD10 = SET_PIN_INPUT; 
            break;
        case INPUT_CAPTURE_RD11_CHANNEL_04:
            TRISDbits.TRISD11 = SET_PIN_INPUT; 
            break;
        case INPUT_CAPTURE_RD12_CHANNEL_05:
            TRISDbits.TRISD12 = SET_PIN_INPUT; 
            break;
        case INPUT_CAPTURE_RD13_CHANNEL_06:
            TRISDbits.TRISD13 = SET_PIN_INPUT; 
            break;
        case INPUT_CAPTURE_RD14_CHANNEL_07:
            TRISDbits.TRISD14 = SET_PIN_INPUT; 
            break;
        case INPUT_CAPTURE_RD15_CHANNEL_08:
            TRISDbits.TRISD15 = SET_PIN_INPUT; 
            break;
    }
    switch(timer){
        case INPUT_CAPTURE_SOURCE_TIMER_02:
            IC1CONbits.ICTMR = 0x01;  // Select Timer 2 as capture clock source
            Timer2_Init();
            break;
        case INPUT_CAPTURE_SOURCE_TIMER_03:
            IC1CONbits.ICTMR = 0x00;  // Select Timer 3 as capture clock source
            Timer3_Init();
            break;
    }
    
    
    IC1CONbits.ICM = 0;    // Disable Input Capture 1 during configuration
    IC1CONbits.ICI = 0;    // Interrupt on every capture event
    
    switch(mode){
        case INPUT_EVERY_EDGE_DIABLED:
            IC1CONbits.ICM = INPUT_EVERY_EDGE_DIABLED;  // Capture mode: Every falling edge
            break;
        case INPUT_EVERY_EDGE_UP_DOWN:
            IC1CONbits.ICM = INPUT_EVERY_EDGE_UP_DOWN;  // Capture mode: Every falling edge
            break;
        case INPUT_EVERY_FALLING_EDGE:
            IC1CONbits.ICM = INPUT_EVERY_FALLING_EDGE;  // Capture mode: Every falling edge
            break;
        case INPUT_EVERY_RISING_EDGE:
            IC1CONbits.ICM = INPUT_EVERY_RISING_EDGE;  // Capture mode: Every falling edge
            break;
        case INPUT_EVERY_4TH_RISING_EDGE:
            IC1CONbits.ICM = INPUT_EVERY_4TH_RISING_EDGE;  // Capture mode: Every falling edge
            break;
        case INPUT_EVERY_16TH_RISING_EDGE:
            IC1CONbits.ICM = INPUT_EVERY_16TH_RISING_EDGE;  // Capture mode: Every falling edge
            break;
    }
    // Clear Input Capture Interrupt Flag and Enable Interrupt
    IFS0bits.IC1IF = 0;    // Clear IC1 Interrupt flag
    IEC0bits.IC1IE = 1;    // Enable IC1 Interrupt

}