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
    }
    digitalWrite(CS,HIGH);
       
    Serial.println("Temperature Register Values: ");
    //Serial.print("    PEC: ");    //used for debugging, must be taken in with each read command
    //Serial.println(cellTempReg[5],BIN);
    Serial.print("  Reg 4: ");
    Serial.println(cellTempReg[4],BIN);
    Serial.print("  Reg 3: ");
    Serial.println(cellTempReg[3],BIN);
    Serial.print("  Reg 2: ");
    Serial.println(cellTempReg[2],BIN);
    Serial.print("  Reg 1: ");
    Serial.println(cellTempReg[1],BIN);
    Serial.print("  Reg 0: ");
    Serial.println(cellTempReg[0],BIN); 
        
     temp[0]=(((cellTempReg[1]<<8) | cellTempReg[0]) & 0x0FFF);
     temp[1]=((cellTempReg[2]<<4) | (cellTempReg[1]>>4)); 
     temp[2]=(((cellTempReg[4]<<8) | cellTempReg[3]) & 0x0FFF); 
    
    Serial.print("  Temp[0](ExtTemp1): ");
    Serial.println(temp[0],BIN);
    Serial.print("  Temp[1](ExtTemp2): ");
    Serial.println(temp[1],BIN);
    Serial.print("  Temp[2](IntTemp): ");
    Serial.println(temp[2],BIN); 
    
    *exttemp1=temp[0]*(1.5)-273;
    *exttemp2=temp[1]*(1.5)-273;
    *inttemp=temp[2]*(1.5/8)-273; 
    
    Serial.println("Actual Temperature Values: ");
    Serial.print("  Internal TEMPERATURE   (C): ");
    Serial.println(*inttemp, DEC);   
    Serial.print("  External TEMPERATURE 1 (C): ");
    Serial.println(*exttemp1, DEC);   
    Serial.print("  External TEMPERATURE 2 (C): ");
    Serial.println(*exttemp2, DEC); 

}
  
void dischargeCell(word* cellV, word* dcc){
    unsigned int temp = 1;
    int i;
    for(i = 0; i < VOLTAGE_ARR_SIZE; i++){
	if(cellV[i] > OVER_VOLTAGE){ //if a cells voltage is greater than the referenced over voltage
	Serial.print("cell ");
	Serial.print(i); // Display to serial monitor that cell is over charged
	Serial.println(" over volt");
	*dcc |= 1<<i; // write corresponding dcc bit high to show it needs to be discharged
    }
    else if(cellV[i] < UNDER_VOLTAGE){//if a cells voltage is less than the referenced under voltage
	Serial.print("cell ");
	Serial.print(i);//Display to serial monitor that cell is under charged
	Serial.println(" under volt");
	*dcc &= ~(1<<i); // fix this?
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
     configuration[4] = UNDER_VOLTAGE;
     configuration[5] = OVER_VOLTAGE;
    
    digitalWrite(CS, LOW);
    if(0 != ADDRESS)
    {
    	SPI.transfer(ADDRESS);
    }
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
    Serial.println("AD Conv Temp ON");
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
