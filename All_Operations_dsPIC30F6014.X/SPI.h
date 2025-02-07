void initSPI1(void) {
        // Configure SPI1 pins
    TRISFbits.TRISF6 = 0; // SCK1 as output
    TRISFbits.TRISF7 = 1; // SDI1 as input
    TRISFbits.TRISF8 = 0; // SDO1 as output
    TRISFbits.TRISF4 = 0; // SS1 output (if needed)
}
    // Set up SPI1
    SPI1STATbits.SPIEN = 0;   // Disable SPI module
    SPI1CON1bits.DISSCK = 0;  // Internal SPI clock is enabled
    SPI1CON1bits.DISSDO = 0;  // SDO pin is controlled by the module
    SPI1CON1bits.MODE16 = 0;  // Communication is byte-wide (8 bits)
    SPI1CON1bits.SMP = 0;     // Input data sampled at middle of data output time
    SPI1CON1bits.CKE = 1;     // Serial output data changes on transition from active to idle clock state
    SPI1CON1bits.CKP = 0;     // Idle state for clock is a low level; active state is a high level
    SPI1CON1bits.MSTEN = 1;   // Master mode enabled
    SPI1CON1bits.SPRE = 0b110; // Secondary prescale 1:1
    SPI1CON1bits.PPRE = 0b11;  // Primary prescale 1:1

    // Clear the SPIROV bit (SPI1STAT<6>)
    SPI1STATbits.SPIROV = 0;

    // Enable SPI module
    SPI1STATbits.SPIEN = 1;
}
void SPI2_Init(void) {
    // Set up the SPI2 module
    SPI2CONbits.MSTEN = 1;    // Master mode
    SPI2CONbits.MODE16 = 0;   // 8-bit mode
    SPI2CONbits.CKP = 0;      // Clock polarity: Idle state is low
    SPI2CONbits.CKE = 1;      // Clock edge: Active to idle
    SPI2CONbits.SMP = 0;      // Input data sampled at middle of data output time
    SPI2CONbits.SPRE = 0b110; // Secondary prescale 1:1
    SPI2CONbits.PPRE = 0b11;  // Primary prescale 1:1

    // Set up the SPI2 pins
    TRISGbits.TRISG6 = 0; // SCK2 output (RG6)
    TRISGbits.TRISG7 = 1; // SDI2 input (RG7)
    TRISGbits.TRISG8 = 0; // SDO2 output (RG8)
    TRISGbits.TRISG9 = 0; // SS2 output (RG9)

    // Enable SPI2 module
    SPI2STATbits.SPIEN = 1;
}
void SPI1_sendData(unsigned char data) {
    while (SPI1STATbits.SPITBF); // Wait until the buffer is not full
    SPI1BUF = data;              // Write data to the buffer
}

unsigned char SPI1_receiveData(void) {
    while (!SPI1STATbits.SPIRBF); // Wait until data is received
    return SPI1BUF;               // Read and return the received data
}


void SPI2_SendData(unsigned char data) {
    while (SPI2STATbits.SPITBF); // Wait until the buffer is empty
    SPI2BUF = data;              // Send data
}

unsigned char SPI2_ReceiveData(void) {
    while (!SPI2STATbits.SPIRBF); // Wait until data is received
    return SPI2BUF;               // Return received data
}
