/*
 * File:   sensors.c
 * Authors: mexezero, dgutheil
 */

#include "sensors.h"
#include "ads1158.h"
#include <math.h>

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
    float R0Temperature = 10000; // for pressure the R0 is 1KOhm
    float VSource  = 5; //need to check on this. Should we be getting this from the ADC?

    float RTemperature = R0Temperature / ((VSource / mV) - 1);
    
    float A = 0.000821643;
    float B = 0.000263596;
    float C = 0.000000133836;

    float inverseT = A + (B*log(RTemperature)) + (3*C*log(RTemperature));
    float temperature = 1 / inverseT;
    return temperature; //temp is in Kelvins
}

float getThermister(char thermisterChan)
{
    ChannelData temperature;
    getReference();
    clearChannels();
    writeChannel(thermisterChan);
    getChannels(&temperature, 1);
    return convertThermister(temperature.voltage); //temp is in Kelvins
}

float convertPressure(float mV)
{
    float R0Pressure = 1000; // for pressure the R0 is 1KOhm
    float VSource  = 5; //need to check on this. Should we be getting this from the ADC?

    float RPress = R0Pressure / ((VSource / mV) - 1);
    //look up in a chart now?
    return RPress; //this is not the right return, don't return this for real
}

float getPressure(char pressureChan)
{
    ChannelData pressure;
    getReference();
    clearChannels();
    writeChannel(pressureChan);
    getChannels(&pressure, 1);
    return convertPressure(pressure.voltage);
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