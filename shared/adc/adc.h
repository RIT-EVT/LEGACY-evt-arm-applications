/*
 * File:   adc.h
 * Author: mexezero
 */

#ifndef ADC_H
#define	ADC_H

#include <stdio.h>
#include <string.h>
#include "config.h"

/*********************************************************************************
* Name        : configureADChannel
* Description : configures channels to perform A-to-D conversions
* Pre         : None
* @param      : array of channels to do ADC on, length of the array of channels
* @return     : None
 ***********************************************************************************/
void configureADChannels(int* channels, int len);
/***********************************************************************************
* Name        : initAD
* Description : Initialize array of channels for A/D conversion
* Pre         : array of channels initialized for input
* @param      : array of channels to do ADC on, length of the array of channels
* @return     : None
***********************************************************************************/
void initAD(int* channels, int len);

/***********************************************************************************
* Name        : convertAD
* Description : Performs an AD conversion and returns the value in mV
* Pre         : AD conversion initalized
* @param      : A/D channel to perform conversion on
* @return     : Converted digital value in mV
***********************************************************************************/
float convertAD(int channel);


/***********************************************************************************
* Name        : ADCDemo
* Description : Demo function to test ADC
* Pre         : AD conversion initalized
* @param      : array of channels to do ADC on, length of the array of channels
* @return     : none
***********************************************************************************/
void ADCDemo(int* channels, int len);

#endif