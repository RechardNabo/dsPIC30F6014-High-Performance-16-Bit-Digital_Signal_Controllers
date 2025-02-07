
// DSPIC30F6014 Configuration Bit Settings

// 'C' source line config statements

// FOSC
#pragma config FPR = XTL                // Primary Oscillator Mode (XTL)
#pragma config FOS = FRC                // Oscillator Source (Internal Fast RC)
#pragma config FCKSMEN = CSW_FSCM_OFF   // Clock Switching and Monitor (Sw Disabled, Mon Disabled)

// FWDT
#pragma config FWPSB = WDTPSB_16        // WDT Prescaler B (1:16)
#pragma config FWPSA = WDTPSA_512       // WDT Prescaler A (1:512)
#pragma config WDT = WDT_ON             // Watchdog Timer (Enabled)

// FBORPOR
#pragma config FPWRT = PWRT_64          // POR Timer Value (64ms)
#pragma config BODENV = NONE            // Brown Out Voltage (Reserved)
#pragma config BOREN = PBOR_ON          // PBOR Enable (Enabled)
#pragma config MCLRE = MCLR_EN          // Master Clear Enable (Enabled)

// FGS
#pragma config GWRP = GWRP_OFF          // General Code Segment Write Protect (Disabled)
#pragma config GCP = CODE_PROT_OFF      // General Segment Code Protection (Disabled)

// FICD
#pragma config ICS = ICS_PGD            // Comm Channel Select (Use PGC/EMUC and PGD/EMUD)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>
#include <string.h>

// Define LCD control pins
#define LCD_CS_LAT LATGbits.LATG9
#define LCD_CS_TRIS TRISGbits.TRISG9

// Function to initialize SPI2
void SPI2_Init(void) {
    LCD_CS_TRIS = 0;      // Set SS2 (RG9) as output
    LCD_CS_LAT = 1;       // Set SS2 high (deselect LCD)
    
    // Configure SPI2
    SPI2STATbits.SPIEN = 0;    // Disable SPI module
    SPI2CONbits.DISSDO = 0;   // Enable internal clock
    SPI2CONbits.DISSDO = 0;   // SDO controlled by module
    SPI2CONbits.MODE16 = 0;   // 8-bit data mode
    SPI2CONbits.MSTEN = 1;    // Master mode
    SPI2CONbits.SMP = 0;      // Sample at middle of data output
    SPI2CONbits.CKE = 1;      // Data transmitted on rising edge
    SPI2CONbits.CKP = 0;      // Clock idle low
    SPI2CONbits.SPRE = 0b111; // Secondary prescale 1:1
    SPI2CONbits.PPRE = 0b11;  // Primary prescale 1:1
    
    SPI2BUF;                   // Clear buffer
    SPI2STATbits.SPIEN = 1;    // Enable SPI module
}
// ASCII font data for 5x7 characters
const uint8_t Font[][5] = {
    // Define font bitmaps here for each character in ASCII range
    // Example for 'H' and 'e' bit patterns:
    {0x7F, 0x88, 0x88, 0x88, 0x7F},  // H
    {0x38, 0x44, 0x44, 0x44, 0x20},  // e
    // Define the rest of the character set needed
};
// Function to send a command to the LCD
void LCD_SendCommand(uint8_t cmd) {
    LCD_CS_LAT = 0;             // Select LCD
    SPI2BUF = cmd;              // Write command to buffer
    while (!SPI2STATbits.SPIRBF); // Wait for transfer
    LCD_CS_LAT = 1;             // Deselect LCD
}

// Function to send data to the LCD
void LCD_SendData(uint8_t data) {
    LCD_CS_LAT = 0;             // Select LCD
    SPI2BUF = data;             // Write data to buffer
    while (!SPI2STATbits.SPIRBF); // Wait for transfer
    LCD_CS_LAT = 1;             // Deselect LCD
}

// Function to initialize LCD
void LCD_Init(void) {
    LCD_SendCommand(0xAE);      // Display OFF
    LCD_SendCommand(0xA2);      // Bias set
    LCD_SendCommand(0xA0);      // Segment direction
    LCD_SendCommand(0xC8);      // Common output direction
    LCD_SendCommand(0x22);      // Voltage resistor ratio
    LCD_SendCommand(0x2F);      // Power control
    LCD_SendCommand(0x40);      // Display start line
    LCD_SendCommand(0xAF);      // Display ON
}

// Function to set cursor position
void LCD_SetCursor(uint8_t page, uint8_t col) {
    LCD_SendCommand(0xB8 | page);  // Set page address
    LCD_SendCommand(0x00 | (col & 0x0F));  // Set column LSB
    LCD_SendCommand(0x10 | ((col >> 4) & 0x0F));  // Set column MSB
}

// Function to display a character
void LCD_DisplayChar(char c) {
    uint8_t i;
    for (i = 0; i < 5; i++) {
        LCD_SendData(Font[c - 32][i]);  // Send character pattern from font array
    }
    LCD_SendData(0x00);  // Space between characters
}

// Function to display a string
void LCD_DisplayString(uint8_t page, uint8_t col, const char *str) {
    LCD_SetCursor(page, col);
    while (*str) {
        LCD_DisplayChar(*str++);
    }
}



// Main function
int main(void) {
    SPI2_Init();           // Initialize SPI
    LCD_Init();            // Initialize LCD
    
    // Display "Hello World" starting at page 0, column 0
    LCD_DisplayString(0, 0, "Hello World");

    while (1) {
        // Main loop
    }
}
