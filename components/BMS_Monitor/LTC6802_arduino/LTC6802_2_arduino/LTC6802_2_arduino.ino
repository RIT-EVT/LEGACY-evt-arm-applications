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
    Serial.print("  Internal TEMPERATURE   (C): ");
    Serial.println(*inttemp, DEC);   
    Serial.print("  External TEMPERATURE 1 (C): ");
    Serial.println(*exttemp1, DEC);   
    Serial.print("  External TEMPERATURE 2 (C): ");
    Serial.println(*exttemp2, DEC); 
    
    readCells(&cellVoltRegister[0], &cellVoltage[0]);
    dischargeCell(&cellVoltage[0], &dcc);

    
    delay(ONE_SECOND);
}
