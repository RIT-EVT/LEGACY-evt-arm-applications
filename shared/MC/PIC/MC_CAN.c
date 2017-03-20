/*
 * File:    MC_CAN.c
 * Date:    1/7/17
 */

#include "MC_CAN.h"
#include "MC_board.h"
#include "MC_processor.h"

#include "MC_pin.h"
#include "MC_GPIO.h"

/* =============================================================================
 * Private Module constant definitions
 * =============================================================================
 */

#define MC_CAN_CONFIG_MODE 0b100

#define MC_CAN_EXTENDED_ID (1)
#define MC_CAN_STANDARD_ID (0)

#define MC_CAN_TRANSMIT_REMOTE_FRAME_REQUEST (1)
#define MC_CAN_TRANSMIT_REMOTE_FRAME_NO_REQUEST (0)

#define MC_CAN_BUFFER_REQUEST_TRANSMIT (1)
#define MC_CAN_BUFFER_NO_REQUEST (0)

/* By definition, the Nominal Bit Time is programmable from a minimum of 8 TQ to a maximum of 25 TQ.
 * A value of 16 seems pretty standard */
#define MC_CAN_TIME_QUANTA_MULTIPLIER (16)
#define MC_CAN_TIME_QUANTA(can_bitrate) (1/(MC_CAN_TIME_QUANTA_MULTIPLIER * can_bitrate))

/* The Sync Jump Width could be the maximum of 4 TQ. However, normally a large SJW is
 * only necessary when the clock generation of the different nodes is inaccurate or unstable, such as using
 * ceramic resonators. Typically, an SJW of 1 is enough.
 * We picked 2 as a seemingly safe value */
#define MC_CAN_SYNC_JUMP_WIDTH (2)

#define BAUD_RATE_PRESCALER(can_bitrate) ( (FREQUENCY * MC_CAN_TIME_QUANTA(can_bitrate)) / 2 ) - 1



/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
 */


/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
 */

void MC_CAN_setupCANPins();
void MC_CAN_enterConfigMode();
void MC_CAN_enableRecieveBufferInterrupts();
void MC_CAN_enableTansmitBufferInterrupts();
void MC_CAN_setBaudRate(mc_can_baud_E baudrate);



/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
 */

void MC_CAN_init()
{

    MC_CAN_setupCANPins();
    MC_CAN_enableRecieveBufferInterrupts();
    MC_CAN_enableTansmitBufferInterrupts();
    MC_CAN_enterConfigMode();
    MC_CAN_setBaudRate(MC_UART_BAUD_250K);



/*////////////////////////////////////////////////////////////////
//#if (ALT_CAN_PINS)
//    TRISCbits.TRISC6 = TRIS_WRITE;
//    LATCbits.LATC6 = TRIS_WRITE;
//
//    TRISCbits.TRISC7 = TRIS_READ;
//    LATCbits.LATC7 = TRIS_READ;
//
//#else
//    TRISBbits.TRISB2 = TRIS_WRITE;
//    LATBbits.LATB2 = TRIS_WRITE;
//
//    TRISBbits.TRISB3 = TRIS_READ;
//    LATBbits.LATB3 = TRIS_READ;
//#endif
//
//
//    PIE3 = 0;
//    PIR3 = 0;
//
//    //Enable both recieve buffer interrupts
//    //look up page 434 of the data sheet
//    PIE5bits.RXB1IE = 1;
//    PIE5bits.RXB0IE = 1;
//
//    PIE5bits.TXB0IE = 1;
//
//    CANCONbits.REQOP = CONFIG_MODE;  /*Set Configuration Mode i.e. CANCON = '10XXXXXX'*/
//    while(CANSTATbits.OPMODE != CONFIG_MODE){
//        /* Wait until config mode is set */
//    }
//
//
//    BRGCON1bits.BRP = BAUD_RATE_PRESCALER;
//    BRGCON1bits.SJW = SYNC_JUMP_WIDTH -1;
//
//    BRGCON2bits.SEG2PHTS = PHASE_SEGMENT_2_SELECT;
//    BRGCON2bits.SAM = NUM_SAMPLES;
//    BRGCON2bits.SEG1PH = PHASE_SEGMENT_1 -1;
//    BRGCON2bits.PRSEG = PROPOGATION_SEGMENT -1;
//
//    BRGCON3bits.WAKDIS = WAKE_UP_DISABLED;
//    BRGCON3bits.WAKFIL = WAKE_UP_FILTER;
//    BRGCON3bits.SEG2PH = PHASE_SEGMENT_2 -1;
//
//    CIOCONbits.CLKSEL = 1;
//
//    ECANCONbits.MDSEL = LEGACY_MODE;
//
//    /* Initialize RBX0CON*/
//    //Turn the mask/filter on. 
//    //This is needed to stop the the recieve buffer from picking up the transmit's messages
//    RXB0CONbits.RXM1 = 0;
//    RXB0CONbits.RXM0 = 1;
//    RXB0CONbits.RB0DBEN = 0;
//    //set the mask to 0 to see everything on the bus
//    RXM0SIDH = 0x00;
//    RXM0SIDLbits.SID = 0x00;
//
//    /* Initialize RBX1CON */
//    RXB1CONbits.RXM1 = 0;
//    RXB1CONbits.RXM0 = 1;
//    RXB1CONbits.FILHIT2 = 000;  /* same filter as RXB0CON */
//    RXM1SIDH = 0x00;
//    RXM1SIDLbits.SID = 0x00;
//
//    /* Return to normal Mode once all config. registers are set */
//    CANCONbits.REQOP = NORMAL_MODE; /* i.e. CANCON = '' */
//    while(CANSTATbits.OPMODE != NORMAL_MODE){
//        /* Wait until normal mode is set  */
//    }
//
//    //init global CAN variables
//    CAN_bufferIndex = 0;
//
//    #if CAN_DEBUG
//        printf("\r\nWelcome to CAN debugging! CANInit has just finished\r\n");
//    #endif
}


void MC_CAN_setupCANPins()
{
    //Set CANTX to an output pin and set it low
    MC_pin_setDirection(MC_BOARD_CANTX, MC_PIN_OUTPUT);
    MC_GPIO_write(MC_BOARD_CANTX, MC_PIN_LOW);

    //Set CANRX to an input pin
    MC_pin_setDirection(MC_BOARD_CANRX, MC_PIN_INPUT);
}

void MC_CAN_enterConfigMode()
{
    CANCONbits.REQOP = MC_CAN_CONFIG_MODE;  /*Set Configuration Mode i.e. CANCON = '10XXXXXX'*/
    while(CANSTATbits.OPMODE != MC_CAN_CONFIG_MODE){
        /* Wait until config mode is set */
    }
}

void MC_CAN_setBaudRate(mc_can_baud_E baudrate)
{
    uint24_t canBitrate;
    uint8_t baudRatePrescaler;
    
    switch (baudrate)
    {
        case MC_UART_BAUD_DEFAULT:
        {
            //do something here
            break;
        }

        case MC_UART_BAUD_125K:
        {
            //do something here
            break;
        }
        
        case MC_UART_BAUD_250K:
        {
            canBitrate = 250000;
            baudRatePrescaler = BAUD_RATE_PRESCALER(canBitrate);
            
            break;
        }
        
        case MC_UART_BAUD_500K:
        {
            //do something here
            break;
        }
        
        case MC_UART_BAUD_1M:
        {
            //do something here
            break;
        }
    }
        
        


/*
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
 
 */

}

void MC_CAN_enableRecieveBufferInterrupts()
{
    PIE5bits.RXB1IE = 1;
    PIE5bits.RXB0IE = 1;
}

void MC_CAN_enableTansmitBufferInterrupts()
{
    PIE5bits.TXB0IE = 1;
    PIE5bits.TXB1IE = 1;
    PIE5bits.TXB2IE = 1;
}

uint8_t MC_CAN_Transmit(mc_can_frame_S data)
{
    uint8_t returnValue = 0;
    
    /* Use Transmit Buffer 0 if it is free*/
    if (TXB0CONbits.TXREQ == MC_CAN_BUFFER_NO_REQUEST) 
    {

        /* Transmit Buffer 0 Standard Identifier Registers*/
        TXB0SIDLbits.EXIDE = MC_CAN_STANDARD_ID;        
        TXB0SIDLbits.SID = data.addr0_2;
        TXB0SIDHbits.SID = data.addr3_10;
        
        
        /* Transmit Buffer 0 Data Length Code Register*/
        TXB0DLCbits.TXRTR = MC_CAN_TRANSMIT_REMOTE_FRAME_NO_REQUEST;
        TXB0DLCbits.DLC = data.numBytes;

        /* Transmit Buffer 0 Data Field Registers*/
        TXB0D0 = data.data[0];
        TXB0D1 = data.data[1];
        TXB0D2 = data.data[2];
        TXB0D3 = data.data[3];
        TXB0D4 = data.data[4];
        TXB0D5 = data.data[5];
        TXB0D6 = data.data[6];
        TXB0D7 = data.data[7];

        /* Transmit Buffer 0 Control Register*/
        TXB0CONbits.TXPRI = data.priority;
        TXB0CONbits.TXREQ = MC_CAN_BUFFER_REQUEST_TRANSMIT;		
        
        returnValue = 1;
        
    /* Use Transmit Buffer 1 if it is free*/
    } 
    else if (TXB1CONbits.TXREQ == MC_CAN_BUFFER_NO_REQUEST)
    {

        /* Transmit Buffer 1 Standard Identifier Registers*/
        TXB1SIDLbits.EXIDE = MC_CAN_STANDARD_ID;        
        TXB1SIDLbits.SID = data.addr0_2;
        TXB1SIDHbits.SID = data.addr3_10;
        
        /* Transmit Buffer 1 Data Length Code Register*/
        TXB1DLCbits.TXRTR = MC_CAN_TRANSMIT_REMOTE_FRAME_NO_REQUEST;
        TXB1DLCbits.DLC = data.numBytes;

        /* Transmit Buffer 1 Data Field Registers*/
        TXB1D0 = data.data[0];
        TXB1D1 = data.data[1];
        TXB1D2 = data.data[2];
        TXB1D3 = data.data[3];
        TXB1D4 = data.data[4];
        TXB1D5 = data.data[5];
        TXB1D6 = data.data[6];
        TXB1D7 = data.data[7];

        /* Transmit Buffer 1 Control Register*/
        TXB1CONbits.TXPRI = data.priority;
        TXB1CONbits.TXREQ = MC_CAN_BUFFER_REQUEST_TRANSMIT;		
        
        returnValue = 1;
        
    /* Use Transmit Buffer 2 if it is free*/    
    }
    else if (TXB2CONbits.TXREQ == MC_CAN_BUFFER_NO_REQUEST)
    {

        /* Transmit Buffer 2 Standard Identifier Registers*/
        TXB2SIDLbits.EXIDE = MC_CAN_STANDARD_ID;        
        TXB2SIDLbits.SID = data.addr0_2;
        TXB2SIDHbits.SID = data.addr3_10;
        
        /* Transmit Buffer 2 Data Length Code Register*/
        TXB2DLCbits.TXRTR = MC_CAN_TRANSMIT_REMOTE_FRAME_NO_REQUEST;
        TXB2DLCbits.DLC = data.numBytes;

        /* Transmit Buffer 2 Data Field Registers*/
        TXB2D0 = data.data[0];
        TXB2D1 = data.data[1];
        TXB2D2 = data.data[2];
        TXB2D3 = data.data[3];
        TXB2D4 = data.data[4];
        TXB2D5 = data.data[5];
        TXB2D6 = data.data[6];
        TXB2D7 = data.data[7];

        /* Transmit Buffer 2 Control Register*/
        TXB2CONbits.TXPRI = data.priority;
        TXB2CONbits.TXREQ = MC_CAN_BUFFER_REQUEST_TRANSMIT;		
        
        returnValue = 1;
    }
    
    return returnValue;
}