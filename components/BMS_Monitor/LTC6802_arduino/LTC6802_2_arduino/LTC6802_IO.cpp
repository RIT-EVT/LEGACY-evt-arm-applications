#include "Arduino_IO.h"


void readTemp(byte address, int* cellTempReg, int* temp, int* exttemp1, int* exttemp2, int* inttemp){
    int i;
    digitalWrite(CS, LOW);
    SPI.transfer(address); //choose which board to write to
    SPI.transfer(READ_TEMP); //send read temp command

    for(i = 0; i < 5; i++){ // 5 = cellTempReg size
      SPI.transfer(cellTempReg[i]); // send each config register value
    }

    digitalWrite(CS,HIGH);
    temp[0]=(cellTempReg[1] & 0x0F)<<8 | cellTempReg[0]; // 12-bit external temp 1
    temp[1]=(cellTempReg[2]<<4) | cellTempReg[1] >> 4;   // 12-bit external temp 2
    temp[2]=(cellTempReg[4] & 0x0F)<<8 | cellTempReg[3];  // 12-bit internal temp
    
    *exttemp1=temp[0]*(1.5);
    *exttemp2=temp[1]*(1.5);
    *inttemp=temp[2]*(1.5/8)-273; // Celcius
    Serial.print("INTERNAL TEMPERATURE (C): ");
    Serial.println(*inttemp, DEC);
    Serial.print("Temp 2: ");
    Serial.println(temp[2]);
}
  
void dischargeCell(word* cellV, word* dcc){
    unsigned int temp = 1;
    int i;
    for(i = 0; i < 12; i++){
	if(cellV[i] > OVER_VOLTAGE*16*.0015){ //if a cells voltage is greater than the referenced over voltage
	Serial.print("cell ");
	Serial.print(i); // Display to serial monitor that cell is over charged
	Serial.println(" over volt");
	*dcc |= 1<<i; // write corresponding dcc bit high to show it needs to be discharged
    }
    else if(cellV[i] < UNDER_VOLTAGE*16*.0015){//if a cells voltage is less than the referenced under voltage
	Serial.print("cell ");
	Serial.print(i);//Display to serial monitor that cell is under charged
	Serial.println(" under volt");
	*dcc &= ~(1<<i); // fix this?
    }
  }
}

void writeConfig(byte address, word dcc){
     // writes configuration register values to one board
     int i;
     byte configuration[6];
     configuration[0] = GPIO_2 | GPIO_1 | LEVEL_POLL_MODE | CELL_10 | CDC;
     configuration[1] = (byte)(dcc & 0x00FF);
     configuration[2] = (byte)(((dcc & 0x0F00)>>8) | ((MCI<<4)& 0x00F0));
     configuration[3] = (byte)((MCI>>4) & 0x00FF);
     configuration[4] = UNDER_VOLTAGE;
     configuration[5] = OVER_VOLTAGE;
    
    digitalWrite(CS, LOW);
    SPI.transfer(address); //choose which board to write to
    SPI.transfer(WRITE_CMD); //send write command

    for(i = 0; i < 6; i++){
      SPI.transfer(configuration[i]); // send each config register value
    }
    digitalWrite(CS,HIGH);
}

void readConfig(byte address, byte* configRead){
    int i;
    digitalWrite(CS, LOW);
    SPI.transfer(address); // choose board
    SPI.transfer(READ_CMD); // read command
    for(i = 0; i < 6; i++){
      configRead[i] = SPI.transfer(0x00); // save read config values
    }
    digitalWrite(CS, HIGH);
    Serial.println("READ Configuration"); // print to serial monitor
    for(i = 0; i < 6; i++){ 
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
    
    digitalWrite(CS, LOW);
    SPI.transfer(START_TEMP_AD);
    delay(15);
    digitalWrite(CS, HIGH);
}

void storeCells(byte* cellVoltReg, word* cellV){ 
    int i, wordcount;
    wordcount = 0;
    // Zeroes the first 4 bits of a word
    byte maskLeft = 0xFFF;

    for(i = 0; i < 17; i += 3)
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

    for (i = 0; i < 12; i++)
    {
	    Serial.print("Cell ");
        Serial.print(i);
	    Serial.print(": ");
        Serial.println(cellV[i], DEC);
    }

    interpretCells(cellV, 12);
}

// Convert cells to correct voltage 
void interpretCells(word* cellV, int size){
    int i;
    for (i=0; i < size; i++)
    {
        cellV[i] = cellV[i] * 1.5 / 1000; 
    }
}

void readCells(byte* cellVoltReg, word* cellV){
    int i;
    digitalWrite(CS, LOW);
    SPI.transfer(B10000000); // choose board address
    SPI.transfer(READ_V); // read command
    for(i = 0; i < 19; i++){ // 18 8-bit registers hold 12 12-bit voltage values plus one PEC byte per board
	cellVoltReg[i] = SPI.transfer(0x00); // save read in values to result_V
	// result[0] = Cell 0 ... result[18]= PEC byte
    }
    digitalWrite(CS, HIGH);
    storeCells(cellVoltReg, cellV);

    // Convert to correct voltage
    for(i = 0; i < 12; i++)
    {
	cellV[i] = cellV[i] * 1.5 / 1000;
    }
}
