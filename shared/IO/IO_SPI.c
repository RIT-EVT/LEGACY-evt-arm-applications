/*
 * File:    IO_SPI.c
 * Created: 3/24/2017
*/

#include "IO_SPI.h"
#include "MC_SPI.h"
#include "MC_GPIO.h"

/* ========================================================================
 * Private Macro Definitions
 * ========================================================================
*/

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

void io_spi_open(io_spi_sync_modes_E syncMode, io_spi_bus_modes_E busMode, io_spi_sample_modes_E sampleMode)
{   
    /* Set new initialization variables */
    mc_spi_setRequestedSyncMode((mc_spi_sync_modes_E)syncMode);
    mc_spi_setRequestedBusMode((mc_spi_bus_modes_E)busMode);
    mc_spi_setRequestedSampleMode((mc_spi_sample_modes_E)sampleMode);
    
    /* Open the SPI port using the settings we just set */
    mc_spi_open();
}

void io_spi_openCS(MC_PIN_E csPin)
{
    MC_pin_setDirection(csPin, MC_PIN_OUTPUT);
    //make sure CS starts high
    MC_GPIO_write(csPin, MC_PIN_HIGH);
}

void io_spi_read(unsigned char * data_in, unsigned int data_len)
{
    int i;
    for(i = 0; i < data_len; i++)
    {
        data_in[i] = mc_spi_readChar();
    }
}

void io_spi_write(unsigned char * data_out, unsigned int data_len)
{
    int i;
    for(i = 0; i < data_len; i++)
    {
        mc_spi_writeChar(data_out[i]);
    }
}

void io_spi_toggleCSLow(MC_PIN_E csPin)
{
    MC_GPIO_write(csPin, MC_PIN_LOW);
}

void io_spi_toggleCSHigh(MC_PIN_E csPin)
{
    MC_GPIO_write(csPin, MC_PIN_HIGH);
}

void io_spi_close()
{
    mc_spi_close();
}