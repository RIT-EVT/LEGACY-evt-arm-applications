/*
 * File:   main.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 8, 2016
 */


#include "MC_register_defaults.h" /* Derek 12/8/2016: I am not sure if this file needs to be included in main or just in the project for the special pragma functions to work */
#include "taskManager.h"
#include "IO_UART.h"

void main(void)
{
    char data[] = "Testing...\0";
    IO_UART_STATUS_E status;
    IO_UART_initUART(IO_UART_CHANNEL2, IO_UART_BAUD_9600);
    IO_UART_writeN(data, 11);
    
    //Main program loop
    while(1)
    {
        IO_UART_processState();
        status = IO_UART_getStatus();
    }
}