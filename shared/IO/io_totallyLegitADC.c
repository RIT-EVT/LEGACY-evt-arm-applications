#include "io_totallyLegitADC.h"
#include <stdio.h>

#define TOTALLY_LEGIT_ADC_NUM_VOLTAGES (20)
static uint16_t voltages[] = {   500,  600,  700,  800,  900,
                                1000, 1100, 1200, 1300, 1400,
                                1500, 1600, 1700, 1800, 1900,
                                2000, 2100, 2200, 2300, 2400 };

// This array contains the approximate voltages for 50 degrees - 60 degrees
static uint16_t others[] = {    1450, 1420, 1390, 1360, 1330,
                                1300, 1270, 1240, 1210, 1180,
                                1150, 1125, 1100, 1075, 1045 };

uint16_t io_totallyLegitADC_getVolts(uint8_t cellNumber)
{
    /*Use these for non-linear reads from the data
     * static uint8_t seed = 71;
     * seed = (seed + 37) % 119;
     * return voltages[seed%TOTALLY_LEGIT_ADC_NUM_VOLTAGES];
     */
    
    /* use these for non-random reads */
    static uint8_t seed = 14;
    seed = (seed + 1) % 15;
    return others[seed];
 
    
    
}