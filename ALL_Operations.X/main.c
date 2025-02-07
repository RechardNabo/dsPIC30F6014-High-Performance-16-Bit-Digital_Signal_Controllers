#include "Config.h"
#include "GPIO.h"
#include "Timers.h"

int main(int argc, char** argv) {
    initIO();       // Initialize I/O
    initTimer1();   // Initialize Timer1
    while(TRUE){
      GPIO_Input();         
    }

    return (EXIT_SUCCESS);
}

