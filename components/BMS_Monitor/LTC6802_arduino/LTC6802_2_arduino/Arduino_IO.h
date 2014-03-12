#ifndef LTC_h
#define LTC_h
#include <SPI.h>
#include "Arduino.h"
#endif

// constants
#define WRITE_CMD (0x01)
#define READ_CMD (0x02)
#define READ_V (0x04)
#define READ_TEMP (0x08)
#define AD_CONVERT (0x10)
#define START_TEMP_AD (0x30)
#define CS (10)
#define GPIO_1 (0x00)
#define GPIO_2 (0x00)
#define LEVEL_POLL_MODE (0x00)
#define CELL_10 (0x00)
#define CDC (0x04)
#define MCI ((0x00, 0x00))
#define UNDER_VOLTAGE (0x7F)
#define OVER_VOLTAGE (0xAF)
#define NUM_BOARDS (1)


// 
void readTemp(byte address, int* cellTempReg, int* temp, int* exttemp1, int* exttemp2, int* inttemp);

//
void dischargeCell(word* cellV, word* dcc);

//
void writeConfig(byte address, word dcc);

//
void readConfig(byte address, byte* configRead);

//
void startADConversion();

// 
void storeCells(byte* cellVoltReg, word* cellV);

// Converts voltage from binary to decimal
void interpretCells(word* cellV, int size);

//
void readCells(byte* cellVoltReg, word* cellV);
