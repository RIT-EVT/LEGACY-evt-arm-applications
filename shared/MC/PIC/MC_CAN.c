/*
 * File:    MC_CAN.c
 * Date:    1/7/17
 */

#include "MC_CAN.h"
#include "MC_board.h"
#include "MC_processor.h"
#include <string.h> // for memcpy())

/* =============================================================================
 * Private Module constant definitions
 * =============================================================================
 */

/* By definition, the Nominal Bit Time is programmable from a minimum of 8 TQ to a maximum of 25 TQ.
 * A value of 16 seems pretty standard 
 */
#define MC_CAN_TIME_QUANTA_MULTIPLIER (16)
#define MC_CAN_TIME_QUANTA(can_bitrate) (1 / ( MC_CAN_TIME_QUANTA_MULTIPLIER * can_bitrate ) )

/* The Sync Jump Width could be the maximum of 4 TQ. However, normally a large SJW is
 * only necessary when the clock generation of the different nodes is inaccurate or unstable, such as using
 * ceramic resonators. Typically, an SJW of 1 is enough.
 * We picked 2 as a seemingly safe value
 * This bit is stored offset by 1 (See datasheet pg. 430)
 */
#define MC_CAN_SYNC_JUMP_WIDTH ((2) - 1)

#define MC_CAN_BAUD_RATE_PRESCALER(can_bitrate) ( ( (FREQUENCY * MC_CAN_TIME_QUANTA(can_bitrate)) / 2 ) - 1 )

/* This part of the bit time is used to compensate for physical delay times within the network. These delay times
 * consist of the signal propagation time on the bus line and the internal delay time of the nodes. The length of
 * the propagation segment can be programmed from 1 TQ to 8 TQ by setting the PRSEG<2:0> bits.
 * This bit is stored offset by 1 (See datasheet pg. 431)
 */
#define MC_CAN_PROPOGATION_SEGMENT ((2) - 1)

/* The SEG1PH bits set the length of Phase Segment 1 in TQ
 * This added to MC_CAN_PROPOGATION_SEGMENT needs to be greater than or equal to MC_CAN_PHASE_SEGMENT_2
 * This bit is stored offset by 1 (See datasheet pg. 431)
 */
#define MC_CAN_PHASE_SEGMENT_1 ((8) - 1)

/* The SEG2PHTS bit controls how the length of Phase Segment 2 is determined. 
 * If this bit is set to a ?1?, then the length of Phase Segment 2 is determined by the SEG2PH bits of BRGCON3.
 * If the SEG2PHTS bit is set to a ?0?, then the length of Phase Segment 2 is the greater of Phase Segment 1
 * and the information processing time (which is fixed at 2 TQ for the PIC18F66K80 family).
 * 
 * 1 = programmable (BRGCON3.SEGPH)
 * 0 = max of PHEG1 or IPT, whichever is greater
 */
#define MC_CAN_PHASE_SEGMENT_2_SELECT (1)

/*The SEG2PH<2:0> bits set the length (in TQ) of Phase Segment 2
 * Needs to be greater than or equal to than MC_CAN_SYNC_JUMP_WIDTH
 * Needs to be smaller than (MC_CAN_PROPOGATION_SEGMENT + MC_CAN_PHASE_SEGMENT_1)
 * This bit is stored offset by 1 (See datasheet pg. 432)
 */
#define MC_CAN_PHASE_SEGMENT_2 ((5) - 1)

/* The SAM bit controls how many times the RXCAN pin is sampled. Setting this bit
 * to a ?1? causes the bus to be sampled three times: twice at TQ/2 before the sample point and once at the normal
 * sample point (which is at the end of Phase Segment 1). The value of the bus is determined to be the value read
 * during at least two of the samples. If the SAM bit is set to a ?0?, then the RXCAN pin is sampled only once at
 * the sample point.
 *
 * 1 = sample bus 3 times (2 time prior, and one at the sample point).
 * 0 = sample bus once at sample point.
 */
#define MC_CAN_NUM_SAMPLES (0)

/* The WAKIF interrupt is the only module interrupt that is still active in the Disable/Sleep mode. If the WAKDIS is
 * cleared and WAKIE is set, the processor will receive an interrupt whenever the module detects recessive to
 * dominant transition. On wake-up, the module will automatically be set to the previous mode of operation. For
 * example, if the module was switched from Normal to Disable/Sleep mode on bus activity wake-up, the
 * module will automatically enter into Normal mode and the first message that caused the module to wake-up is
 * lost. The module will not generate any error frame. Firmware logic must detect this condition and make
 * sure that retransmission is requested. If the processor receives a wake-up interrupt while it is sleeping, more
 * than one message may get lost. The actual number of messages lost would depend on the processor
 * oscillator start-up time and incoming message bit rate. The TXCAN pin will stay in the recessive state while the
 * module is in Disable/Sleep mode.
 *
 * 1 = Disable CAN bus activity wake-up feature.
 * 0 = Enable CAN bus activity wake-up feature.
 */
#define MC_CAN_WAKE_UP_DISABLED (1)

/* Selects CAN bus Line Filter for Wake-up bit
 * 1 = Use CAN bus line filter for wake-up
 * 0 = CAN bus line filter is not used for wake-up
 */
#define MC_CAN_WAKE_UP_FILTER (1)

/* CLKSEL: CAN Clock Source Selection bit
 * 1 = Use the oscillator as the source of the CAN system clock
 * 0 = Use the PLL as the source of the CAN system clock
 */
#define MC_CAN_CLOCK_SOURCE_OSCILLATOR (1)

/* RB0DBEN: Receive Buffer 0 Double-Buffer Enable bit
 * 1 = Receive Buffer 0 overflow will write to Receive Buffer 1
 * 0 = No Receive Buffer 0 overflow to Receive Buffer 1 
 */
#define MC_CAN_RECEIVE_BUFFER_0_OVERFLOW_DISABLE (0)
#define MC_CAN_RECEIVE_BUFFER_0_OVERFLOW_ENABLE  (1)

/* Mode 0:
 * RXM<1:0>: Receive Buffer Mode bit 1 (combines with RXM0 to form RXM<1:0> bits, see bit 5)
 * 11 = Receive all messages (including those with errors); filter criteria is ignored
 * 10 = Receive only valid messages with extended identifier; EXIDEN in RXFnSIDL must be ?1?
 * 01 = Receive only valid messages with standard identifier; EXIDEN in RXFnSIDL must be ?0?
 * 00 = Receive all valid messages as per the EXIDEN bit in the RXFnSIDL register
 * 
 * for now, '01'  is chosen
 */
#define MC_CAN_RECEIVE_BUFFER_MODE_BIT1 (0)
#define MC_CAN_RECEIVE_BUFFER_MODE_BIT0 (1)

/* Mode 0:
 * FILHIT<2:0>: Filter Hit bits
 * These bits indicate which acceptance filter enabled the last message reception into Receive Buffer 1.
 * 111 = Reserved
 * 110 = Reserved
 * 101 = Acceptance Filter 5 (RXF5)
 * 100 = Acceptance Filter 4 (RXF4)
 * 011 = Acceptance Filter 3 (RXF3)
 * 010 = Acceptance Filter 2 (RXF2)
 * 001 = Acceptance Filter 1 (RXF1), only possible when RXB0DBEN bit is set
 * 000 = Acceptance Filter 0 (RXF0), only possible when RXB0DBEN bit is set
 */
#define MC_CAN_RECEIVE_FILTER_HIT_0 (0)

/* Receive acceptance filter value
 */
#define MC_CAN_RECEIVE_ACCEPTANCE_MASK_ALL (0)

/* Interrupt control flags
 * See data sheet page 435:
 * 1 = Enable interrupt
 * 0 = Disable interrupt
 */
#define MC_CAN_INTERRUPT_ENABLE (1)
#define MC_CAN_INTERRUPT_DISABLE (0)

/* EXIDE: Extended Identifier Enable
 * 1 = Message will transmit extended ID, SID<10:0> become EID<28:18>
 * 0 = Message will transmit standard ID, EID<17:0> are ignored 
 * See page 401 of datasheet
 */
#define MC_CAN_EXTENDED_ID (1)
#define MC_CAN_STANDARD_ID (0)

/* TXRTR: Transmit Remote Frame Transmission Request
 * 1 = Transmitted message will have the TXRTR bit set
 * 0 = Transmitted message will have the TXRTR bit cleared
 * See page 403 of the datasheet
 */
#define MC_CAN_TRANSMIT_REMOTE_FRAME_REQUEST (1)
#define MC_CAN_TRANSMIT_REMOTE_FRAME_NO_REQUEST (0)

/* TXREQ: Transmit Request Status bit
 * 1 = Requests sending a message; clears the TXABT, TXLARB and TXERR bits
 * 0 = Automatically cleared when the message is successfully sent 
 */
#define MC_CAN_BUFFER_REQUEST_TRANSMIT (1)
#define MC_CAN_BUFFER_NO_REQUEST (0)
#define MC_CAN_BUFFER_TRANSMITTING (1)
#define MC_CAN_BUFFER_FINISHED_TRANSMITTING (0)

/* Max CAN receive buffer size
 * standard 2 + up to 6 programmable ones = 8
 */
#define MC_CAN_RECEIVE_BUFFER_SIZE (8)



#define PACK_ADDR(low0_2, high3_10) ( (((unsigned int)high3_10) << 3) | (((unsigned int)low0_2) & (unsigned int)(0x7))  )
#define EXTRACT_ADDR_LOW0_2(ID) ( (unsigned char)(((unsigned int)ID) & ((unsigned int)0x7) ) )
#define EXTRACT_ADDR_HIGH3_10(ID) ( (unsigned char)(((unsigned int)ID) >> 3) )




/* ===========================================================================================================================
 * Private Enumerated type definitions
 * ===========================================================================================================================
 */

typedef enum mc_can_register_E
{
    MC_CAN_REGISTER_CLEAR  = 0u,
    MC_CAN_REGISTER_SET    = 1u,        
} mc_can_register_E;


/* CAN Operation Modes
 * 1xx = Configuration mode
 * 011 = Listen Only mode
 * 010 = Loopback mode
 * 001 = Disabled/Sleep mode
 * 000 = Normal mode 
 * See datasheet page 394/5
 */
typedef enum mc_can_operatingMode_E
{
    MC_CAN_NORMAL_MODE         = 0u,
    MC_CAN_SLEEP_MODE          = 1u,
    MC_CAN_LOOPBACK_MODE       = 2u,
    MC_CAN_LISTEN_ONLY_MODE    = 3u,
    MC_CAN_CONFIG_MODE         = 4u,
            
} mc_can_operatingMode_E;


/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
 */
mc_can_frame_S CAN_receiveBuffer[MC_CAN_RECEIVE_BUFFER_SIZE];
uint8_t CAN_receiveBufferIn;
uint8_t CAN_receiveBufferOut;

mc_can_receivePending_S CAN_pendingHWBuffers;
mc_can_mode_E CAN_requestedOperatingMode;
mc_can_baud_E CAN_requestedBaudrate;

/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
 */

void MC_CAN_setupCANPins();
void MC_CAN_enterMode(mc_can_operatingMode_E CANMode);
void MC_CAN_enableRecieveBufferInterrupts();
void MC_CAN_enableTansmitBufferInterrupts();
void MC_CAN_setBaudrate();
void MC_CAN_setCANIOControlRegister();
void MC_CAN_setEnhancedCANControlRegister();
void MC_CAN_setRecieveBuffer0ControlRegister();
void MC_CAN_setRecieveBuffer1ControlRegister();
void MC_CAN_updatePendingHWBuffers();

void MC_CAN_getRXBuffer2();
void MC_CAN_getRXBuffer3();
void MC_CAN_getRXBuffer4();
void MC_CAN_getRXBuffer5();
void MC_CAN_getRXBuffer6();
void MC_CAN_getRXBuffer7();

void CAN_receiveBufferInIncriment();
void CAN_receiveBufferOutIncriment();

/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
 */

void MC_CAN_setRequestedBaudrate(mc_can_baud_E baudrate)
{
    CAN_requestedBaudrate = baudrate;
}

void MC_CAN_setRequestedOperatingMode(mc_can_mode_E CANOperatingMode)
{
    CAN_requestedOperatingMode = CANOperatingMode;
}

void MC_CAN_init()
{
    //Initialize module variables
    CAN_receiveBufferIn = 0;
    CAN_receiveBufferOut = 0;
    CAN_pendingHWBuffers.pending = 0;
    
    MC_CAN_setupCANPins();
    //MC_INTERRUPTS_DISABLE_PIE3();
    //MC_INTERRUPTS_DISABLE_PIR3();
    MC_CAN_enableRecieveBufferInterrupts();
    MC_CAN_enableTansmitBufferInterrupts();
    MC_CAN_enterMode(MC_CAN_CONFIG_MODE);
    MC_CAN_setBaudrate();
    MC_CAN_setCANIOControlRegister();
    MC_CAN_setEnhancedCANControlRegister();
    MC_CAN_setRecieveBuffer0ControlRegister();
    MC_CAN_setRecieveBuffer1ControlRegister();
    MC_CAN_enterMode(MC_CAN_NORMAL_MODE);
}


void MC_CAN_setupCANPins()
{
    //Set CANTX to an output pin and set it low
    MC_pin_setDirection(MC_BOARD_CANTX, MC_PIN_OUTPUT);
    MC_GPIO_write(MC_BOARD_CANTX, MC_PIN_LOW);

    //Set CANRX to an input pin
    MC_pin_setDirection(MC_BOARD_CANRX, MC_PIN_INPUT);
}

void MC_CAN_enterMode(mc_can_operatingMode_E CANMode)
{
    CANCONbits.REQOP = CANMode;  /*Set Configuration Mode i.e. CANCON = '10XXXXXX'*/
    while(CANSTATbits.OPMODE != CANMode){
        /* Wait until mode is set */
    }
}

void MC_CAN_setBaudrate()
{
    uint24_t canBitrate;
    int8_t baudRatePrescaler;
    
    switch (CAN_requestedBaudrate)
    {
        case MC_CAN_BAUD_125K:
        {
            canBitrate = 125000;
            break;
        }
        
        case MC_CAN_BAUD_250K:
        {
            canBitrate = 250000;
            break;
        }
        
        case MC_CAN_BAUD_500K:
        {
            canBitrate = 500000;
            break;
        }
        
        case MC_CAN_BAUD_1M:
        {
            canBitrate = 1000000;
            break;
        }
        case MC_CAN_BAUD_DEFAULT:
        {
            canBitrate = 0;
            break;
        }
    }
          
    baudRatePrescaler = MC_CAN_BAUD_RATE_PRESCALER(canBitrate);
    
    BRGCON1bits.BRP = 0; //0
    BRGCON1bits.SJW = MC_CAN_SYNC_JUMP_WIDTH;

    BRGCON2bits.SEG2PHTS = MC_CAN_PHASE_SEGMENT_2_SELECT;
    BRGCON2bits.SAM = MC_CAN_NUM_SAMPLES;
    BRGCON2bits.SEG1PH = MC_CAN_PHASE_SEGMENT_1;
    BRGCON2bits.PRSEG = MC_CAN_PROPOGATION_SEGMENT;

    BRGCON3bits.WAKDIS = MC_CAN_WAKE_UP_DISABLED;
    BRGCON3bits.WAKFIL = MC_CAN_WAKE_UP_FILTER;
    BRGCON3bits.SEG2PH = MC_CAN_PHASE_SEGMENT_2;
}

void MC_CAN_setCANIOControlRegister()
{
    CIOCONbits.CLKSEL = MC_CAN_CLOCK_SOURCE_OSCILLATOR;
}

void MC_CAN_setEnhancedCANControlRegister()
{
    ECANCONbits.MDSEL = CAN_requestedOperatingMode;
}

void MC_CAN_setRecieveBuffer0ControlRegister()
{
    /* Initialize RBX0CON*/
    //Turn the mask/filter on. 
    //This is needed to stop the the receive buffer from picking up the transmit's messages
    RXB0CONbits.RXM1 = MC_CAN_RECEIVE_BUFFER_MODE_BIT1;
    RXB0CONbits.RXM0 = MC_CAN_RECEIVE_BUFFER_MODE_BIT0;
    RXB0CONbits.RB0DBEN = MC_CAN_RECEIVE_BUFFER_0_OVERFLOW_DISABLE;
    
    //set the mask to 0 to see everything on the bus
    RXM0SIDH = MC_CAN_RECEIVE_ACCEPTANCE_MASK_ALL;
    RXM0SIDLbits.SID = MC_CAN_RECEIVE_ACCEPTANCE_MASK_ALL;
}


void MC_CAN_setRecieveBuffer1ControlRegister()
{
   /* Initialize RBX1CON */
    RXB1CONbits.RXM1 = MC_CAN_RECEIVE_BUFFER_MODE_BIT1;
    RXB1CONbits.RXM0 = MC_CAN_RECEIVE_BUFFER_MODE_BIT0;
    
    // DG: I don't know why we are setting this, seems to be a read only register...
    RXB1CONbits.FILHIT2 = MC_CAN_RECEIVE_FILTER_HIT_0;  
    
    //set the mask to 0 to see everything on the bus
    /* same filter as RXB0CON */
    RXM1SIDH = MC_CAN_RECEIVE_ACCEPTANCE_MASK_ALL;
    RXM1SIDLbits.SID = MC_CAN_RECEIVE_ACCEPTANCE_MASK_ALL;
}

void MC_CAN_enableRecieveBufferInterrupts()
{
    PIE5bits.RXB1IE = MC_CAN_INTERRUPT_ENABLE;
    PIE5bits.RXB0IE = MC_CAN_INTERRUPT_ENABLE;
}

void MC_CAN_enableTansmitBufferInterrupts()
{
    PIE5bits.TXB0IE = MC_CAN_INTERRUPT_ENABLE;
    PIE5bits.TXB1IE = MC_CAN_INTERRUPT_ENABLE;
    PIE5bits.TXB2IE = MC_CAN_INTERRUPT_ENABLE;
}

uint8_t MC_CAN_transmit(mc_can_frame_S * frame)
{
    uint8_t returnValue = 0;
    
    frame->addr0_2 = EXTRACT_ADDR_LOW0_2(frame->address);
    frame->addr3_10 = EXTRACT_ADDR_HIGH3_10(frame->address);
    
    
    /* Use Transmit Buffer 0 if it is free*/
    if (TXB0CONbits.TXREQ == MC_CAN_BUFFER_NO_REQUEST) 
    {

        /* Transmit Buffer 0 Standard Identifier Registers*/
        TXB0SIDLbits.EXIDE = MC_CAN_STANDARD_ID;        
        TXB0SIDLbits.SID = frame->addr0_2;
        TXB0SIDHbits.SID = frame->addr3_10;
        
        
        /* Transmit Buffer 0 Data Length Code Register*/
        TXB0DLCbits.TXRTR = MC_CAN_TRANSMIT_REMOTE_FRAME_NO_REQUEST;
        TXB0DLCbits.DLC = frame->numBytes;

        /* Transmit Buffer 0 Data Field Registers*/
        TXB0D0 = frame->data[0];
        TXB0D1 = frame->data[1];
        TXB0D2 = frame->data[2];
        TXB0D3 = frame->data[3];
        TXB0D4 = frame->data[4];
        TXB0D5 = frame->data[5];
        TXB0D6 = frame->data[6];
        TXB0D7 = frame->data[7];

        /* Transmit Buffer 0 Control Register*/
        TXB0CONbits.TXPRI = frame->priority;
        TXB0CONbits.TXREQ = MC_CAN_BUFFER_REQUEST_TRANSMIT;		
        
        returnValue = 1;
        
    /* Use Transmit Buffer 1 if it is free*/
    } 
    else if (TXB1CONbits.TXREQ == MC_CAN_BUFFER_NO_REQUEST)
    {

        /* Transmit Buffer 1 Standard Identifier Registers*/
        TXB1SIDLbits.EXIDE = MC_CAN_STANDARD_ID;        
        TXB1SIDLbits.SID = frame->addr0_2;
        TXB1SIDHbits.SID = frame->addr3_10;
        
        /* Transmit Buffer 1 Data Length Code Register*/
        TXB1DLCbits.TXRTR = MC_CAN_TRANSMIT_REMOTE_FRAME_NO_REQUEST;
        TXB1DLCbits.DLC = frame->numBytes;

        /* Transmit Buffer 1 Data Field Registers*/
        TXB1D0 = frame->data[0];
        TXB1D1 = frame->data[1];
        TXB1D2 = frame->data[2];
        TXB1D3 = frame->data[3];
        TXB1D4 = frame->data[4];
        TXB1D5 = frame->data[5];
        TXB1D6 = frame->data[6];
        TXB1D7 = frame->data[7];

        /* Transmit Buffer 1 Control Register*/
        TXB1CONbits.TXPRI = frame->priority;
        TXB1CONbits.TXREQ = MC_CAN_BUFFER_REQUEST_TRANSMIT;		
        
        returnValue = 1;
        
    /* Use Transmit Buffer 2 if it is free*/    
    }
    else if (TXB2CONbits.TXREQ == MC_CAN_BUFFER_NO_REQUEST)
    {

        /* Transmit Buffer 2 Standard Identifier Registers*/
        TXB2SIDLbits.EXIDE = MC_CAN_STANDARD_ID;        
        TXB2SIDLbits.SID = frame->addr0_2;
        TXB2SIDHbits.SID = frame->addr3_10;
        
        /* Transmit Buffer 2 Data Length Code Register*/
        TXB2DLCbits.TXRTR = MC_CAN_TRANSMIT_REMOTE_FRAME_NO_REQUEST;
        TXB2DLCbits.DLC = frame->numBytes;

        /* Transmit Buffer 2 Data Field Registers*/
        TXB2D0 = frame->data[0];
        TXB2D1 = frame->data[1];
        TXB2D2 = frame->data[2];
        TXB2D3 = frame->data[3];
        TXB2D4 = frame->data[4];
        TXB2D5 = frame->data[5];
        TXB2D6 = frame->data[6];
        TXB2D7 = frame->data[7];

        /* Transmit Buffer 2 Control Register*/
        TXB2CONbits.TXPRI = frame->priority;
        TXB2CONbits.TXREQ = MC_CAN_BUFFER_REQUEST_TRANSMIT;		
        
        returnValue = 1;
    }
    
    return returnValue;
}

void MC_CAN_getMessage(mc_can_frame_S * canFrameOut)
{
    canFrameOut->address = CAN_receiveBuffer[CAN_receiveBufferOut].address;
    canFrameOut->numBytes = CAN_receiveBuffer[CAN_receiveBufferOut].numBytes;
    canFrameOut->priority = CAN_receiveBuffer[CAN_receiveBufferOut].priority;
    
    memcpy(canFrameOut->data, CAN_receiveBuffer[CAN_receiveBufferOut].data, CAN_receiveBuffer[CAN_receiveBufferOut].numBytes ); 
/*    canFrameOut->data[0] = CAN_receiveBuffer[CAN_receiveBufferOut].data[0];
    canFrameOut->data[1] = CAN_receiveBuffer[CAN_receiveBufferOut].data[1];
    canFrameOut->data[2] = CAN_receiveBuffer[CAN_receiveBufferOut].data[2];
    canFrameOut->data[3] = CAN_receiveBuffer[CAN_receiveBufferOut].data[3];
    canFrameOut->data[4] = CAN_receiveBuffer[CAN_receiveBufferOut].data[4];
    canFrameOut->data[5] = CAN_receiveBuffer[CAN_receiveBufferOut].data[5];
    canFrameOut->data[6] = CAN_receiveBuffer[CAN_receiveBufferOut].data[6];
    canFrameOut->data[7] = CAN_receiveBuffer[CAN_receiveBufferOut].data[7];
 */
    
    /* Since we just wrote all of the data out of CAN_receiveBuffer, increment the out index */
    CAN_receiveBufferOutIncriment();
}

uint8_t MC_CAN_bufferIsEmpty()
{
    return (CAN_receiveBufferOut == CAN_receiveBufferIn);
}


void MC_CAN_updatePendingHWBuffers()
{
    CAN_pendingHWBuffers.RXB0 = RXB0CONbits.RXFUL;
    CAN_pendingHWBuffers.RXB1 = RXB1CONbits.RXFUL;
    if (CAN_requestedOperatingMode != MC_CAN_LEGACY_MODE)
    {
        CAN_pendingHWBuffers.RXB2 = B0CONbits.RXFUL;
        CAN_pendingHWBuffers.RXB3 = B1CONbits.RXFUL;
        CAN_pendingHWBuffers.RXB4 = B2CONbits.RXFUL;
        CAN_pendingHWBuffers.RXB5 = B3CONbits.RXFUL;
        CAN_pendingHWBuffers.RXB6 = B4CONbits.RXFUL;
        CAN_pendingHWBuffers.RXB7 = B5CONbits.RXFUL;
    }
}


void MC_CAN_getBuffers()
{
    MC_CAN_updatePendingHWBuffers();
    if (CAN_pendingHWBuffers.pending != 0)
    {
        if (CAN_pendingHWBuffers.RXB0)
        {
            MC_CAN_getRXBuffer0();
        }
        if (CAN_pendingHWBuffers.RXB1)
        {
            MC_CAN_getRXBuffer1();
        }
#if (MC_CAN_CHOSEN_MODE != MC_CAN_LEGACY_MODE)
        if (CAN_pendingHWBuffers.RXB2)
        {
            MC_CAN_getRXBuffer2();
        }
        if (CAN_pendingHWBuffers.RXB3)
        {
            MC_CAN_getRXBuffer3();
        }
        if (CAN_pendingHWBuffers.RXB4)
        {
            MC_CAN_getRXBuffer4();
        }
        if (CAN_pendingHWBuffers.RXB5)
        {
            MC_CAN_getRXBuffer5();
        }
        if (CAN_pendingHWBuffers.RXB6)
        {
            MC_CAN_getRXBuffer6();
        }
        if (CAN_pendingHWBuffers.RXB7)
        {
            MC_CAN_getRXBuffer7();
        }
#endif
    }
}

void MC_CAN_getRXBuffer0()
{
    //disable interrupts while reading the CAN messages so we don't get corrupted data
    //maybe use PIE instead?
    GIE = MC_CAN_REGISTER_CLEAR;

    /* Fill the address */
    CAN_receiveBuffer[CAN_receiveBufferIn].addr0_2  = RXB0SIDLbits.SID;
    CAN_receiveBuffer[CAN_receiveBufferIn].addr3_10 = RXB0SIDH;
    CAN_receiveBuffer[CAN_receiveBufferIn].address = PACK_ADDR(CAN_receiveBuffer[CAN_receiveBufferIn].addr0_2, CAN_receiveBuffer[CAN_receiveBufferIn].addr3_10) ;
    
    /* Fill the data length counter */
    CAN_receiveBuffer[CAN_receiveBufferIn].numBytes = RXB0DLCbits.DLC;

    /* Fill the data field */
    CAN_receiveBuffer[CAN_receiveBufferIn].data[0] = RXB0D0;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[1] = RXB0D1;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[2] = RXB0D2;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[3] = RXB0D3;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[4] = RXB0D4;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[5] = RXB0D5;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[6] = RXB0D6;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[7] = RXB0D7;

    /* Clear Buffer Full Status bit and RXB0IF 
     * MUST HAPPEN or the interrupt will trigger again! (see page 407 of data sheet) 
     */
    RXB0CONbits.RXFUL  = MC_CAN_REGISTER_CLEAR;
    PIR5bits.RXB0IF    = MC_CAN_REGISTER_CLEAR;
    
    //re-enable interrupts now that we are done reading/writing the message from registers
    GIE = MC_CAN_REGISTER_SET;
    
    /* Invalid for received messages, clear it just to be safe */
    CAN_receiveBuffer[CAN_receiveBufferIn].priority = 0;
    
    /* Since we just wrote to CAN_receiveBuffer, increment the index */
    CAN_receiveBufferInIncriment();
}

void MC_CAN_getRXBuffer1()
{
    //disable interrupts while reading the CAN messages so we don't get corrupted data
    //maybe use PIE instead?
    GIE = MC_CAN_REGISTER_CLEAR;

    /* Fill the address */
    CAN_receiveBuffer[CAN_receiveBufferIn].addr0_2  = RXB1SIDLbits.SID;
    CAN_receiveBuffer[CAN_receiveBufferIn].addr3_10 = RXB1SIDH;
    CAN_receiveBuffer[CAN_receiveBufferIn].address = PACK_ADDR(CAN_receiveBuffer[CAN_receiveBufferIn].addr0_2, CAN_receiveBuffer[CAN_receiveBufferIn].addr3_10) ;
    
    
    /* Fill the data length counter */
    CAN_receiveBuffer[CAN_receiveBufferIn].numBytes = RXB1DLCbits.DLC;

    /* Fill the data field */
    CAN_receiveBuffer[CAN_receiveBufferIn].data[0] = RXB1D0;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[1] = RXB1D1;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[2] = RXB1D2;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[3] = RXB1D3;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[4] = RXB1D4;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[5] = RXB1D5;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[6] = RXB1D6;
    CAN_receiveBuffer[CAN_receiveBufferIn].data[7] = RXB1D7;

    /* Clear Buffer Full Status bit and RXB0IF 
     * MUST HAPPEN or the interrupt will trigger again! (see page 407 of data sheet) 
     */
    RXB1CONbits.RXFUL  = MC_CAN_REGISTER_CLEAR;
    PIR5bits.RXB1IF    = MC_CAN_REGISTER_CLEAR;
    
    //re-enable interrupts now that we are done reading/writing the message from registers
    GIE = MC_CAN_REGISTER_SET;
    
    /* Invalid for received messages, clear it just to be safe */
    CAN_receiveBuffer[CAN_receiveBufferIn].priority = 0;
    
    /* Since we just wrote to CAN_receiveBuffer, increment the index */
    CAN_receiveBufferInIncriment();
}

void MC_CAN_getRXBuffer2(){}
void MC_CAN_getRXBuffer3(){}
void MC_CAN_getRXBuffer4(){}
void MC_CAN_getRXBuffer5(){}
void MC_CAN_getRXBuffer6(){}
void MC_CAN_getRXBuffer7(){}


void CAN_receiveBufferInIncriment()
{
    if (CAN_receiveBufferIn >= MC_CAN_RECEIVE_BUFFER_SIZE)
    {
        CAN_receiveBufferIn = 0;
    }
    else
    {
        CAN_receiveBufferIn++;
    }
}

void CAN_receiveBufferOutIncriment()
{
    if (CAN_receiveBufferOut >= MC_CAN_RECEIVE_BUFFER_SIZE)
    {
        CAN_receiveBufferOut = 0;
    }
    else
    {
        CAN_receiveBufferOut++;
    }
}