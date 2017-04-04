/*
 * File:    IO_ADS1158.h
 * Created: 3/31/2017
*/

#ifndef IO_ADS1158_H
#define IO_ADS1158_H

#include "EVT_std_includes.h"

/* ===========================================================================================================================
 * Public precompiler definitions
 * ===========================================================================================================================
*/


/* ===========================================================================================================================
 * Public Enumerated type definitions
 * ===========================================================================================================================
*/


/* ===========================================================================================================================
 * Public Structure definitions
 * ===========================================================================================================================
*/


/* ===========================================================================================================================
 * Public function declarations
 * ===========================================================================================================================
*/

/*
 * It should be noted that on system power-up, if the ADS1158 interface signals are floating or undefined,
 * the interface could wake in an unknown state. This condition is remedied by resetting the interface in
 * three ways: toggle the RESET pin low then high; toggle the CS pin high then low; or hold SCLK inactive
 * for (2^18) + 4096 fCLK cycles.
 *
 * CONFIGURATION GUIDE
 * 
 * Configuration of the ADS1158 involves setting the
 * configuration registers via the SPI interface. After the
 * device is configured for operation, channel data are
 * read from the device through the same SPI interface.
 * The following procedure is recommended to configure
 * the device:
 * 
 * 1. Reset the SPI Interface: Before using the SPI
 * interface, it may be necessary to recover the SPI
 * interface. To reset the interface, set CS high or
 * disable SCLK for 4096 (256) fCLK cycles.
 * 
 * 2. Stop the Converter: Set the START pin low to
 * stop the converter. (I believe this can be done over SPI also)
 * Although not necessary for
 * configuration, this command stops the channel
 * scanning sequence which then points to the first
 * channel after configuration.
 * 
 * 3. Reset the Converter: The reset pin can be
 * pulsed low or a Reset command can be sent.
 * Although not necessary for configuration, reset
 * re-initializes the device into a known state.
 * 
 * 4. Configure the Registers: The registers are
 * configured by writing to them either sequentially
 * or as a group. The user may configure the
 * software in either mode. Any write to the
 * Auto-Scan channel-select registers resets the
 * channel pointer to the channel of highest priority.
 * 
 * 5. Verify Register Data: The register data may be
 * read back for verification of device
 * communications.
 * 
 * 6. Start the Converter: The converter can be
 * started with the START pin or with a Pulse
 * Convert command sent through the interface.
 * 
 * 7. Read Channel Data: The DRDY asserts low
 * when data are ready. The channel data can be
 * read at that time. If DRDY is not used, the
 * updated channel data can be checked by reading
 * the NEW bit in the status byte. The status byte
 * also indicates the origin of the channel data. If
 * the data for a given channel is not read before
 * DRDY asserts low again, the data for that
 * channel is lost and replaced with new channel
 * data.
 *  */

/***********************************************************************************
* Name        : 
* Description : runs a bunch of initialization commands for the ADC
* Pre         : SPI is initialized
* @param      : None
* @return     : ADC is initialized
***********************************************************************************/

#endif 	/* IO_ADS1158_H */