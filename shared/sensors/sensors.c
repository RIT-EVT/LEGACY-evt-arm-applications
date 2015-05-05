/*
 * File:   sensors.c
 * Authors: mexezero, dgutheil
 */

#include "sensors.h"

float convertlm35Temp(float mV)
{
	return (mV / 10);
}

float getTemp(int channel)
{
    float mV;

    mV = convertAD(channel);
    return convertlm35Temp(mV);
}

float convertThermister(float mV)
{
    
}

float getPressure()
{
    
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
            float temperature = getTemp(c-'0');
            printf("Temperature converted to celsius: %f\n\r", temperature);
        }
    }
}