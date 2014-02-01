#include <SPI.h>

#define READ_C 0x02
#define WRITE_C 0x01
#define READ_V 0x04
#define ADCONVERT 0x10
#define CS 10
#define numBoards 1


word cell_V[12];
byte result_V[19];
byte Config[7]; // array to hold configuration register values
byte address[numBoards] = {0x80};

//// CONFIGURATION REGISTER VALUES ////////

byte GPIO_2 = 0x00;
byte GPIO_1 = 0x00;
  //Write: 0=GPIO pin pull down on; 1 = GPIO pin pull down off (default)
  //Read: 0=GPIO pin at logic ‘0’; 1 = GPIO pin at logic ‘1’
byte lvl_poll_mode = 0x00; // 1 = lvl polling
byte cell_10 = 0x00; // 1 = cell 10 mode active
byte CDC = 0x04; // comparative duty cycle
word DCC = (0x00,0x00); // discharge cell
word MCI = (0x00,0x00); // mask cell interupt
byte under_v = 10001010; // under voltage
byte over_v = 10110011; // over voltage
byte configuration[6];

word shift_even = (00001111,00000000);
word shift_odd = (00000000,00001111);

void setup(){
  pinMode(CS, OUTPUT);
  digitalWrite(CS, HIGH);
  Serial.begin(9600);
  SPI.begin();
  SPI.setDataMode(SPI_MODE3);
  SPI.setClockDivider(SPI_CLOCK_DIV16);
  SPI.setBitOrder(MSBFIRST);
 
  configuration[0] = GPIO_2 | GPIO_1 | lvl_poll_mode | cell_10 | CDC;
  configuration[1] = byte(DCC & 0x00FF);
  configuration[2] = byte(((DCC & 0x0F00)>>8) | ((MCI<<4)& 0x00F0));
  configuration[3] = byte((MCI>>4) & 0x00FF);
  configuration[4] = under_v;
  configuration[5] = over_v;
}

void loop(){
  Serial.println("WRITE Configuration");
  for(int i = 0;i < 6;i++){
    Serial.print(configuration[i],HEX);
    Serial.print(" ");
  }
  Serial.print("\n");
  
  byte c = B10000000;
  writeConfig(c);
  readConfig(c);
  startADConversion();
  
  digitalWrite(CS, LOW);
  SPI.transfer(c);
  SPI.transfer(READ_V);
  for(int i = 0; i < 19; i++){
    result_V[i] = SPI.transfer(0x00);
  }
  digitalWrite(CS, HIGH);
  
  for(int i = 0; i < 19; i++){
    Serial.print(result_V[i],BIN);
    Serial.print(" ");
  }
  Serial.print("\n");
  
  readCells();
  Serial.println("DCC Before");
  Serial.println(DCC, BIN);
  dischargeCell();
  Serial.println("DCC After");
  Serial.println(DCC, BIN);
  readConfig(10000000);
  delay(1000);
}

void dischargeCell(){
  unsigned int temp=1;
  for(int i=0; i<12; i++){
    if(cell_V[i] > over_v*16*1.5){
      Serial.print("cell ");
      Serial.print(i);
      Serial.println(" over volt");
      DCC |= 1<<i;
    }
    else if(cell_V[i] < over_v*16*1.5){
      Serial.print("cell ");
      Serial.print(i);
      Serial.println(" under volt");
      DCC &= ~(1<<i);      
    }    
   else{} 
  }
}

int writeConfig(byte address){
  digitalWrite(CS, LOW);
//  for(int i=0;i<numBoards;i++){
    SPI.transfer(address);
    SPI.transfer(WRITE_C);
    for(int j = 0; j < 6; j++){
      SPI.transfer(configuration[j]);
    }
    digitalWrite(CS,HIGH);
//  }
}

int readConfig(byte address){
//  for(int i = 0; i < numBoards; i++){  
    digitalWrite(CS, LOW);
    SPI.transfer(address);
    SPI.transfer(READ_C);
    for(int j = 0; j < 6; j++){
      Config[j] = SPI.transfer(0x00);
    }
    digitalWrite(CS, HIGH);
  
    Serial.println("READ Configuration");
    for(int j = 0; j < 7; j++){ 
      Serial.print(Config[j], HEX);
      Serial.print(" ");
    }
    Serial.print("\n");
//  }
}
void startADConversion(){
  digitalWrite(CS, LOW);
  SPI.transfer(ADCONVERT);
  delay(15);
  digitalWrite(CS, HIGH);
}

int interpretCells(){
   for (int i = 0; i<12; i++){
    byte tempreg1 = B00001111;
    cell_V[2*i]= ((result_V[3*i+1] & 0x0F) << 8) | (((word) result_V[3*i]) | 0x0000);
    cell_V[2*i+1]= ((result_V[3*i+2]>>4)&tempreg1, ((result_V[3*i+2]<<4)|((result_V[3*i+1]>>4)&tempreg1)));
    Serial.print("Cell ");
    Serial.print(i);
    Serial.print(": ");
    Serial.println(cell_V[i]*1.5, DEC);
  }
}

int readCells(){
  digitalWrite(CS, LOW);
  SPI.transfer(B10000000);
  SPI.transfer(READ_V);
  for(int i = 0; i < 19; i++){
    result_V[i] = SPI.transfer(0x00);
  }
  digitalWrite(CS, HIGH);
  
  for(int i = 0; i < 19; i++){
    Serial.print(result_V[i],BIN);
    Serial.print(" ");
  }
  Serial.print("\n");
  
  interpretCells();
}
//void loop() {
//  //Set Up
//     // create board addresses
//       for(int i=0; i<numBoards; i++){
//        address[i]= i | 10000000;
//        }
//    // create config reg values
//      //Reg 0
//        byte reg_0= 10000000|GPIO_2<<6|GPIO_1<<5|lvl_poll_mode<<4|cell_10<<3|CDC;
//      //Reg 1
//      //Reg 2
//        
//      //Reg 3
//        byte reg_3 = (MCI >> 4)| (00000000,11111111);          
//      //Reg 4
//        byte reg_4 = under_v;
//      //Reg 5
//        byte reg_5 = over_v;
//        
//        Serial.println("___");
//        //Serial.println(reg_0,BIN);
//        //Serial.println(reg_1,BIN);
//        //Serial.println(reg_2,BIN);        
//        Serial.println(reg_3,BIN);
//        Serial.println(reg_4,BIN);
//        Serial.println(reg_5,BIN);    
//        
//  // Write Configuration 
//  //writeConfig(address);
// 
//  // Read Configuration 
//  //readConfig();
//  // Start A/D Conversion 
//  //startADConversion();
//  //  Read Voltages
//  //readCells();
// 
//}

