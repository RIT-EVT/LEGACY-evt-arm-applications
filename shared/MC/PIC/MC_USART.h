/*
 * File:    MC_USART.h
 * Created: 11/10/2016
*/

#ifndef MC_USART_H
#define MC_USART_H

#include "EVT_includes.h"
#include <xc.h>

/* Calculation of Byte in SPBRG Register. 
 * See Section 18.3 of PIC18F datasheet.
*/
#define CALC_SPBRG(baud, freq)       ((freq/baud)/16)-1

/* ========================================================================
 * AND Masks for USART Config
 * ========================================================================
 *
 * Note: When setting up a configuration for USART, use all 8 of the bit-masks
 *       as the default when using logical-ANDs is for the bit to be enabled.
*/
#define USART_TX_INT_ON         0b11111111  /* Transmit interrupt on */
#define USART_TX_INT_OFF        0b01111111  /* Transmit interrupt off */

#define USART_RX_INT_ON         0b11111111  /* Receive interrupt on */
#define USART_RX_INT_OFF        0b10111111  /* Receive interrupt off */

#define USART_ADDEN_ON          0b11111111  /* Enables address detection */
#define USART_ADDEN_OFF         0b11011111  /* Disables address detection */

#define USART_BRGH_HIGH         0b11111111  /* High baud rate */
#define USART_BRGH_LOW          0b11101111  /* Low baud rate */

#define USART_CONT_RX           0b11111111  /* Continuous reception */
#define USART_SINGLE_RX         0b11110111  /* Single reception */

#define USART_SYNC_MASTER       0b11111111  /* Synchrounous master mode */
#define USART_SYNC_SLAVE        0b11111011  /* Synchrounous slave mode */

#define USART_NINE_BIT          0b11111111  /* 9-bit data */
#define USART_EIGHT_BIT         0b11111101  /* 8-bit data */

#define USART_SYNCH_MODE        0b11111111  /* Synchronous mode */
#define USART_ASYNCH_MODE       0b11111110  /* Asynchronous mode */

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
 * Public Function Declarations
 * ========================================================================
*/

/* Opens and configures a USART channel by setting the appropriate bits in
 * the special function registers. Currently supports two channels.
 *
 * Arguments:
 *  - channel: The USART channel to be opened.
 *  - config:  A byte containing bits for setting of configuration hardware
 *             registers for USART peripherals.
 * 
 * Returns:
 *  - None.
 *
 * Postconditions:
 *  - Two GPIOs directions are set. 
 */
void MC_USART_openUSART(MC_USART_CHANNEL_E channel, uint8_t config);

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
void MC_USART_writeData(MC_USART_CHANNEL_E channel, MC_USART_TX_S tx_data);

/* Reads data from the USART channel's hardware data buffer.
 * 
 * Arguments:
 *  - channel: The USART channel to be read from.
 *  - *data: A reference to the variable at which the received byte is stored.
 * 
 * Returns:
 *  - The error state of the transmission.
 * 
 * Preconditions:
 *  - There is data ready to be read from the peripheral.
 *
 * Postconditions:
 *  - The value of the argument data is written to with the value of the byte
 *    received.
 */
int MC_USART_readData(MC_USART_CHANNEL_E channel, uint8_t *data);

/* Checks the USART registers to determine if a byte of data has been
 * received.
 * 
 * Arguments:
 *  - channel: The USART channel to check the flag for.
 * 
 * Returns:
 *  - A boolean representing whether data is ready to be read from the USART
 *    peripheral.
 */
bool MC_USART_dataReady(MC_USART_CHANNEL_E channel);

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
bool MC_USART_channelOpen(MC_USART_CHANNEL_E channel);

#endif 	/* MC_USART_H */