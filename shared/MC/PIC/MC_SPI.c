/*
 * File:    MC_SPI.c
 * Created: 3/24/2017
*/

#include "MC_SPI.h"
#include "MC_processor.h"
#include <spi.h>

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

void mc_spi_open()
{
    OpenSPI(SPI_SYNC_MODE, SPI_MODE, SPI_SAMPLE_MODE);
}

void mc_spi_close()
{
    CloseSPI();
}