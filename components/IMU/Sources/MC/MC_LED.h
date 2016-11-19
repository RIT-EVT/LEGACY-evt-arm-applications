/*
 * File:    MC_I2C.h
 * Author:  Braeden Morrison <bjm4184@rit.edu>
 * Date:    11/15/16
 */

#ifndef MC_LED_H
#define MC_LED_H
#include "MC.h"

bool MC_LED_Init();
void MC_LED_Set(bool on_value);
void MC_LED_Toggle();
bool MC_LED_IsOn();

#endif


