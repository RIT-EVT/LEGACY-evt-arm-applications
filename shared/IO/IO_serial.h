/*
 * File:    IO_UART.h
 * Created: 01/10/2017
 *
 * Find out about how a timeout would interact with task scheduler.
*/

#ifndef IO_UART_H
#define IO_UART_H

/* ========================================================================
 * Public Enumerated Types Definitions
 * ========================================================================
*/

typedef enum IO_UART_PORT_E
{
    IO_UART_PORT1            = 0,
    IO_UART_PORT2            = 1,
    IO_UART_NUM_PORTS        = 2
} IO_UART_PORT_E;

typedef IO_UART_BAUD_E
{
    IO_UART_DEFAULT          = 0,
    IO_UART_BAUD_9600        = 1,
    IO_UART_BAUD_19200       = 2,
    IO_UART_BAUD_38400       = 3,
    IO_UART_BAUD_57600       = 4,
    IO_UART_BAUD_115200      = 5
} IO_UART_BAUD_E;

typedef IO_UART_DATA_STATUS_E
{
    IO_UART_NO_DATA          = 0,
    IO_UART_DATA_AVAILABLE   = 1,
    IO_UART_RECEIVE_ERROR    = 2
} IO_UART_DATA_STATUS_E;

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
 * Postconditions:
 *  - A serial port is opened and the baud rate is set. 
 */
void IO_UART_initUART(IO_UART_PORT_E port, IO_UART_BAUD_E baud);

/* Writes an array of data to the Serial port. 
 * 
 * Arguments:
 *  - port: The Serial port to write to.
 *  - message: An array of 8-bit values.
 */
void IO_UART_write(IO_UART_PORT_E port, uint8_t message[]);

/* Writes an integer to the Serial port as a string.
 *
 * Arguments:
 *  - port: The Serial port to write to.
 *  - data: The integer to convert and write.
 */
void IO_UART_printInteger(IO_UART_PORT_E port, uint16_t data);

/* Determines whether data is being held in the serial port buffer or if an
 * error has occurred in the transmission.
 *
 * Arguments:
 *  - port: The Serial port to check.
 */
IO_UART_DATA_STATUS_E IO_UART_available(IO_UART_PORT_E port);

/* Reads a string from the Serial port.
 *
 * Arguments:
 *  - port: The Serial port to read from.
 *
 * Postconditions:
 *  - A static variable which holds the string is changed.
 */
uint8_t * IO_UART_read(IO_UART_PORT_E port);

/* Change the baud rate of a Serial port.
 * 
 * Arguments:
 *  - port: The Serial port to set.
 *  - baud: The new baud rate. 
 */
void IO_UART_setBaudRate(IO_UART_PORT_E port, IO_UART_BAUD_E baud);

/* Returns the current set baud rate for a Serial port.
 *
 * Arguments:
 *  - port: The Serial port to check.
 */
IO_UART_BAUD_E IO_UART_getBaudRate(IO_UART_PORT_E port);

#endif /* IO_UART_H */