/*
 * File:    IO_serial.h
 * Created: 01/10/2017
*/

#ifndef IO_SERIAL_H
#define IO_SERIAL_H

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