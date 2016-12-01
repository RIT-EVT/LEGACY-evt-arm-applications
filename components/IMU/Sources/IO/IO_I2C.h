/************************************************
 * File:    IO_I2C.h                            *
 * Author:  Braeden Morrison <bjm4184@rit.edu>	*
 * 			John Jenco		 <jcj6110@rit.edu>  *
 * Date:    11/3/16                             *
 *                                              *
 * This is the header file that contains the    *
 * definitions for the I2C protocol.            *
 ************************************************/

#ifndef IO_I2C_H
#define IO_I2C_H

#include<xc.h>
#include "IO.h"

/*Virtual Register Definitions*/

/*I2C status (8-bit)*/
#define IO_I2C_VStat    

/*Address for current transfer (8-bit)*/
#define IO_I2C_VAddr    

/*Holds the Rx/Tx buffer pointer (8-bit)*/
#define IO_I2C_VBuff    

/*Length of current transfer (16-bit)*/
#define IO_I2C_VLen

/*Number of bytes written during an operation*/
#define IO_I2C_VNumWritten

/*Number of bytes read during an operation*/
#define IO_I2C_VNumRead


#define False false
#define True true

typedef enum IO_I2C_STATE_E {
    IO_I2C_INITIALIZE = 1,
    IO_I2C_DEQUEUE_TRB = 2,
    IO_I2C_CHECK_TX_ACK = 3,
    IO_I2C_TRANSFER_READ = 4,
    IO_I2C_TRANSFER_WRITE = 5,
    IO_I2C_IDLE = 6,
    IO_I2C_NUM_STATES
} IO_I2C_STATE;

typedef struct IO_I2C_TRB {
    uint16_t address;
    uint8_t length;
    uint8_t *pbuffer;
} IO_I2C_TRB;

/*Function Prototypes*/

int IO_I2C_Init();
int IO_I2C_Read(uint8_t addr, void *buf, uint16_t len);
int IO_I2C_Write(uint8_t addr, void *buf, uint16_t len);
void IO_I2C_stateMachine();
void IO_I2C_processState();
void IO_I2C_exitState();
void IO_I2C_init();


#endif
