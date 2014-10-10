/*
 * File:   sensors.c
 * Author: mexezero
 */

#include "sensors.h"

void initPortA0()
{
	printf("Initializing PORTA");

	// Set AN0 (channel 0) on PORTA as an input
	TRISAbits.TRISA0 = 1;
}

float convertTemp(float mV)
{
	return mV / 10;
}

void lm35Demo()
{
	printf("Welcome to the EVT BMS!\n\rPress any character to read temperature as mV or Enter to exit.\n\r >");
    while(1)
    {
        char c; // Used for receiving characters from the computer
        while(!DataRdy1USART()); //wait for data on serial
        c = Read1USART();

        if (c == '\r') // if c is Carriage Return
        {
            printf("\n\rEnding sensor demo.\n\r");
        }
        else
        {
            float digVal = convertAD();
            printf("Temperature converted to celsius: %f\n\r", convertTemp(digVal));
        }
    }
}