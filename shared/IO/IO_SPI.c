/*
 * File:    IO_SPI.c
 * Created: 3/24/2017
*/

#include "MC_SPI.h"
#include "MC_GPIO.h"

/* ========================================================================
 * Private Macro Definitions
 * ========================================================================
*/

//defines for SPI
//SPI_FOSC_8 because the linear chip requires a 1Mhz clock for SPI, and the system clock is 8Mhz. This sets the clock divider to 8
#define SPI_FOSC_8    0b00001010
#define SPI_SYNC_MODE SPI_FOSC_8
#define SPI_MODE MODE_11 // mode 3 because this is required by the BMS as per the arduino documentation
#define SPI_SAMPLE_MODE SMPMID //no reason this was choosen, seems like a middle sample, will need to verify functionality
//end SPI defines

/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
*/

/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
*/

/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
*/

void io_spi_init()
{   
    mc_spi_close(); //make sure nothing else has the SPI in use
    mc_spi_open();
}

void io_spi_open_CS(MC_PIN_E csPin)
{
    MC_pin_setDirection(csPin, MC_PIN_OUTPUT);
    //make sure CS starts high
    MC_GPIO_write(csPin, MC_PIN_HIGH);
}