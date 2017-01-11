/*
 * File:    IO_serial.h
 * Created: 01/10/2017
*/

#ifndef IO_SERIAL_H
#define IO_SERIAL_H

/* ========================================================================
 * Public Enumerated Types Definitions
 * ========================================================================
*/

typedef enum IO_SERIAL_PORT_E
{
    IO_SERIAL_PORT1,
    IO_SERIAL_PORT2,
    IO_SERIAL_NUM_PORTS
} IO_SERIAL_PORT_E;

typedef IO_SERIAL_BAUD_E
{
    IO_SERIAL_BAUD_9600,
    IO_SERIAL_BAUD_19200,
    IO_SERIAL_BAUD_38400,
    IO_SERIAL_BAUD_57600,
    IO_SERIAL_BAUD_115200
} IO_SERIAL_BAUD_E;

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
void IO_serial_initSerial(IO_SERIAL_PORT_E port, IO_SERIAL_BAUD_E baud);

/* Writes a string to the Serial port. 
 * 
 * Arguments:
 *  - port: The Serial port to write to.
 *  - message: An array of 8-bit values such as a string.
 */
void IO_serial_write(IO_SERIAL_PORT_E port, uint8_t message[]);

/* Reads a string from the Serial port.
 *
 * Arguments:
 *  - port: The Serial port to read from.
 *
 * Postconditions:
 *  - A static variable which holds the string is changed.
 */
uint8_t * IO_serial_read(IO_SERIAL_PORT_E port);

#endif /* IO_SERIAL_H */