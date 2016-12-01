/*
 * File:   DebugMain.c
 * Author: Braeden Morrison <bjm4184@rit.edu>
 *
 * Created on November 15, 2016, 8:24 PM
 */

#pragma config XINST = OFF

#include <xc.h>
#include "Sources/Dev/Dev.h"
#include "Sources/IO/IO.h"
#include "Sources/MC/MC.h"

#define DEBUG_MC_LED_TEST true
#define DEBUG_MC_I2C_TEST true
#define DEBUG_IO_I2C_TEST false

void main(void)
{
    /* Code to do an LED test */
    if (DEBUG_MC_LED_TEST)
    {
        MC_LED_Init();
        MC_LED_Set(true);
    }

    if (DEBUG_MC_I2C_TEST)
    {
        MC_I2C_Init();
        MC_I2C_START();
        MC_I2C_Tx(4);
        while (SSPSTATbits.BF == 1)
        {
            ; /*Null statement*/
        }
        if (SSPCON2bits.ACKDT == 0)
        {
            MC_LED_Set(false);
        }
        MC_I2C_Tx((uint8_t) 'X');
        while (SSPSTATbits.BF == 1)
        {
            ; /*Null statement*/
        }
        MC_I2C_STOP();
    }
    for (;;)
    {
        ; /* Testing finished */
    }
    return;
}
