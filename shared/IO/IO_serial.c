/*
 * File:    IO_serial.c
 * Created: 01/10/2017
*/

#include "serial.h"

/* ========================================================================
 * Private Module Variables
 * ========================================================================
*/

uint8_t transmit_buffer[80] = {};
uint8_t buffer_index;

/* ========================================================================
 * Private Function Definitions
 * ========================================================================
*/

/* Enqueues a character into the transmit buffer. Controls the buffer
 * index variable.
 *
 * Arguments:
 *  - character: The byte to be added to the transmit buffer. 
 */
void queueCharacter(uint8_t character)
{
    /* Need to index variables, one that points to where the next character to
     * print is, and one that points to where to add characters to the buffer.
     * If one overruns the other an error needs to be thrown. */
    static uint8_t buffer_index;


}

/* ========================================================================
 * Module Function Definitions
 * ========================================================================
*/

/* Opens a Serial communication port. */
void IO_serial_initSerial(IO_SERIAL_PORT_E port, IO_SERIAL_BAUD_E baud)
{
    /* Pass the port along for the UART channel. */
    MC_UART_initUART(port);
    /* Set the baud rate. */
    if (baud == IO_SERIAL_BAUD_DEFAULT)
    {
        /* Use the default baud rate defined by config.h. */
        MC_UART_setBaudRate(UART_BAUDRATE);
    }
    else
    {
        MC_UART_setBaudRate(baud);
    }
}


/* Writes an array of data to the Serial port. */
void IO_serial_write(IO_SERIAL_PORT_E port, uint8_t *message, uint8_t size)
{
    for (uint8_t i = 0; i < size; i++)
    {
        MC_UART_writeData(port, *(message+i));
        while (MC_UART_channelBusy(port))
        {
            /* Do nothing. */
            /* Concerned about flow of control.
             * Should be a better way to do this with the task manager. */
        }
    }

}


/* Writes an integer to the Serial port as a string. */
void IO_serial_printInteger(IO_SERIAL_PORT_E port, uint16_t data)
{
    /* Note: Allow for negative numbers? Will we need it? */

    uint8_t i = 0;
    bool is_negative = false;

    /* Case for 0. */
    if (data == 0)
    {
        transmit_buffer[buffer_index] = '0';
        buffer_index++;
    }

    /* For negative numbers. */
    if (num < 0)
    {
        /* Note that data is negative and take magnitude. */
        is_negative = true;
        data = -data;
    }

    /* Individual digits to characters. */
    uint8_t temp[5] = {'\0', '\0', '\0', '\0', '\0'};
    uint8_t remainder;

    while (data != 0)
    {
        remainder = data % 10;
        temp[i] = remainder + '0';
        i++;
        data = data / 10;
    }

    if (is_negative)
    {
        transmit_buffer[buffer_index] = '-';
        buffer_index++;
    }

    /* Now place the reversed string onto the buffer. */
    /* Index is unsigned integer and will rollover to 0xff. */
    while (i != 0xff)
    {
        if (temp[i] == '\0')
        {
            i--;
        }
        else
        {
            transmit_buffer[buffer_index] = temp[i];
            buffer_index++;
            i--;
        }
    }
}

/* Determines whether data is being held in the serial port buffer or if an
 * error has occurred in the transmission. */
IO_SERIAL_DATA_STATUS_E IO_serial_available(IO_SERIAL_PORT_E port)
{
    IO_SERIAL_DATA_STATUS_E status;

    switch (port)
    {
        case IO_SERIAL_PORT1:
        {
            status = MC_UART_dataReady(MC_UART_CHANNEL1);
            break;
        }
        case IO_SERIAL_PORT2:
        {
            status = MC_UART_dataReady(MC_UART_CHANNEL2);
            break;
        }
        default:
        {
            break;
        }
    }

    if (status > 1)
    {
        return IO_SERIAL_RECEIVE_ERROR;
    }
    else
    {
        return status;
    }
}

