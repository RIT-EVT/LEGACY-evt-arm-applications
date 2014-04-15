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

#ifndef LTC_h
#define LTC_h
#include <SPI.h>
#endif

#include "Arduino_IO.h"

    word dcc;
    byte config[CONFIG_ARR_SIZE];
    word cellVoltage[VOLTAGE_ARR_SIZE];
    byte cellVoltRegister[VOLTAGE_REG_SIZE];
    int temperature[TEMP_ARR_SIZE];
    byte cellTempRegister[TEMP_REG_SIZE];

    int extTemp1;
    int extTemp2;
    int intTemp;

void setup() {
    pinMode(CS, OUTPUT);
    digitalWrite(CS, HIGH);
    Serial.begin(BAUD_RATE);
    SPI.begin();
    SPI.setDataMode(SPI_MODE3);
    SPI.setClockDivider(SPI_CLOCK_DIV16);
    SPI.setBitOrder(MSBFIRST);
}

void loop() {
  
    writeConfig(dcc);
    readConfig(&config[0]);

    startADConversion();

    readCells(&cellVoltRegister[0], &cellVoltage[0]);
    dcc = 0;
    dischargeCell(&cellVoltage[0], &dcc);
    
    readTemp(&cellTempRegister[0], &temperature[0], &extTemp1, &extTemp2, &intTemp);
    Serial.println("Temperature Values: ");
    Serial.println("  Internal TEMPERATURE   (C): " + String(intTemp));
    Serial.println("  External TEMPERATURE 1 (C): " + String(extTemp1));  
    Serial.println("  External TEMPERATURE 2 (C): " + String(extTemp2));
    
    readCells(&cellVoltRegister[0], &cellVoltage[0]);
    dischargeCell(&cellVoltage[0], &dcc);

    
    delay(ONE_SECOND);
}
