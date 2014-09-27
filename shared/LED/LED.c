
#include "LED.h"

#define RB1 LATBbits.LATB1

void LEDDemo() {
    TRISB1 = 0; //Set RB1 to output
    RB1 = 0; //Make sure RB1 starts low

    while (1){
        RB1 = 1;
        __delay_ms(75);
        __delay_ms(75);
        RB1 = 0;
        __delay_ms(75);
        __delay_ms(75);
    }
    return;
}
