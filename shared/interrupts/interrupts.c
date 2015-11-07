/*
 * File:   interrupts.c
 * Author: derekkg
 *
 * Created on April 21, 2015, 12:17 AM
 */
#include "interrupts.h"

char interruptFlag = 0;
char CANReceive_f = 0;
char CANTransmit_f = 0;
char Timer4_f = 0;

void initInterrupts()
{
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;
}

void interrupt ISR()
{
    interruptFlag++; //inc the interrupt flag to let the main proc know that an interrupt happened

    //Timer4 trigger interrupt flag
    if (TMR4IE && TMR4IF)
    {
        TMR4IF = 0; //turn off triggered flag
        Timer4_f++;
    }

    //CAN RX Buffer interrupt flag
    if (RXBnIE && RXB0IF)
    {
        RXB0IF = 0; //turn off triggered flag
        CANReceive_f++;
    }
    
    //CAN RX Buffer 1 interrupt flag
    if (RXBnIE && RXB1IF)
    {
        RXB1IF = 0; //turn off triggered flag
        CANReceive_f++;
    }

    //CAN TX Buffer 0 interrupt flag
    if (TXB0IF == 1)
    {
        TXB0IF = 0; //turn off triggered flag
        CANTransmit_f++;
    }
}

void interruptHandler()
{
    if (interruptFlag > 0)
    {
        //printf("--- in interrupt handler --- \r\n");
        interruptFlag--; //decrement interruptFlag
        
        //Timer4 overflow flag
        if ( Timer4_f > 0 ){
            Timer4_f--; //decrement the timer4 flag
            ISR_TMR4IF();
        }

        //CAN Receive flag
        if (CANReceive_f > 0)
        {
            CANReceive_f--; //decrement CANReceiver flag
            receiveMessages();
        }

        //CAN Transmit flag
        if (CANTransmit_f > 0)
        {
            CANTransmit_f--; //decrement the CANTransmit flag
            // do something
        }
    }
}