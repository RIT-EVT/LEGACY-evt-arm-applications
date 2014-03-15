#ifndef LTC_h
#define LTC_h
#include <SPI.h>
#endif

#include "Arduino_IO.h"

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
    word dcc;
    byte config[CONFIG_ARR_SIZE];
    word cellVoltage[VOLTAGE_ARR_SIZE];
    byte cellVoltRegister[VOLTAGE_REG_SIZE];
    int temperature[TEMP_ARR_SIZE];
    byte cellTempRegister[TEMP_REG_SIZE];

    int extTemp1;
    int extTemp2;
    int intTemp;
    
    writeConfig(dcc);
    readConfig(&config[0]);

    startADConversion();

    readCells(&cellVoltRegister[0], &cellVoltage[0]);
    dcc = 0;
    dischargeCell(&cellVoltage[0], &dcc);
    Serial.print("DCC IS: ");
    Serial.println(dcc,BIN); // in BIN because each bit represents a cell discharging
    startADConversion_T();
    readTemp(&cellTempRegister[0], &temperature[0], &extTemp1, &extTemp2, &intTemp);
    
    //readCells(&cellVoltRegister[0], &cellVoltage[0]);
    //dischargeCell(&cellVoltage[0], &dcc);
    //Serial.print("DCC is: ");
    //Serial.println(dcc,BIN); // in BIN because each bit represents a cell discharging
    
    delay(ONE_SECOND);
}
