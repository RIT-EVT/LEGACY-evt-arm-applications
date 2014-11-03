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

#include "Arduino_IO.h"


void readTemp(byte* cellTempReg, int* temp, int* exttemp1, int* exttemp2, int* inttemp){
    int i;
    digitalWrite(CS, LOW);

    if(0 != ADDRESS)    {
        digitalWrite(CS, LOW);
    	SPI.transfer(ADDRESS);
        delay(15);
        digitalWrite(CS, HIGH);
    }
    
    startADConversion_T(); // Start AD conversion for temperature registers
    digitalWrite(CS, LOW);
    SPI.transfer(READ_TEMP); //send read temp command

    for(i = 0; i < TEMP_REG_SIZE; i++){
      cellTempReg[i]=SPI.transfer(0x00); // send each config register value
      Serial.println("  reg  " + String(i) + ": " + String(cellTempReg[i]));
    }
    digitalWrite(CS,HIGH);

     temp[0]=(((cellTempReg[1]<<8) | cellTempReg[0]) & 0x0FFF);
     temp[1]=((cellTempReg[2]<<4) | (cellTempReg[1]>>4)); 
     temp[2]=(((cellTempReg[4]<<8) | cellTempReg[3]) & 0x0FFF);
     Serial.println(" 12 reg  " + String(0) + ": " + String(temp[0]));
     Serial.println(" 12 reg  " + String(1) + ": " + String(temp[1]));
     Serial.println(" 12 reg  " + String(2) + ": " + String(temp[2]));
    
    *exttemp1=temp[0]*(1.5);
    *exttemp2=temp[1]*(1.5);
    *inttemp=temp[2]*(1.5/8)-273;
    
    Serial.println("  Internal TEMPERATURE   (C): " + String(*inttemp));
    Serial.println("  External TEMPERATURE 1 (C): " + String(*exttemp1));  
    Serial.println("  External TEMPERATURE 2 (C): " + String(*exttemp2));

}
  
void dischargeCell(word* cellV, word* dcc){
    unsigned int temp = 1;
    int i;
    
    //Find the lowest cell
    int lowestCell = 0;// This is assuming that the lowest cell is an actual cell. A better method could check to see that this cell exists before setting it to be the initial lowest
    for (i=0; i < NUM_CELLS; i++)
    {
       if (cellV[i] < cellV[lowestCell])
       {
         lowestCell = i;
       }
    }
    //Serial.println("Lowest cell: " + String(lowestCell) + " Lowest Cell Voltage: " + cellV[lowestCell]);
    //set any cell that is over a threshold away from that cell's voltage to discharge
    for (i=0; i <NUM_CELLS; i++)
    {
       if (cellV[i] >= cellV[lowestCell]+VOLTAGE_THRESHOLD)
       {
         //Serial.println("Discharging cell: " + String(i) + " @ Cell Voltage: " + cellV[i]);
         *dcc |= 1<<i;
       }
    }    
}

void writeConfig(word dcc){
     // writes configuration register values to one board
     int i;
     
     byte configuration[6];
     configuration[0] = GPIO_2 | GPIO_1 | LEVEL_POLL_MODE | CELL_10 | CDC;
     configuration[1] = (byte)(dcc & 0x00FF);
     configuration[2] = (byte)(((dcc & 0x0F00)>>8) | ((MCI<<4)& 0x00F0));
     configuration[3] = (byte)((MCI>>4) & 0x00FF);
     configuration[4] = UNDER_VOLTAGE/24; //This is according to an algorithm shown in page 26 of the datasheet
     configuration[5] = OVER_VOLTAGE/24; //This is according to an algorithm shown in page 26 of the datasheet
    
    digitalWrite(CS, LOW);
//    if(0 != ADDRESS)
//    {
 //   	SPI.transfer(ADDRESS);
 //   }
    SPI.transfer(WRITE_CMD); //send write command

    for(i = 0; i < CONFIG_ARR_SIZE-1; i++){
    	SPI.transfer(configuration[i]); // send each config register value
    }
    digitalWrite(CS,HIGH);
}

void readConfig(byte* configRead){
    int i;
    digitalWrite(CS, LOW);
    if(0 != ADDRESS)
    {
    	SPI.transfer(ADDRESS);
    }
    SPI.transfer(READ_CMD); // read command
    for(i = 0; i < CONFIG_ARR_SIZE-1; i++){
      configRead[i] = SPI.transfer(0x00); // save read config values
    }
    digitalWrite(CS, HIGH);
    Serial.println("READ Configuration"); // print to serial monitor
    for(i = 0; i < CONFIG_ARR_SIZE-1; i++){ 
	Serial.print("Config Reg ");
        Serial.print(i);
        Serial.print(": ");
        Serial.println(configRead[i], HEX);
  }
}

void startADConversion(){
    digitalWrite(CS, LOW);
    SPI.transfer(AD_CONVERT);
    delay(15);
    digitalWrite(CS, HIGH);
}
void startADConversion_T(){   
    digitalWrite(CS, LOW);
    SPI.transfer(START_TEMP_AD);
    delay(15);
    digitalWrite(CS, HIGH);
}

void storeCells(byte* cellVoltReg, word* cellV){ 
    int i, wordcount;
    wordcount = 0;
    // Zeroes the first 4 bits of a word
    word maskLeft = 0xFFF;

    // Loops through 18 registers, doesn't include PEC bytes at end
    for(i = 0; i < VOLTAGE_REG_SIZE-2; i += 3)
    {
	    // Last 4 bits of second byte and all of first byte
	    // First 4 bits of word are zeroed
	    cellV[wordcount] = word(cellVoltReg[i+1], cellVoltReg[i]) & maskLeft;
	    wordcount += 1;

	    // All of third byte and first 4 bits of second byte
	    // 4 zeroes are shift in from the left
	    cellV[wordcount] = word(cellVoltReg[i+2], cellVoltReg[i+1]) >> 4;
	    wordcount += 1;
    }

    interpretCells(cellV, VOLTAGE_ARR_SIZE);
}

// Convert cells to correct voltage 
void interpretCells(word* cellV, int size){
    int i;
    for (i=0; i < size; i++)
    {
        cellV[i] = cellV[i] * 1.5; 
    }
    
    for (i = 0; i < VOLTAGE_ARR_SIZE; i++){
        Serial.println("Cell " + String(i) + ": " + String(cellV[i]) + " mV");
    }
    
}

void readCells(byte* cellVoltReg, word* cellV){
    int i;
    digitalWrite(CS, LOW);
    if(0 != ADDRESS)
    {
    	SPI.transfer(ADDRESS);
    }
    SPI.transfer(READ_V); // read command
    for(i = 0; i < VOLTAGE_REG_SIZE; i++){ // 18 8-bit registers hold 12 12-bit voltage values plus one PEC byte per board
	cellVoltReg[i] = SPI.transfer(0x00); // save read in values to result_V
	// result[0] = Cell 0 ... result[18]= PEC byte
    }
    digitalWrite(CS, HIGH);
    storeCells(cellVoltReg, cellV);
}


void writeConfig2(word dcc){
    //short dcc = 0b1000000100100001;
    digitalWrite(CS, LOW); //pull CSBI low
    SPI.transfer(WRCFG);//Send WRCFG command byte
        
    SPI.transfer(CDC);//Send CFGR0 byte
    SPI.transfer((byte)(dcc & 0x00FF));//Send CFGR1 byte
    SPI.transfer((byte)((dcc & 0x0F00)>>8));//Send CFGR2 byte
    SPI.transfer(0x00);//Send CFGR3 byte
    SPI.transfer(0x00);//Send CFGR4 byte
    SPI.transfer(0x00);//Send CFGR5 byte
    digitalWrite(CS, HIGH); //pull CSBI high
}
