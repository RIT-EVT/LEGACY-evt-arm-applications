/* 
 * File:   interruptHandler.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 8, 2016
 */

#include "interruptHandler.h"
#include "taskManager.h"
#include "IO_CAN.h"
#include <pic18.h>

void init_interruptHandler()
{
    //inittimer();
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;
}


void interrupt interruptHandler()
{

    //Timer4 trigger interrupt flag
    if (TMR4IE && TMR4IF)
    {
        TMR4IF = 0; //turn off triggered flag
        taskManager();
    }

    //CAN RX Buffer interrupt flag
    if (RXBnIE && RXB0IF)
    {
        RXB0IF = 0; //turn off triggered flag
        IO_CAN_messageQueue(); //Handle the message
    }
    
    //CAN RX Buffer 1 interrupt flag
    if (RXBnIE && RXB1IF)
    {
        RXB1IF = 0; //turn off triggered flag
        IO_CAN_messageQueue(); //Handle the message
    }
}