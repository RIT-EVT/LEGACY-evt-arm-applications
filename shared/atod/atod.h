/*
 * File:   atod.h
 * Author: mexezero
 */

#ifndef ATOD_H
#define	ATOD_H

#include <stdio.h>
#include <string.h>
#include "config.h"

/***********************************************************************************
* Name        : initAD
* Description : Initialize AN0 for A/D conversion
* Pre         : AN0 initialized for input
* @param      : None
* @return     : None
***********************************************************************************/
void initAD();

/***********************************************************************************
* Name        : convertAD
* Description : Performs an AD conversion and returns the value in mV
* Pre         : AD conversion initalized
* @param      : None
* @return     : Converted digital value in mV
***********************************************************************************/
float convertAD();

#endif
