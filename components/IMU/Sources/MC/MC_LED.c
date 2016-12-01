/*
 * File:   MC_LED.c
 * Author: Braeden Morrison <bjm4184@rit.edu>
 *
 * Created on November 15, 2016, 8:46 PM
 */

#include "MC_LED.h"

bool MC_LED_Init()
{
    TRISA7 = 0;
    return true;
}

void MC_LED_Set(bool on_value)
{
    PORTAbits.RA7 = on_value;
}

void MC_LED_Toggle()
{
    return;
}

bool MC_LED_IsOn()
{
    return false;
}