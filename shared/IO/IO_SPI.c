/*
 * File:    IO_SPI.c
 * Created: 3/24/2017
*/

#include "MC_SPI.h"
#include "MC_board.h"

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

void IO_SPI_init()
{
    MC_pin_setDirection(MC_BOARD_CS_ADC, MC_PIN_OUTPUT);
    MC_pin_setDirection(MC_BOARD_CS_P, MC_PIN_OUTPUT);

    //make sure CSs start high
    MC_GPIO_write(MC_BOARD_CS_ADC, MC_PIN_HIGH);
    MC_GPIO_write(MC_BOARD_CS_P, MC_PIN_HIGH);
    
    //Should be calls to the MC layer
    CloseSPI(); //make sure nothing else has the SPI in use
    OpenSPI(SPI_SYNC_MODE, SPI_MODE, SPI_SAMPLE_MODE); // init SPI with parameters from config.h


    //ADC Specific stuff
    TRISB4 = 0; //Set RB4 to output (start pin)
    ANSEL4 = 0; //set AN4 (RA5) to 0 in order to make it a digital input
    TRISA5 = 1; //Set RA5 to input (!DRDY)
    TRISB6 = 0; //Set RB6 to output (!RESET)
}