/* 
 * File:   SPI.h
 * Author: Derek Gutheil (dkg8689@rit.edu)
 *
 * Created on October 20, 2014, 6:50 PM
 */

#ifndef SPI_DRIVER_H
#define	SPI_DRIVER_H

#include "config.h"
#include <spi.h>

/***********************************************************************************
* Name        : SPIInit
* Description : initializes SPI on the the SPI pins at the SPI setting set in config.h
* Pre         : SPI_SYNC_MODE, SPI_MODE, and SPI_SAMPLE_MODE are set
* @param      : None
* @return     : None
***********************************************************************************/
void SPIInit();

/***********************************************************************************
* Name        : SPIWrite
* Description : Writes a char array onto the SPI bus. The caller needs to handle CS themselves
* Pre         : SPI is initialized
* @param      : data_out: Data to be sent over SPI
*				data_len: Length of data array
* @return     : None
***********************************************************************************/
void SPIWrite(unsigned char * data_out, unsigned int data_len);

/***********************************************************************************
* Name        : SPIRead
* Description : Reads a char array from the SPI bus. The caller needs to handle CS themselves
* Pre         : SPI is initialized
* @param      : data_in: init'ed array to be populated with SPI data
*				data_len: Length of data array to be populated
* @return     : None
***********************************************************************************/
void SPIRead(unsigned char * data_in, unsigned int data_len);

/***********************************************************************************
* Name        : setCS
* Description : Sets the CS bit to the value provided.
*				NOTE: only provide 1 or 0, all other values have undefined behavior
* Pre         : CS pin is set as a digital output
* @param      : digVal: digital value to set CS to
* @return     : None
***********************************************************************************/
void setCS(unsigned int digVal, unsigned char device);


/***********************************************************************************
* Name        : WriteSPI
* Description : Writes a byte on the SPI bus - This function is defined in the included spi.h file
* Pre         : SPI is initialized
* @param      : Data to be sent over SPI, data_out
* @return     : Returns a 0 or 1 -- need to verify this!
***********************************************************************************/
//signed char WriteSPI(unsigned char data_out);

/***********************************************************************************
* Name        : ReadSPI
* Description : Reads a byte from the SPI bus - This function is defined in the included spi.h file
* Pre         : SPI is initialized
* @param      : None
* @return     : Returns an unsigned char of the data that was in the SPI buffer
***********************************************************************************/
//unsigned char ReadSPI(void);

#endif	/* SPI_DRIVER_H */

