/************************************************
 * File:    Device_MotionModlue.h               *
 * Author:  Braeden Morrison                    *
 * Date:    11/3/16                             *
 *                                              *
 * This is the header file that contains the    *
 * definitions for the MM7150 motion module.    *
 * **********************************************/

#ifndef DEVICE_MOTIONMODULE_H
#define DEVICE_MOTIONMODULE_H

#include<xc.h>
#include<stdint>

enum error_t {
    SUCCESS = 0,
    FAILURE = 1
};

/*--------------Report Structs---------------*/

typedef struct {
    uint16_t wHIDDescLength;        /*0x001E*/
    uint16_t bcdVersion;            /*0x0100*/
    uint16_t wReportDescLength;     /*0x0C8D*/
    uint16_t wReportDescRegister;   /*0x0002*/
    uint16_t wInputRegister;        /*0x0003*/
    uint16_t wMaxInputLength;       /*0x000D*/
    uint16_t wOutputResgister;      /*0x0000*/
    uint16_t wMaxOutputLength;      /*0x0000*/
    uint16_t wCommandRegister;      /*0x0005*/
    uint16_t wDataRegister;         /*0x0006*/
    uint16_t wVendorID;             /*0x04D8*/
    uint16_t wProductID;            /*0x0F01*/
    uint16_t wVersionID;            /*0x7150*/
    uint32_t RESERVED;              /*0x0*/
} MM7150_Descriptor_t;

typedef struct {
    uint8_t ucReportID;
    uint8_t ucConnectionType;
    uint8_t ucReportingState;
    uint8_t ucPowerState;
    uint8_t ucSensorState;
    uint16_t ulReportInterval;
    uint16_t usAccuracy;
    uint16_t Resolution;
    uint16_t ChangeSensitivity;
    int16_t sMaximum;
    int16_t sMinimum;
    uint16_t minimumReportInterval;
    int16_t sensorDesc[6];  /*Initialized to "MCHPSF"
                              Also, it says int16, but
                              it seems like a char[]*/
} MM1750_FeatureReport_t;

typedef struct {
    uint8_t ucReportID;
    uint8_t ucSensorState;
    uint8_t ucEventType;
    int16_t sAccelXValue;
    int16_t sAccelYValue;
    int16_t sAccelZValue;
    uint8_t ucShakeDetectState;
} MM7150_Accelerometer_Report_t;

typedef struct {
    uint8_t ucReportID;
    uint8_t ucSensorState;
    uint8_t ucEventType;
    int16_t sHeadingCompensatedMagneticNorthValue;
    int16_t sFluxXValue;
    int16_t sFluxYValue;
    int16_t sFluxZValue;
} MM7150_Compass_Report_t;

typedef struct {
    uint8_t ucReportID;
    uint8_t ucSensorState;
    uint8_t ucEventType;
    int16_t sGyroXValue;
    int16_t sGyroYValue;
    int16_t sGyroZValue;
    uint8_t ucShakeDetectState;
} MM7150_Gyroscope_Report_t;

typedef struct {
    uint8_t ucReportID;
    uint8_t ucSensorState;
    uint8_t ucEventType;
    int16_t sIncXValue;
    int16_t sIncYValue;
    int16_t sIncZValue;
} MM7150_Inclinometer_Report_t;

typedef struct {
    uint8_t ucReportID;
    uint8_t ucSensorState;
    uint8_t ucEventType;
    int16_t sOriXValue;
    int16_t sOriYValue;
    int16_t sOriZValue;
    int16_t sOriWValue;
} MM7150_Orientation_Report_t;

/*-----------Function Prototypes------------*/

error_t Init();

/*Sensor enable functions*/
error_t Accel_Enable();
error_t Cmp_Enable();
error_t Gyro_Enable();
error_t Inc_Enable();
error_t Ori_Enable();

/*Sensor disable functions*/
error_t Accel_Disable();
error_t Cmp_Disable();
error_t Gyro_Disable();
error_t Inc_Disable();
error_t Ori_Disable();

/*Sensor read functions*/
error_t Accel_Read();
error_t Cmp_Read();
error_t Gyro_Read();
error_t Inc_Read();
error_t Ori_Read();

/*Sensor sensitivity setters*/
error_t Accel_SetSensitivity(uint16_t);
error_t Cmp_SetSensitivity(uint16_t);
error_t Gyro_SetSensitivity(uint16_t);
error_t Inc_SetSensitivity(uint16_t);
error_t Ori_SetSensitivity(uint16_t);

/*Sensor report interval setters*/
error_t Accel_SetReportInterval(uint16_t);
error_t Cmp_SetReportInterval(uint16_t);
error_t Gyro_SetReportInterval(uint16_t);
error_t Inc_SetReportInterval(uint16_t);
error_t Ori_SetReportInterval(uint16_t);

#endif
