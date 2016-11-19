/************************************************
 * File:    Dev_Alt.h                           *
 * Author:  Braeden Morrison <bjm4184>          *
 * Date:    11/3/16                             *
 *                                              *
 * This is the header file that contains the    *
 * definitions for the MPL3115a2 Altimer.       *
 * **********************************************/

#ifndef DEV_ALT_H
#define DEV_ALT_H

#include<xc.h>
#include<stdint>

enum error_t {
    SUCCESS = 0,
    FAILURE = 1
};

/*Struct definitions*/

/*Pressure data struct (Pascals)*/
typedef struct {
    /*18-bit unsigned integer component*/
    /*TODO: rework based on endianess*/
    uint8_t integerMSB;
    uint8_t integerCSB;
    uint8_t integerLSB;

    /*2-bit fraction component*/
    uint8_t fraction;
} Altimeter_PressureData_t;

/*Altitude Data struct (meters)*/
typedef struct {
    /*16-bit signed integer component*/
    int16_t integer;

    /*4-bit fraction component*/
    uint8_t fraction;
} Altimeter_AltitudeData_t;

/*Temperature Data struct (degrees Celsius)*/
typedef struct {
    /*8-bit signed integer component*/
    int8_t integer;

    /*4-bit fraction component*/
    uint8_t fraction;
} Altimeter_TempData_t;

/*Function Prototypes*/

error_t Init();
Altimeter_PressureData_t ReadPressure();
Altimeter_AltitudeData_t ReadAltitude();
Altimeter_TempData_t ReadTemperature();
error_t SetReportPeriod(uint16_t period2power);

#endif
