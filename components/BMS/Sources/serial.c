/*
 * File:   serial.c
 * Author: derekkg
 *
 * Created on September 22, 2014, 6:10 PM
 */

#include "config.h"
#include "serial.h"

serialInit()
{
    // Set all of PORTC as outputs. TX and RX must be set as outputs first
    TRISC=0x00;
    // Configure UART
    const unsigned int SPBRG = CALC_SPBRG(USART_BAUDRATE, FREQUENCY);
    Open1USART(USART_TX_INT_OFF & USART_RX_INT_OFF & USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX & USART_BRGH_HIGH, SPBRG);
    Delay1KTCYx(4);
}

serialPutString(char *data)
{
    int index = 0;
    while (data[index] != 0)
    {
        putc1USART(data[index]);
        index++;
    }
}

serialDemo()
{
    /* UART recieve buffer */
    char message; // Used for receiving commands from the computer
    while(1)
    {
        while(!DataRdy1USART());
                message=Read1USART();
                putc1USART(message);
                Delay1KTCYx(4);
    }
}