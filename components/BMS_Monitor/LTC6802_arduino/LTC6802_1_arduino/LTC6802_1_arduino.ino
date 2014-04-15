////The MIT License (MIT)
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

#include <SPI.h>

#define READ_C 0x02
#define WRITE_C 0x01
#define READ_V 0x04
#define Read_Temp 0x08
#define Start_Temp_AD 0x30 //internal and 2 external temps
#define ADCONVERT 0x10
#define CS 10
#define numBoards 1 // total number of boards being used

double cell_V[12];
int temperature[3];
byte result_V[19]; // register values of cell voltages
int result_T[5];// register values of cell temps
byte Config_Read[7]; // array which holds config values being read,
                     // used to test if writeconfig is working
unsigned int exttemp1; // ext temp 1 in Celcius
unsigned int exttemp2; // ext temp 2 in Celcius
unsigned int inttemp;  // int temp   in Celcius

//// CONFIGURATION REGISTER VALUES ////////////////////////////////////////////////////

byte GPIO_2 = 0x00;
byte GPIO_1 = 0x00;
  //Write: 0=GPIO pin pull down on; 1 = GPIO pin pull down off (default)
  //Read: 0=GPIO pin at logic ‘0’; 1 = GPIO pin at logic ‘1’
  
byte lvl_poll_mode = 0x00; // 1 = lvl polling
byte cell_10 = 0x00; // 1 = cell 10 mode active
byte CDC = 0x04; // comparative duty cycle
word DCC;               // 12 bits -- 12 cells
                        // 0=turn off shorting switch for cell ‘x’ (default)
                        // 1=turn on shorting switchdischarge cell
                        
word MCI = (0x00,0x00); // 12 bits mask cell interupt
                        // 0=enable interrupts for cell ‘x’ (default) 
                        // 1=turn off interrupts and clear flags for cell ‘x’

byte under_v = 0x7F; // this is a comparison value, 
                         // this number times .024 is the
                         // referenced under voltage (in volts)
                         // 3.08V  ---> 0x7F
                         
byte over_v = 0xAF; // this is a comparison value, 
                        // this number times .024 is the
                        // referenced over voltage (in volts)
                        // 4.2V --> 0xAF
                        
byte configuration[6]; // array that holds each of the above config values

///////////////////////////////////////////////////////////////////////////////////////                        


word shift_even = (00001111,00000000); // used for bit shifting
word shift_odd = (00000000,00001111);  // used for bit shifting

void setup(){
  pinMode(CS, OUTPUT);
  digitalWrite(CS, HIGH);
  Serial.begin(57600);
  SPI.begin();
  SPI.setDataMode(SPI_MODE3);
  SPI.setClockDivider(SPI_CLOCK_DIV16);
  SPI.setBitOrder(MSBFIRST);
 
 // Create config array
 // configuration[0] == Config Register 0 (6 registers total)
  configuration[0] = GPIO_2 | GPIO_1 | lvl_poll_mode | cell_10 | CDC;
  configuration[1] = byte(DCC & 0x00FF);				//0x00FF
  configuration[2] = byte(((DCC & 0x0F00)>>8) | ((MCI<<4)& 0x00F0));
  configuration[3] = byte((MCI>>4) & 0x00FF);
  configuration[4] = under_v;
  configuration[5] = over_v;
}

void loop(){
  writeConfig(); 	// write config to board
  readConfig(); 		// confirm config
  
  startADConversion();		// Init ADC
  
  readCells();
  dischargeCell();
  Serial.print("DCC IS: ");
  Serial.println(DCC);
  readtemp();
  //debug();
  
  delay(1000);
}
void readtemp(){
    digitalWrite(CS, LOW);
    SPI.transfer(Read_Temp); //send read temp command
    for(int j = 0; j < 5; j++){
      SPI.transfer(result_T[j]); // send each config register value
    }
    digitalWrite(CS,HIGH);
    temperature[0]=(result_T[1] & 0x0F)<<8 | result_T[0]; // 12-bit external temp 1
    temperature[1]=(result_T[2]<<4) | result_T[1] >> 4;   // 12-bit external temp 2
    temperature[2]=(result_T[4] & 0x0F)<<8 | result_T[3];  // 12-bit internal temp
    
    exttemp1=temperature[0]*(1.5);
    exttemp2=temperature[1]*(1.5);
    inttemp=temperature[2]*(1.5/8)-273; // Celcius
    Serial.print("INTERNAL TEMPERATURE (C): ");
    Serial.println(inttemp,DEC);
    Serial.print("Temp 2: ");
    Serial.println(temperature[2]);
}
  
void dischargeCell(){
  double lowest = cell_V[0];
  int lowest_cell;
  
  for(int i=0; i<12; i++){
    
    if (i != 0 && cell_V[i] > lowest){   // As function loops through cells, updates what is the lowest cell is. 
     lowest = cell_V[i];
     lowest_cell = i;
    }
     
    if(cell_V[i] > over_v*16*.0015){ //if a cells voltage is greater than the referenced over voltage
      Serial.print("cell ");
      Serial.print(i); // Display to serial monitor that cell is over charged
      Serial.println(" over volt");
      DCC |= 1<<i; // write corresponding dcc bit high to show it needs to be discharged
    }
    else if(cell_V[i] < under_v*16*.0015){//if a cells voltage is less than the referenced under voltage
      Serial.print("cell ");
      Serial.print(i);//Display to serial monitor that cell is under charged
      Serial.println(" under volt");
      DCC &= ~(1<<i); // fix this?     
    }    
   else{} 
  }
  Serial.print("Lowest Cell: "); //prints which cell has the lowest voltage
  Serial.println(lowest_cell);
  Serial.println();
}

void writeConfig(){ // writes configuration register values to one board
      configuration[0] = GPIO_2 | GPIO_1 | lvl_poll_mode | cell_10 | CDC;
      configuration[1] = byte(DCC & 0x00FF);								//0x00FF
      configuration[2] = byte(((DCC & 0x0F00)>>8) | ((MCI<<4)& 0x00F0));
      configuration[3] = byte((MCI>>4) & 0x00FF);
      configuration[4] = under_v;
      configuration[5] = over_v;
    
    digitalWrite(CS, LOW);
    SPI.transfer(WRITE_C); //send write command
    for(int j = 0; j < 6; j++){
      SPI.transfer(configuration[j]); // send each config register value
    }
    digitalWrite(CS,HIGH);
}

void readConfig(){  
  digitalWrite(CS, LOW);
  SPI.transfer(READ_C); // read command
  for(int j = 0; j < 6; j++){
      Config_Read[j] = SPI.transfer(0x00); // save read config values
  }
  digitalWrite(CS, HIGH);
    
  Serial.println("READ Configuration"); // print to serial monitor
  for(int j = 0; j < 6; j++){ 
    Serial.print("Config Reg ");
    Serial.print(j);
    Serial.print(": ");
    Serial.println(Config_Read[j], HEX);
  }
}

void startADConversion(){ // neads to be started before reading cell voltages
  digitalWrite(CS, LOW);
  SPI.transfer(ADCONVERT);
  delay(15);
  digitalWrite(CS, HIGH);
  
  digitalWrite(CS, LOW);
  SPI.transfer(Start_Temp_AD);
  delay(15);
  digitalWrite(CS, HIGH);
}

int interpretCells(){ // logic used to convert read in voltage levels to
                      // a decimal value in volts
                       // CALLED INSIDE OF READCELLS
   for (int i = 0; i<12; i++){
    byte tempreg1 = B00001111;
    cell_V[2*i]= ((result_V[3*i+1] & 0x0F) << 8) | (((word) result_V[3*i]) | 0x0000);
    cell_V[2*i+1]= ((result_V[3*i+2]>>4)&tempreg1, ((result_V[3*i+2]<<4)|((result_V[3*i+1]>>4)&tempreg1)));
    cell_V[i] = cell_V[i] * 1.5 / 1000;
  Serial.println("Cell Voltages: ");
  for (int i = 0; i<12; i++){
    Serial.print("Cell ");
    Serial.print(i);
    Serial.print(": ");
    Serial.println(cell_V[i], DEC);
  }
  }
}
void debug()
{

}

int readCells(){
  digitalWrite(CS, LOW); 
  SPI.transfer(READ_V); // read command
  for(int i = 0; i < 19; i++){ // 18 8-bit registers hold 12 12-bit voltage values plus one PEC byte per board
    result_V[i] = SPI.transfer(0x00); // save read in values to result_V
                                      // result[0] = Cell 0 ... result[18]= PEC byte
  }
  digitalWrite(CS, HIGH);
  interpretCells(); //call interpret cells to convert results to a readable decimal voltage value
  //results printed interpret cells
}

