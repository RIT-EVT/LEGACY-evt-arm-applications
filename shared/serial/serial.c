/*
 * File:   serial.c
 * Author: derekkg
 *
 * Created on September 22, 2014, 6:10 PM
 */

#include "serial.h"

void serialInit()
{
    // Set all of PORTC as outputs. TX and RX must be set as outputs first
    TRISC=0x00;
    // Configure UART
    const unsigned int SPBRG = CALC_SPBRG(USART_BAUDRATE, FREQUENCY);
    Open1USART(USART_TX_INT_OFF & USART_RX_INT_OFF & USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX & USART_BRGH_HIGH, SPBRG);
}

void serialDemo()
{
    printf("Welcome to the EVT BMS!\n\rType something here and it will be printed back to you\n\r >");
    char buffer[80];
    int index = 0;
    while(1)
    {
        char c; // Used for receiving characters from the computer
        while(!DataRdy1USART()); //wait for data on serial
        c = Read1USART();

        if (c == '\r') // if c is Carriage Return
        {
            buffer[index] = '\0';
            printf("\n\rYour message was \"%s\"", buffer);
            printf("\n\r >");
            index = 0;
            memset(buffer, 0, sizeof(buffer));//clear the buffer
        }
        else if (c == '\b') // if c is backspace
        {
            printf("%c", c); //erase last char from screen
            index--; //decrement index
            buffer[index] = 0; //remove the previous character from the buffer
        }
        else
        {
            if (index < 80)
            {
                    buffer[index] = c; //append c to our buffer
                    index++; // increment the buffer index
            }
            printf("%c", c); // intentionally outside of buffer size check, to allow the user to continue seeing their typer characters.
                             // They will notice that it was cut off when we print the buffer
        }
    }
}


void bootloaderTest()
{
    char buffer[80];
    int index = 0;
    char c; // Used for receiving characters from the computer
    while(!DataRdy1USART()); //wait for data on serial
    c = Read1USART();
    if (c == '?')
    {
        putch('r');
        while(!DataRdy1USART()); //wait for data on serial
        c = Read1USART();
        while(c != NULL)
        {
            buffer[index] = c;
            index++;
            while(!DataRdy1USART());
            c = Read1USART();
        }
        buffer[index] = NULL;
        printf(buffer);
    }
}


/***********************************************************************************
* Name        : putch
* Description : This is called by printf and is necessary to make printf work.
* Do not call directly
***********************************************************************************/
void putch(unsigned char byte)
{
    while(Busy1USART()); // wait for the clear to send
    Write1USART(byte);
}