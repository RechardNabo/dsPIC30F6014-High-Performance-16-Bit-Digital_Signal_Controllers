
#include <xc.h>
#include <stdlib.h>
#define TRUE 0x01


int main(void) {
    TRISC = 0b00000000;
    while(TRUE){
        PORTD = 0b11111111;
    }
    return EXIT_SUCCESS;
    
}
