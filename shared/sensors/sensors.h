/*
 * File:   sensors.h
 * Author: mexezero
 */

#ifndef SENSORS_H
#define	SENSORS_H

#include <stdio.h>
#include <string.h>
#include "config.h"
#include "adc.h"
#include "ads1158.h"

#define PRESSURE1 AIN0

/***********************************************************************************
* Name        : convertTemp
* Description : Converts a mV value to a temperature
* Pre         : None
* @param      : millivolt value to convert
* @return     : Temperature in degrees celsius
***********************************************************************************/
float convertlm35Temp(float mV);

/***********************************************************************************
* Name        : getTemp
* Description : Calls an A/D conversion on the passed in channel
* Pre         : A/D Channel has been initialized
* @param      : A/D Channel
* @return     : Temperature in degrees celsius
***********************************************************************************/
float getTemp(int channel);

//returns the temp in Kelvins
float convertThermister(float mV);
//returns the temp in Kelvins
float getThermister(char thermisterChan);

//Only returns the resistance of the pressure sensor for now
float convertPressure(float mV);
float getPressure(char pressureChan);

/***********************************************************************************
* Name        : lm35Demo
* Description : Tests AD and temperature conversion using LM35 sensor
* Pre         : AD conversion initalized and lm35 sensor plugged in on RA0
* @param      : None
* @return     : None
***********************************************************************************/
void lm35Demo();

#endif
