/*
 * File:    MC_UART.h
 * Created: 11/10/2016
*/

#ifndef MC_UART_H
#define MC_UART_H

#include "EVT_includes.h"
#include <xc.h>

/* ========================================================================
 * Public Enumerated Types Definitions
 * ========================================================================
 */

typedef enum MC_UART_CHANNEL_E
{
    MC_UART_CHANNEL1,
    MC_UART_CHANNEL2,
    MC_UART_NUM_CHANNELS
} MC_UART_CHANNEL_E;

/* ========================================================================
 * Public Function Declarations
 * ========================================================================
*/

/* Opens and configures a UART channel by setting the appropriate bits in
 * the special function registers. Currently supports two channels.
 *
 * Arguments:
 *  - channel: The UART channel to be opened.
 * 
 * Returns:
 *  - None.
 *
 * Postconditions:
 *  - Two GPIOs directions are set. 
 */
void MC_UART_initUART(MC_UART_CHANNEL_E channel);

/* Sends a byte of data to the UART peripheral to be transmitted. If the
 * channel is set up for 9-bit mode, it will also set the additional bit.
 *
 * Arguments:
 *  - channel: The UART channel to be written to.
 *  - data:    The byte to be written to the UART transmit registers.
 *
 * Returns:
 *  - None.
 *
 * Preconditions:
 *  - None. Function currently assumes configuration for 8-bit mode.
 *
 * Postconditions:
 *  - TXREG for the specified channel is written to.
*/
void MC_UART_writeData(MC_UART_CHANNEL_E channel, uint8_t data);

/* Reads data from the UART channel's hardware data buffer.
 * 
 * Arguments:
 *  - channel: The UART channel to be read from.
 *
 * Returns:
 *  - The byte of data received.
 * 
 * Preconditions:
 *  - There is data ready to be read from the peripheral.
 */
uint8_t MC_UART_readData(MC_UART_CHANNEL_E channel);

/* Checks the UART registers to determine if a byte of data has been
 * received.
 * 
 * Arguments:
 *  - channel: The UART channel to check the flag for.
 * 
 * Returns:
 *  - An integer representing the state of the most recently received
 *    transmission. A '1' means a byte is ready to be read, a '0' means there
 *    as not been another transmission, and a negative number signifies an
 *    error in the transmission.
 */
int8_t MC_UART_dataReady(MC_UART_CHANNEL_E channel);

/* Checks the UART channel's hardware register to determine if the channel is
 * busy transmitting or is idle.
 *
 * Arguments:
 *  - channel: The UART channel to check the flag for.
 *
 * Returns:
 *  - A boolean representing whether the channel is busy or idle.
 */
bool MC_UART_channelBusy(MC_UART_CHANNEL_E channel);

/* Checks whether a UART channel is currently open.
 *
 * Arguments:
 *  - channel: The UART channel for which the status is being checked.
 *
 * Returns:
 *  - A boolean representing whether the channel has been opened and
 *    configured or not.
 *
 * Preconditions:
 *  - None.
 */
bool MC_UART_isChannelOpen(MC_UART_CHANNEL_E channel);

/* Enables the interrupt trigger when a byte is transmitted on the
 * UART channel specified.
 *
 * Arguments:
 *  - channel: The UART channel to be configured.
 *
 * Preconditions:
 *  - None.
 */
void MC_UART_setTransmitInterrupt(MC_UART_CHANNEL_E channel);

/* Checks if the interrupt trigger for a transmission on a given UART channel
 * is set.
 *
 * Arguments:
 *  - channel: The UART channel to be checked.
 *
 * Preconditions:
 *  - None.
 */
bool MC_UART_getTransmitInterrupt(MC_UART_CHANNEL_E channel);

/* Enables the interrupt trigger when a byte is received on the UART
 * channel specified.
 *
 * Arguments:
 *  - channel: The UART channel to be configured.
 *
 * Preconditions:
 *  - None.
 */
void MC_UART_setReceiveInterrupt(MC_UART_CHANNEL_E channel);

/* Checks if the interrupt trigger for a received byte on a UART channel is
 * set.
 *
 * Arguments:
 *  - channel: The UART channel to be checked.
 * 
 * Preconditions:
 *  - None.
 */
bool MC_UART_getReceiveInterrupt(MC_UART_CHANNEL_E channel);

/* Changes the UART channel between High Speed mode and Low Speed mode. 
 *
 * Arguments:
 *  - channel: The UART channel to be configured.
 *  - setting: Bit to enable or disable a feature.
 *
 * Preconditions:
 *  - None.
 */
void MC_UART_setBaudRateSpeedSel(MC_UART_CHANNEL_E channel, uint8_t setting);

/* Changes the UART channel between 8-bit and 9-bit mode. 
 *
 * Arguments:
 *  - channel: The UART channel to be configured.
 *  - setting: Bit to enable or disable a feature.
 *
 * Preconditions:
 *  - None.
 */
void MC_UART_setNineBitMode(MC_UART_CHANNEL_E channel, uint8_t setting);

#endif 	/* MC_UART_H */