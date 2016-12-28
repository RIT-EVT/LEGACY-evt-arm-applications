/*
 * File:    MC_USART.h
 * Created: 11/10/2016
*/

#ifndef MC_USART_H
#define MC_USART_H

#include "EVT_includes.h"
#include <xc.h>

/* ========================================================================
 * Public Enumerated Types Definitions
 * ========================================================================
 */

typedef enum MC_USART_CHANNEL_E
{
    MC_USART_CHANNEL1,
    MC_USART_CHANNEL2,
    MC_USART_NUM_CHANNELS
} MC_USART_CHANNEL_E;

/* ========================================================================
 * Public Structure Types Definitions
 * ========================================================================
 */

typedef struct MC_USART_CONFIG_S
{
    uint8_t tx_interrupt       :1; /* Transmit Interrupt */
    uint8_t rx_interrupt       :1; /* Receive Interrupt */
    uint8_t baud_rate_sel      :1; /* Baud Rate Speed Select */
    uint8_t rx_single          :1; /* Single Reception Mode */
    uint8_t rx_continuous      :1; /* Continuous Reception Mode */
    uint8_t master             :1; /* Master Mode */
    uint8_t nine_bit           :1; /* Nine-Bit Mode */
    uint8_t sync               :1; /* Synchronous Mode */
} MC_USART_CONFIG_S;

/* ========================================================================
 * Public Function Declarations
 * ========================================================================
*/

/* Opens and configures a USART channel by setting the appropriate bits in
 * the special function registers. Currently supports two channels.
 *
 * Arguments:
 *  - channel: The USART channel to be opened.
 * 
 * Returns:
 *  - None.
 *
 * Postconditions:
 *  - Two GPIOs directions are set. 
 */
void MC_USART_openUSART(MC_USART_CHANNEL_E channel);

/* Sends a byte of data to the USART peripheral to be transmitted. If the
 * channel is set up for 9-bit mode, it will also set the additional bit.
 *
 * Arguments:
 *  - channel: The USART channel to be written to.
 *  - data:    The byte to be written to the USART transmit registers.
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
void MC_USART_writeData(MC_USART_CHANNEL_E channel, uint8_t data);

/* Reads data from the USART channel's hardware data buffer.
 * 
 * Arguments:
 *  - channel: The USART channel to be read from.
 *
 * Returns:
 *  - The byte of data received.
 * 
 * Preconditions:
 *  - There is data ready to be read from the peripheral.
 */
uint8_t MC_USART_readData(MC_USART_CHANNEL_E channel);

/* Checks the USART registers to determine if a byte of data has been
 * received.
 * 
 * Arguments:
 *  - channel: The USART channel to check the flag for.
 * 
 * Returns:
 *  - An integer representing the state of the most recently received
 *    transmission. A '1' means a byte is ready to be read, a '0' means there
 *    as not been another transmission, and a negative number signifies an
 *    error in the transmission.
 */
int8_t MC_USART_dataReady(MC_USART_CHANNEL_E channel);

/* Checks the USART channel's hardware register to determine if the channel is
 * busy transmitting or is idle.
 *
 * Arguments:
 *  - channel: The USART channel to check the flag for.
 *
 * Returns:
 *  - A boolean representing whether the channel is busy or idle.
 */
bool MC_USART_channelBusy(MC_USART_CHANNEL_E channel);

/* Checks whether a USART channel is currently open.
 *
 * Arguments:
 *  - channel: The USART channel for which the status is being checked.
 *
 * Returns:
 *  - A boolean representing whether the channel has been opened and
 *    configured or not.
 *
 * Preconditions:
 *  - None.
 */
bool MC_USART_isChannelOpen(MC_USART_CHANNEL_E channel);

/* Checks the configuration mode for a USART channel.
 *
 * Arguments:
 *  - channel: The USART channel to check the configuration of.
 *
 * Returns:
 *  - A packed struct containing status bits for each configuration option.
 *
 * Preconditions:
 *  - None. Assumes channel is open.
 */
MC_USART_CONFIG_S MC_USART_getConfig(MC_USART_CHANNEL_E channel);

/* Enables/disables the interrupt trigger when a byte is transmitted on the
 * USART channel specified.
 *
 * Arguments:
 *  - channel: The USART channel to be configured.
 *  - setting: Bit to enable or disable a feature.
 *
 * Preconditions:
 *  - None.
 */
void MC_USART_setTransmitInterrupt(MC_USART_CHANNEL_E channel, uint8_t setting);

/* Enables/disabled the receive trigger when a byte is received on the USART
 * channel specified.
 *
 * Arguments:
 *  - channel: The USART channel to be configured.
 *  - setting: Bit to enable or disable a feature.
 *
 * Preconditions:
 *  - None.
 */
void MC_USART_setReceiveInterrupt(MC_USART_CHANNEL_E channel, uint8_t setting);

/* Changes the USART channel between High Speed mode and Low Speed mode. 
 *
 * Arguments:
 *  - channel: The USART channel to be configured.
 *  - setting: Bit to enable or disable a feature.
 *
 * Preconditions:
 *  - None.
 */
void MC_USART_setBaudRateSpeedSel(MC_USART_CHANNEL_E channel, uint8_t setting);

/* Changes a USART channel between continuous or single reception modes. 
 *
 * Arguments:
 *  - channel: The USART channel to be configured.
 *  - setting: Bit to enable or disable a feature.
 *
 * Preconditions:
 *  - None.
 */
void MC_USART_setReceptionMode(MC_USART_CHANNEL_E channel, uint8_t channel);

/* Changes the USART channel between master and slave mode. Requires
 * synchronous mode or this setting is ignored. 
 *
 * Arguments:
 *  - channel: The USART channel to be configured.
 *  - setting: Bit to enable or disable a feature.
 *
 * Preconditions:
 *  - None.
 *
 * Postconditions:
 *  - If both Synchronous Mode and Slave Mode are enabled, the channel's
 *    TX GPIO pin is set to as an input. If either mode is disabled, the TX pin
 *    is set as an output.
 */
void MC_USART_setMasterMode(MC_USART_CHANNEL_E channel, uint8_t setting);

/* Changes the USART channel between 8-bit and 9-bit mode. 
 *
 * Arguments:
 *  - channel: The USART channel to be configured.
 *  - setting: Bit to enable or disable a feature.
 *
 * Preconditions:
 *  - None.
 */
void MC_USART_setNineBitMode(MC_USART_CHANNEL_E channel, uint8_t setting);

/* Changes the USART channel between synchronous and aynchronous mode.
 *
 * Arguments:
 *  - channel: The USART channel to be configured.
 *  - setting: Bit to enable or disable a feature.
 *
 * Preconditions:
 *  - None.
 *
 * Postconditions:
 *  - If both Synchronous Mode and Slave Mode are enabled, the channel's
 *    TX GPIO pin is set to as an input. If either mode is disabled, the TX pin
 *    is set as an output.
 */
void MC_USART_setSynchronousMode(MC_USART_CHANNEL_E channel, uint8_t setting);

#endif 	/* MC_USART_H */