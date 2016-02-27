/* 
 * File:   LTC6802-1.h
 * Author: Derek Gutheil dkg8689@rit.edu
 *
 * Created on October 25, 2014, 8:02 PM
 */

#ifndef LTC6802_1_H
#define	LTC6802_1_H

#include "config.h"
#include "SPI_Driver.h"
#include <stdio.h>


// LTC6802-1 commands
#define WRITE_CONFIG_CMD (0x01)
#define READ_CONFIG_CMD (0x02)
#define READ_V (0x04)
#define START_CELL_AD (0x10)
#define START_TEMP_AD (0x30)
#define READ_TEMP (0x08)

// Configuration register constants
#define GPIO_1 (0x00)
#define GPIO_2 (0x00)
#define LEVEL_POLL_MODE (0x00)
#define CELL_10 (0x00)
#define CDC (0x04)
#define MCI ((0x00, 0x00))

// Array sizes
#define CONFIG_ARR_SIZE (6)
#define VOLTAGE_ARR_SIZE (12)
#define VOLTAGE_REG_SIZE (19)
#define TEMP_ARR_SIZE (3)
#define TEMP_REG_SIZE (5)

// Structs for temp and cell voltage storage 
typedef union {
    struct {
        unsigned int Value;
    };
    struct {
        unsigned char char0;
        unsigned char char1;
    };
} cellV;

typedef struct {
    int extTemp1;
    int extTemp2;
    int intTemp;
} temperature_Array;

/******************************External Functions***************************************/

/***********************************************************************************
* Name        : readConfig
* Description : Reads the configuration register from the LTC6802-1
* Pre         : SPI is initialized
* @param      : return array configRead is init'ed and a pointer passed in
* @return     : configRead is populated with the registers from the LTC
***********************************************************************************/
void readConfig(char * configRead);

/***********************************************************************************
* Name        : readCells
* Description : Reads the cell voltage values from the LTC6802-1
* Pre         : SPI is initialized
* @param      : return array cellVoltages is init'ed and a pointer passed in
* @return     : cellVoltages is populated with the cell voltage values from the LTC
***********************************************************************************/
void readCells(cellV * cellVoltages);

/***********************************************************************************
* Name        : readTemp
* Description : Reads the 3 temperature sensor values from the LTC6802-1
* Pre         : SPI is initialized
* @param      : return array Temperatures is init'ed and a pointer passed in
* @return     : Temperatures is populated with the temperature values from the LTC
***********************************************************************************/
void readTemp(temperature_Array Temperatures);

/***********************************************************************************
* Name        : writeConfig
* Description : Writes the configuration register to the LTC6802-1 using the dcc value passed in
* Pre         : SPI is initialized
* @param      : dcc: a short with a binary representation of the cells to be discharged
* @return     : None
***********************************************************************************/
void writeConfig(long dcc);

/***********************************************************************************
* Name        : LTCDemo
* Description : Just a demo of the LTC. Runs discharge LEDs and reads all that can be read so far
* Pre         : serialInit()
* @param      : None
* @return     : None
***********************************************************************************/
void LTCDemo();


/******************************Internal Functions***************************************/
void writeCommand(unsigned char command, unsigned char * data, int length);
void writeCommand2(unsigned char command, unsigned char * data, int length);
void readCommand(unsigned char command, unsigned char * data_return, unsigned int length);
void readCommand2(unsigned char command, unsigned char * data_return, unsigned char * data_return2, unsigned int length);
void writePollCommand(unsigned char command);
void startADConversion();
void startADConversion_T();
void storeCells(unsigned char * cellVoltReg, cellV* cellVoltages);
void interpretCells(cellV * cellVoltages);
void storeTemperatures(unsigned char * temperatureRegisters, temperature_Array temperatures);
void interpretTemperatures(temperature_Array temps);


#endif	/* LTC6802_1_H */

