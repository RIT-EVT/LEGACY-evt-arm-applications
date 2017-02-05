/*
 * File:    IO_UART.c
 * Created: 01/10/2017
*/

#include "IO_UART.h"

/* ========================================================================
 * Private Structure Definitions
 * ========================================================================
*/

typedef struct RING_BUFFER_S
{
    uint8_t size;
    uint8_t *buffer;
    volatile uint8_t head;
    volatile uint8_t tail;
} RING_BUFFER_S;

/* ========================================================================
 * Private Module Variables
 * ========================================================================
*/

RING_BUFFER_S tx_buffer1;
RING_BUFFER_S rx_buffer1;
RING_BUFFER_S tx_buffer2;
RING_BUFFER_S rx_buffer2;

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

/* Creates a ring buffer to store data in from hardware registers. */
void initRingBuffer(RING_BUFFER_S *rb, uint16_t size);
{
    static uint8_t _rbmem[size];

    rb->head = 0;
    rb->tail = 0;
    rb->buffer = *_rbmem;
    rb->num_elements = size;

}

/* ========================================================================
 * Module Function Definitions
 * ========================================================================
*/

/* Opens a Serial communication port. */
void IO_UART_initUART(IO_UART_PORT_E port, IO_UART_BAUD_E baud)
{
    MC_UART_CHANNEL channel;
    /* Pass the port along for the UART channel. */
    switch (port)
    {
        case IO_UART_PORT1:
        {
            channel = MC_UART_CHANNEL1;
            break;
        }
        case IO_UART_PORT2:
        {
            channel = MC_UART_CHANNEL2;
            break;
        }
    }
    /* Set the baud rate. */
    if (baud == IO_UART_BAUD_DEFAULT)
    {
        /* Use the default baud rate defined by config.h. */
        MC_UART_setBaudRate(UART_BAUDRATE);
    }
    else
    {
        MC_UART_setBaudRate(baud);
    }
    /* Initialize the ring buffers. */
    initRingBuffer(&tx_buffer, RING_BUFFER_SIZE);
    initRingBuffer(&rx_buffer, RING_BUFFER_SIZE);
}


/* Writes an array of data to the Serial port. */
void IO_UART_write(IO_UART_PORT_E port, uint8_t *message, uint8_t size)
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
void IO_UART_printInteger(IO_UART_PORT_E port, uint16_t data)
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
IO_UART_DATA_STATUS_E IO_UART_available(IO_UART_PORT_E port)
{
    IO_UART_DATA_STATUS_E status;

    switch (port)
    {
        case IO_UART_PORT1:
        {
            status = MC_UART_dataReady(MC_UART_CHANNEL1);
            break;
        }
        case IO_UART_PORT2:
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
        return IO_UART_RECEIVE_ERROR;
    }
    else
    {
        return status;
    }
}

