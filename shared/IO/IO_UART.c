/*
 * File:    IO_UART.c
 * Created: 01/10/2017
*/

#include "IO_UART.h"
#include <usart.h>
#include <stdio.h>
/* ========================================================================
 * Private Macro Definitions
 * ========================================================================
*/
#define RING_BUFFER_SIZE (128)
#define UART_BAUDRATE (MC_UART_BAUD_9600)

/* ========================================================================
 * Private Structure Definitions
 * ========================================================================
*/

/* ========================================================================
 * Private Structure Definitions
 * ========================================================================
*/

typedef struct RING_BUFFER_S
{
    uint8_t buffer[RING_BUFFER_SIZE];  /* The buffer to store the data */
    uint8_t elements;               /* Number of elements in the buffer*/
    volatile uint8_t head;          /* Index of the first element */
    volatile uint8_t tail;          /* Index of the last element */
} RING_BUFFER_S;

/* ========================================================================
 * Private Module Variables
 * ========================================================================
*/

IO_UART_STATUS_E UARTStatus = IO_UART_OFF;
MC_UART_CHANNEL_E UARTChannel;

RING_BUFFER_S UARTTxBuffer;
RING_BUFFER_S UARTRxBuffer;

/* ========================================================================
 * Private Function Definitions
 * ========================================================================
*/

/*
 * Enqueues a byte to the back of the ring buffer
 * Returns without modifying the buffer if it's full.
 */
void enqueueByte(RING_BUFFER_S *rb, uint8_t data)
{
    /* If the buffer is full, quit */
    if (rb->elements >= RING_BUFFER_SIZE)
    {
        return;
    }

    /* Otherwise enqueue the data */
    else
    {
        if (rb->tail < RING_BUFFER_SIZE-1)
        {
            /* Increase the tail location and store the data */
            rb->tail += 1;
            rb->buffer[rb->tail] = data;
        }

        else
        {
            /* We've hit the end of the buffer and need to wrap around */
            rb->tail = 0;
            rb->buffer[rb->tail] = data;
        }
        rb->elements += 1;
    }
}

/*
 * Dequeues and returns a byte from the head of the desired ring buffer
 * If there are no bytes to dequeue, returns 0 without changing the buffer
 */
uint8_t dequeueByte(RING_BUFFER_S *rb)
{
    uint8_t retData;
    /* If the buffer is empty, return 0 and quit */
    if (rb->elements == 0)
    {
        return 0;
    }

    /* Otherwise dequeue the data */
    else
    {
        retData = rb->buffer[rb->head];

        if (rb->head < RING_BUFFER_SIZE-1)
        {
            /* Increase the head location and retrieve the data */
            rb->head += 1;
        }

        else
        {
            /* We've hit the end of the buffer and need to wrap around */
            rb->head = 0;
        }
        rb->elements -= 1;
    }
    return retData;
}

void initRingBuffer(RING_BUFFER_S *rb)
{
    rb->head = 0;
    rb->tail = 0;
}

/* ========================================================================
 * Module Function Definitions
 * ========================================================================
*/

/* Opens a Serial communication port. */
void IO_UART_initUART(IO_UART_CHANNEL_E port, IO_UART_BAUD_E baud)
{
    /* Code copied from UART validation*/
    TRISBbits.TRISB6=0;
    TRISBbits.TRISB7=0;
    const unsigned SPBRG=((8000000/9600)/16)-1;
    Open2USART(USART_TX_INT_OFF & USART_RX_INT_OFF & USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX & USART_BRGH_HIGH, SPBRG);
    puts2USART("Welcome to UART!");
    
     UARTChannel = port;

    /* Initialize the ring buffers. */
    initRingBuffer(&UARTTxBuffer);
    initRingBuffer(&UARTRxBuffer);

    UARTStatus = IO_UART_GOOD;
    //printf("Welcome to UART!\n");
#if 0 /* Disable all this code */
    /* TODO: covert IO channels and baud to MC channels and baud */
    /* If the current channel is open, there's nothing we can do. */
    if(MC_UART_isChannelOpen(UARTChannel))
    {
        return;
    }
/* Set the baud rate. */
    if (baud == MC_UART_BAUD_DEFAULT)
    {
        /* Use the default baud rate defined by config.h. */
        MC_UART_setBaudRate(UARTChannel, UART_BAUDRATE);
    }

    else
    {
        MC_UART_setBaudRate(UARTChannel, baud);
    }
    
    /* Initialize the desired UART Channel */
    MC_UART_initUART(port);
   
#endif
}

void IO_UART_closeUART()
{
    /* TODO: make this actually closeUART */
    MC_UART_closeUART(UARTChannel);
}

/* Handles the UART state machine */
void IO_UART_processState()
{
    MC_UART_DATA_STATUS_E rxStat;

    /* See if the selected channel is open */
    if (!MC_UART_isChannelOpen(UARTChannel))
    {
        return;
    }

    /*----------Transmit----------*/

    /* See if there is data to transmit */
    if (UARTTxBuffer.elements)
    {
        /* See if we're free to send data out */
        if (!MC_UART_channelBusy(UARTChannel))
        {
            /* If so, dequeue a byte and send it out */
            MC_UART_writeData(UARTChannel, dequeueByte(&UARTTxBuffer));
        }
    }

    /*----------Receive----------*/

    /* See if there is data to receive */
    rxStat = MC_UART_dataReady(UARTChannel);

    /* If there's no data, quit */
    if (rxStat == MC_UART_NO_DATA)
    {
        return;
    }
            
    /* If there is data and the buffer isn't full, load store it in the RxBuffer */
    else if (rxStat == MC_UART_DATA_READY && UARTRxBuffer.elements != RING_BUFFER_SIZE)
    {
        enqueueByte(&UARTRxBuffer, MC_UART_readData(UARTChannel));
    }

    /* See if there was an overrun error in the UART module */
    else if (rxStat == MC_UART_OVERRUN_ERROR)
    {
        UARTStatus == IO_UART_DATA_LOST;
    }

    /* See if there was a frame error in the UART module */
    else if (rxStat == MC_UART_FRAME_ERROR)
    {
        UARTStatus == IO_UART_FRAME_ERROR;
    }

}

uint8_t IO_UART_readN(uint8_t *data, uint8_t num)
{
    uint8_t i = 0;

    /* while there is data to read and we haven't read 'num' bytes */
    while (UARTRxBuffer.elements && i < num)
    {
        data[i] = dequeueByte(&UARTRxBuffer);
        ++i;
    }

    /* returns the number of bytes read */
    return i;
}

uint8_t IO_UART_writeN(uint8_t *data, uint8_t num)
{
    uint8_t i = 0;

    /* While there is data to write and our buffer isn't full */
    while (UARTTxBuffer.elements < RING_BUFFER_SIZE && i < num)
    {
        enqueueByte(&UARTTxBuffer, data[i]);
        ++i;
    }

    /* returns the number of bytes written */
    return i;
}

/* Writes an hexadecimal number to the Serial port as a string. */
int8_t IO_UART_printHex(uint16_t data)
{

    uint8_t i;                  /* Index variavble */
    uint8_t digit;              /* Temporary variable for a single digit */
    char temp[7] = "0x0000\0";  /* The buffer to hold the resulting string */

    /* If we don't have space for the string return an error */
    if (UARTTxBuffer.elements > RING_BUFFER_SIZE-7)
    {
        return -1;
    }

    /* It's a 16-bit number so we'll need four digits */
    for (i=0; i != 4; ++i)
    {
        /* Isolate the nibble */
        digit = (data >> i) & 0xFF;

        /* see if we need a number or a letter for the digit */
        if (digit < 10)
        {
            digit += '0';
        }

        else
        {
            digit += 'A';
        }

        temp[i] = digit;
    }

    /* Print the data to the buffer and make sure we didn't overflow the buffer */
    if (IO_UART_writeN((uint8_t*)temp, 7) != 7)
    {
        UARTStatus = IO_UART_DATA_LOST;
    }

    return 0;
}

/* Determines whether data is being held in the serial port buffer or if an
 * error has occurred in the transmission. */
IO_UART_STATUS_E IO_UART_getStatus()
{
    return UARTStatus;
}

