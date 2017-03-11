/*
 * File:    IO_UART.h
 * Created: 01/10/2017
 *
 * Find out about how a timeout would interact with task scheduler.
*/

#ifndef IO_UART_H
#define IO_UART_H

/* TODO: remove this ASAP */
#include "MC_UART.h"

/* ========================================================================
 * Public Enumerated Types Definitions
 * ========================================================================
*/

typedef enum IO_UART_BAUD_E
{
    IO_UART_DEFAULT          = 0,
    IO_UART_BAUD_9600        = 1,
    IO_UART_BAUD_19200       = 2,
    IO_UART_BAUD_38400       = 3,
    IO_UART_BAUD_57600       = 4,
    IO_UART_BAUD_115200      = 5
} IO_UART_BAUD_E;

typedef enum IO_UART_CHANNEL_E
{
    IO_UART_CHANNEL1,
    IO_UART_CHANNEL2,
    IO_UART_NUM_CHANNELS,
} IO_UART_CHANNEL_E;

typedef enum IO_UART_STATUS_E
{
    IO_UART_OFF         = 0,
    IO_UART_GOOD        = 1,
    IO_UART_DATA_LOST   = 2,
    IO_UART_FRAME_ERROR = 3,
} IO_UART_STATUS_E;

/* ========================================================================
 * Public Function Declarations
 * ========================================================================
*/

/* Opens a Serial communication port. 
 *
 * Arguments:
 *  - port: The Serial port to be opened.
 *  - baud: The baud rate for the Serial port.
 * 
 * Notes:
 *  - The current UART port most be closed before a new one
 *      can be opened.
 */
void IO_UART_initUART(IO_UART_CHANNEL_E port, IO_UART_BAUD_E baud);

/* Closes a UART port.
 *
 * Arguments:
 *  - port: The UART port to close.
 */
void IO_UART_closeUART();

/* Handles the UART state machine.
 * 
 * Notes:
 *  - Reads data into the receive buffer
 *  - Prints data from the transmit buffer
 *  - Updates the status if errors occured
 */
void IO_UART_processState();

/* Reads an array of 'num' bytes from  the UART rx buffer 
 *
 * Returns:
 *  - The number of bytes read from the buffer.
 * 
 * Arguments:
 *  - data: An array to store the data read.
 *  - num: The desired number of bytes to read.
 */
uint8_t IO_UART_readN(uint8_t *data, uint8_t num);

/* Writes an array of 'num' bytes to the UART tx buffer 
 *
 * Returns:
 *  - The number of bytes written to the buffer.
 * 
 * Arguments:
 *  - data: An array of 8-bit values to write.
 *  - num: The desired number of bytes to write.
 */
uint8_t IO_UART_writeN(uint8_t *data, uint8_t num);

/* Writes a hex number to the UART port as a string.
 * Prints in a "0x----" format.
 *
 * Returns:
 *  - 0 on success, -1 on failure.
 *
 * Arguments:
 *  - data: The number to write.
 */
int8_t IO_UART_printHex(uint16_t data);

/* Determines whether data is being held in the serial port buffer or if an
 * error has occurred in the transmission.
 *
 * Arguments:
 *  - port: The Serial port to check.
 */
MC_UART_DATA_STATUS_E IO_UART_available(IO_UART_CHANNEL_E port);

/* Returns the current status of the UART port.
 *
 * Returns:
 *  - An enum representing the current state.
 */
IO_UART_STATUS_E IO_UART_getStatus();

#endif /* IO_UART_H */
