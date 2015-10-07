/*
 * File:   serial.c
 * Author: derekkg
 *
 * Created on September 22, 2014, 6:10 PM
 */


//look into using PIR1bits.RC1IF for interrupt driven recieve

#include "serial.h"

void serialInit(int channel)
{
    // Set TX and RX pins as outputs first
    if (channel == 1)
    {
        TRISCbits.TRISC6=0;
        TRISCbits.TRISC7=0;
    }
    else if (channel == 2)
    {
        TRISBbits.TRISB6=0;
        TRISBbits.TRISB7=0;
    }

    // Configure UART
    const unsigned int SPBRG = CALC_SPBRG(USART_BAUDRATE, FREQUENCY);
    OpenUSART(USART_TX_INT_OFF & USART_RX_INT_OFF & USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX & USART_BRGH_HIGH, SPBRG, channel);
    printf("UART is initialized. Welcome to the EVT BMS \r\n");
}

void serialDemo(int channel)
{
    printf("Welcome to the EVT BMS!\n\rType something here and it will be printed back to you\n\r >");
    char buffer[80];
    int index = 0;
    while(1)
    {
        char c; // Used for receiving characters from the computer
        c = ReadUSART(channel);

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


void bootloaderTest(int channel)
{
    char buffer[80];
    int index = 0;
    char c; // Used for receiving characters from the computer
    c = ReadUSART(channel);
    if (c == '?')
    {
        putch('r');
        c = ReadUSART(channel);
        while(c != NULL)
        {
            buffer[index] = c;
            index++;
            c = ReadUSART(channel);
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
#if (UART_EN)
    while(BusyUSART(1)); // wait for the clear to send
    WriteUSART(byte, 1);
#endif
}


void OpenUSART(unsigned char config,  unsigned int spbrg, int channel)
{
    if (channel == 1){
        Open1USART(config, spbrg);
    }
    else if (channel == 2)
    {
        Open2USART(config, spbrg);
    }
}

unsigned DataRdyUSART(int channel)
{
    if (channel == 2)
    {
        return DataRdy2USART();
    }
    else
    {
        return DataRdy1USART();
    }
}

char ReadUSART(int channel)
{
    while(!DataRdyUSART(channel)); //wait for data on serial
    if (channel == 2)
    {
        return Read2USART();
    }
    else
    {
        return Read1USART();
    }
}

unsigned BusyUSART(int channel)
{
    if (channel == 2)
    {
        return Busy2USART();
    }
    else
    {
        return Busy1USART();
    }
}

void WriteUSART(char data, int channel)
{
    if (channel == 2)
    {
        Write2USART(data);
    }
    else
    {
        Write1USART(data);
    }
}