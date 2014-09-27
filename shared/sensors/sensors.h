/*
 * File:   sensors.h
 * Author: mexezero
 */

#ifndef SENSORS_H
#define	SENSORS_H

#include <stdio.h>
#include <string.h>
#include "config.h"
#include "atod.h"

/***********************************************************************************
* Name        : initPortA0
* Description : Initialize AN0 for input
* Pre         : None
* @param      : None
* @return     : None
***********************************************************************************/
void initPortA0();

/***********************************************************************************
* Name        : convertTemp
* Description : Converts a mV value to a temperature
* Pre         : None
* @param      : millivolt value to convert
* @return     : Temperature in degrees celsius
***********************************************************************************/
float convertTemp(float mV);

/***********************************************************************************
* Name        : lm35Demo
* Description : Tests AD and temperature conversion using LM35 sensor
* Pre         : AD conversion initalized and lm35 sensor plugged in on RA0
* @param      : None
* @return     : None
***********************************************************************************/
void lm35Demo();

#endif
