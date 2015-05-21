/*
 * File:   CANDriver.c
 * Author: Wheeler
 *
 * Created on November 6, 2014, 8:40 PM
 */

#include "CANDriver.h"

void CANInit(unsigned char useAltCAN){
    if(useAltCAN == 0){
        TRISBbits.TRISB2 = TRIS_WRITE;
        LATBbits.LATB2 = TRIS_WRITE;

        TRISBbits.TRISB3 = TRIS_READ;
        LATBbits.LATB3 = TRIS_READ;
    }
    else{
        TRISCbits.TRISC6 = TRIS_WRITE;
        LATCbits.LATC6 = TRIS_WRITE;

        TRISCbits.TRISC7 = TRIS_READ;
        LATCbits.LATC7 = TRIS_READ;
    }

    PIE3 = 0;
    PIR3 = 0;

    //Enable both recieve buffer interrupts
    //look up page 434 of the data sheet
    PIE5bits.RXB1IE = 1;
    PIE5bits.RXB0IE = 1;

    PIE5bits.TXB0IE = 1;

    CANCONbits.REQOP = CONFIG_MODE;  /*Set Configuration Mode i.e. CANCON = '10XXXXXX'*/
    while(CANSTATbits.OPMODE != CONFIG_MODE){
        /* Wait until config mode is set */
    }


    BRGCON1bits.BRP = BAUD_RATE_PRESCALER;
    BRGCON1bits.SJW = SYNC_JUMP_WIDTH -1;

    BRGCON2bits.SEG2PHTS = PHASE_SEGMENT_2_SELECT;
    BRGCON2bits.SAM = NUM_SAMPLES;
    BRGCON2bits.SEG1PH = PHASE_SEGMENT_1 -1;
    BRGCON2bits.PRSEG = PROPOGATION_SEGMENT -1;

    BRGCON3bits.WAKDIS = WAKE_UP_DISABLED;
    BRGCON3bits.WAKFIL = WAKE_UP_FILTER;
    BRGCON3bits.SEG2PH = PHASE_SEGMENT_2 -1;

    CIOCONbits.CLKSEL = 1;

    ECANCONbits.MDSEL = LEGACY_MODE;

    /* Initialize RBX0CON*/
    //Turn the mask/filter on. 
    //This is needed to stop the the recieve buffer from picking up the transmit's messages
    RXB0CONbits.RXM1 = 0;
    RXB0CONbits.RXM0 = 1;
    RXB0CONbits.RB0DBEN = 0;
    //set the mask to 0 to see everything on the bus
    RXM0SIDH = 0x00;
    RXM0SIDLbits.SID = 0x00;

    /* Initialize RBX1CON */
    RXB1CONbits.RXM1 = 0;
    RXB1CONbits.RXM0 = 1;
    RXB1CONbits.FILHIT2 = 000;  /* same filter as RXB0CON */
    RXM1SIDH = 0x00;
    RXM1SIDLbits.SID = 0x00;

    /* Return to normal Mode once all config. registers are set */
    CANCONbits.REQOP = NORMAL_MODE;	/* i.e. CANCON = '' */
    while(CANSTATbits.OPMODE != NORMAL_MODE){
        /* Wait until normal mode is set  */
    }

    //init global CAN variables
    CAN_transmitData = false;
    CAN_bufferIndex = 0;

    #if CAN_DEBUG
        printf("\r\nWelcome to CAN debugging! CANInit has just finished\r\n");
    #endif
}

//Create CANMessages from  non-CAN input
//Addresses will be defined later on: maybe send address along with data
//Format the data received into struct CANMessage layout
//send out multiple CANMessages
CANMessage packMessage(unsigned char* in, unsigned char numBytes, int inIndex){
    CANMessage out;
    int i;
    out.addr = 2; //this is just a made up CAN ID
    out.numBytes = numBytes;
    out.priority = 3;
    for(i=0; i<numBytes; i++){
        out.data[i] = in[inIndex+i];
    }
    return out;
    
}

//size = length of *in in bytes
char CANSend(unsigned char* in, int size){
    int i;
    int j;
    char error;
    int numMessages;
    unsigned char remainingBytes;
    CANMessage out;
    numMessages = size / 8;
    //numBytes = len
    remainingBytes = size % 8;
    //fill up the output CAN Message
    j=0;
    for(i=0; i<numMessages;i++){
        out = packMessage(in, 8, j);
        //increment by 8 bytes since we are maxing out each output message
        j+=8;
        error = CANPut(out);
        __delay_ms(1);
    }
    if(remainingBytes>0){
        out = packMessage(in, remainingBytes, j );
        error = CANPut(out);
    }
    return error;
}


char CANPut(CANMessage data){
    
    int resubmit = 0;

    do{
        //printf("TXREQ: 0x%x \r\n", TXB0CONbits.TXREQ);
        //printf("first TXREQ: 0x%x \r\n", TXB0CONbits.TXREQ);

        if(data.numBytes >= 1)
            TXB0D0 = data.data[0];

        if(data.numBytes >= 2)
            TXB0D1 = data.data[1];

        if(data.numBytes >= 3)
            TXB0D2 = data.data[2];

        if(data.numBytes >= 4)
            TXB0D3 = data.data[3];

        if(data.numBytes >= 5)
            TXB0D4 = data.data[4];

        if(data.numBytes >= 6)
            TXB0D5 = data.data[5];

        if(data.numBytes >= 7)
            TXB0D6 = data.data[6];

        if(data.numBytes >= 8)
            TXB0D7 = data.data[7];

        TXB0DLCbits.DLC = data.numBytes;
        TXB0DLCbits.TXRTR = 0;

        TXB0SIDLbits.SID = EXTRACT_ADDR_LOW0_2(data.addr);      //data.addr0_2;
        TXB0SIDHbits.SID = EXTRACT_ADDR_HIGH3_10(data.addr);    //data.addr3_10;
        TXB0SIDLbits.EXIDE = STANDARD_ID;

        //GIE = 0;
        TXB0CON = 0x00;
        TXB0CONbits.TXPRI = data.priority;
        //printf("second TXREQ: 0x%x \r\n", TXB0CONbits.TXREQ);
        TXB0CONbits.TXREQ = 1;
        

        //if(TXB0CONbits.TXLARB == 1){
         //   resubmit = 1;
        //    TXB0CONbits.TXREQ = 0;
      //  }
        //printf("3 TXREQ: 0x%x \r\n", TXB0CONbits.TXREQ);
        while(TXB0CONbits.TXREQ == 1){
        // wait until the message has been sent.
        }
        //GIE = 1;
        //printf("4 TXREQ: 0x%x \r\n", TXB0CONbits.TXREQ);
        //printf("here?\r\n");
    } while(resubmit);
    
    return TXB0CONbits.TXERR;
}

/**
 * Returns a bit string determining what CAN buffer has a pending message.
 * @return  Return 00 if no buffers are pending
 *          Return 01 if buffer 0 is pending
 *          Return 10 if buffer 1 is pending
 *          Return 11 if both buffer 0 and 1 are pending.
 */
char CANRXMessageIsPending(){
    char messagePending = 0b00000000;

    if(RXB0CONbits.RXFUL == 1){
        messagePending = messagePending | 0b00000001;
    }
    if(RXB1CONbits.RXFUL == 1){
        messagePending = messagePending | 0b00000010;
    }

    return messagePending;
}

size_t CANGetBuffers(CANMessage* messages, char bufferBitString){
    size_t numMessages = 0;
    switch(bufferBitString){
        case 1:
            CANGetBuffer0(&messages[0]);
            numMessages = 1;
            break;
        case 2:
            messages[0] = CANGetBuffer1();
            numMessages = 1;
            break;
        case 3:
            CANGetBuffer0(&messages[0]);
            messages[1] = CANGetBuffer1();
            numMessages = 2;
            break;
        default:
            break;
    }

    return numMessages;
}

void CANGetBuffer0(CANMessage* message){
    //disable interrupts while reading the CAN messageso we don't get corrupted data
    //maybe use PIE instead?
    GIE = 0;

    message->numBytes = RXB0DLCbits.DLC;
    message->addr0_2 = RXB0SIDLbits.SID;
    message->addr3_10 = RXB0SIDH;
    //data
    message->data[0] = RXB0D0;
    message->data[1] = RXB0D1;
    message->data[2] = RXB0D2;
    message->data[3] = RXB0D3;
    message->data[4] = RXB0D4;
    message->data[5] = RXB0D5;
    message->data[6] = RXB0D6;
    message->data[7] = RXB0D7;

    /* Clear Buffer Full Status bit */
    RXB0CONbits.RXFUL = 0;
    //re-enable interrupts now that we are done reading/writing the message from registers
    GIE = 1;

    message->addr = PACK_ADDR(message->addr0_2, message->addr3_10); //derek newline
    message->priority = NULL;
}

CANMessage CANGetBuffer1(){
    CANMessage message;

    //disable interrupts while reading the CAN message so we don't get corrupted data
    //maybe use PIE instead?
    GIE = 0;

    message.numBytes = RXB1DLCbits.DLC;
    message.addr0_2 = RXB1SIDLbits.SID;
    message.addr3_10 = RXB1SIDH;
    //data
    message.data[0] = RXB1D0;
    message.data[1] = RXB1D1;
    message.data[2] = RXB1D2;
    message.data[3] = RXB1D3;
    message.data[4] = RXB1D4;
    message.data[5] = RXB1D5;
    message.data[6] = RXB1D6;
    message.data[7] = RXB1D7;

    /* Clear Buffer Full Status bit */
    RXB1CONbits.RXFUL = 0;
    //re-enable interrupts now that we are done reading/writing the message from registers
    GIE = 1;

    message.addr = PACK_ADDR(message.addr0_2, message.addr3_10); //derek newline
    message.priority = NULL;

    return message;
}

bool CANRetrieveMessage()
{
    bool status = false;
    //if there is a new message or 2, put them in the software buffer
    if (CANRXMessageIsPending != 0)
    {
        CANMessage messages[2];
        int returnSize = CANGetBuffers(messages, CANRXMessageIsPending());
        for (int i = 0; i < returnSize; i++)
        {
            CAN_messageBuffer[CAN_bufferIndex] = messages[i];
            CAN_bufferIndex += 1;
        }
        //return true if there was a new message
        status = true;
    }
    return status;
}

bool CANGetMessage(CANMessage* message)
{
    bool status = false;

    //fill the buffer with new messages if there are any
    CANRetrieveMessage();

    //if the buffer is not empty
    if (CAN_bufferIndex > 0)
    {
        CAN_bufferIndex--; //decrement index
        CANMessageCopy(message, &CAN_messageBuffer[CAN_bufferIndex]);
        //return true if there is a message being returned
        status = true;
    }
    return status;
}

void CANMessageCopy(CANMessage* dest, CANMessage* source)
{
    dest->addr = source->addr;
    dest->addr0_2 = source->addr0_2;
    dest->addr3_10 = source->addr3_10;
    dest->numBytes = source->numBytes;
    dest->priority = source->priority;
    memcpy(dest->data, source->data, source->numBytes);
}


void CANTXDemo(){
    CANMessage message;
    message.addr = 0b00000000001;
    message.data[0] = 1;
    for(int i = 0; i<8; i++){
        message.data[i] = i+1;
    }

    message.numBytes = 8;
    message.priority = 3;

    while(1){
        CANPut(message);
        __delay_ms(30);
    }
}

void CANRXDemo(){
    CANMessage message;
    bool newMessage = CANGetMessage(&message);
    if (newMessage)
    {
        //respond
        CANPut(message);
        #if CAN_DEBUG
            for(int i = 0; i < message.numBytes; i++){
                printf("data %d: 0x%x\r\n", i, message.data[i]);
            }
        #endif
    }
}

void CANPackMessageDemo(){    
    unsigned char input[18];
    int i;
    int size = 18;
    for(i=0; i< size; i++){
        input[i] = i;
    }
    CANSend(input, size);

}
