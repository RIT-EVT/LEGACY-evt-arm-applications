#ifndef LTC_h
#define LTC_h
#include <SPI.h>
#include "Arduino.h"
#endif

#include "Arduino_IO.h"


void setup() {
    pinMode(CS, OUTPUT);
    digitalWrite(CS, HIGH);
    Serial.begin(57600);
    SPI.begin();
    SPI.setDataMode(SPI_MODE3);
    SPI.setClockDivider(SPI_CLOCK_DIV16);
    SPI.setBitOrder(MSBFIRST);
}

void loop() {
    byte address = {0x80};
    word dcc;
    byte config[7];
    double cellVoltage[12];
    byte cellVoltRegister[19];
    int temperature[3];
    int cellTempRegister[5];

    int extTemp1;
    int extTemp2;
    int intTemp;

    writeConfig(address, dcc);
    readConfig(address, &config[0]);

    startADConversion();

    readCells(&cellVoltRegister[0], &cellVoltage[0]);
    dischargeCell(&cellVoltage[0], &dcc);
    Serial.print("DCC IS: ");
    Serial.println(dcc);
    readConfig(10000000, &config[0]);
    readTemp(address, &cellTempRegister[0], &temperature[0], &extTemp1, &extTemp2, &intTemp);
    
    delay(1000);
}
