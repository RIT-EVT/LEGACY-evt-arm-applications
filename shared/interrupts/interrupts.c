/*
 * File:   interrupts.c
 * Author: derekkg
 *
 * Created on April 21, 2015, 12:17 AM
 */
#include "interrupts.h"

void initInterrupts()
{
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;
}

void interrupt ISR(){
    //CAN RX Buffer 0 interrupt flag

    if (RXB0IF == 1)
    {
        RXB0IF = 0;
        ISR_RXB0IF();
    }

    //CAN RX Buffer 1 interrupt flag
    if (RXB1IF == 1)
    {
        RXB1IF = 0;
        ISR_RXB1IF();
    }

    //Timer4 overflow interrupt flag
    if ( TMR4IF == 1 ){
        TMR4IF = 0;
        ISR_TMR4IF();
    }
}