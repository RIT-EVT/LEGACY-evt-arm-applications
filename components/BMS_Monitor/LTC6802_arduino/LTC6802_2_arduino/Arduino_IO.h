//The MIT License (MIT)
//
//Copyright (c) 2014 RIT Electric Vehicle Team 
//
//Permission is hereby granted, free of charge, to any person obtaining a copy
//of this software and associated documentation files (the "Software"), to deal
//in the Software without restriction, including without limitation the rights
//to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
//copies of the Software, and to permit persons to whom the Software is
//furnished to do so, subject to the following conditions:
//
//The above copyright notice and this permission notice shall be included in all
//copies or substantial portions of the Software.


// IMPORTANT:
// If the LTC6802-1 is being used, keep the following line commented out
// #define USE_DASH_2 (0)

#ifndef USE_DASH_2
#define USE_DASH_2
#define ADDRESS (0)
#else
#define ADDRESS (0x80)
#endif

#ifndef LTC_h
#define LTC_h
#include <SPI.h>
#include "Arduino.h"
#endif

// Constants
#define WRITE_CMD (0x01)
#define READ_CMD (0x02)
#define READ_V (0x04)
#define READ_TEMP (0x08)
#define AD_CONVERT (0x10)
#define START_TEMP_AD (0x3E) 
#define CS (10)
#define GPIO_1 (0x00)
#define GPIO_2 (0x00)
#define LEVEL_POLL_MODE (0x00)
#define CELL_10 (0x00)
#define CDC (0x04)
#define MCI ((0x00, 0x00))
#define UNDER_VOLTAGE (3048) //in mV. This is the value that gets sent to the LTC for the under Voltage flags
#define OVER_VOLTAGE (4200) //in mV. This is the value that gets sent to the LTC for the over Voltage flags
#define VOLTAGE_THRESHOLD (12) //in mV. This is the value that gets added to the lowest cell voltage. If any cell is above that value, it will be discharged.
#define NUM_BOARDS (1)
#define NUM_CELLS (6) //number of cells we are monitoring. This should be a total value (needs to be confirmed, may need to handle on a per-board basis)
#define CONFIG_ARR_SIZE (7)
#define VOLTAGE_ARR_SIZE (12)
#define VOLTAGE_REG_SIZE (19)
#define TEMP_ARR_SIZE (3)
#define TEMP_REG_SIZE (5)
#define ONE_SECOND (1000)
#define BAUD_RATE (57600)

#define WRCFG (0x01)


// 
void readTemp(byte* cellTempReg, int* temp, int* exttemp1, int* exttemp2, int* inttemp);

//
void dischargeCell(word* cellV, word* dcc);

//
void writeConfig(word dcc);

//
void readConfig(byte* configRead);

//
void startADConversion();

//
void startADConversion_T();

// 
void storeCells(byte* cellVoltReg, word* cellV);

// Converts voltage from binary to decimal
void interpretCells(word* cellV, int size);

//
void readCells(byte* cellVoltReg, word* cellV);

void writeConfig2(word dcc);
