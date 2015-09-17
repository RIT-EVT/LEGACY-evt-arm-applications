//Device IDs
#define GTW     0x1
#define IMU     0x2
#define BMS_1	0x6
#define BMS_2	0x7
#define BMS_3	0x8
#define BMS_4	0x9
#define BMS_5	0xA
#define BMS_6	0xB
#define BMS_7	0xC
#define BMS_8	0xD
#define BMS_9	0xE
#define BMS_10	0xF
//end DEVIDs

//Gateway Message IDs
#define REQUEST_STOP_TRANSMIT			0x10
#define REQUEST_TRANSMIT_DATA			0x11
#define REQUEST_NAME_FIRMWARE_VERSION           0x12
#define REQUEST_DEVICE_DATA_TYPES		0x13
#define RESET_ALL_DATA_SENDERS			0x20
//Should we define all of these or let there be logic for it?
//#define RESET_ID (N) DATA SENDER		0x2n
#define GTW_UPDATE_NOTIFIER			0x30
#define GTW_UPDATE_DATA				0x31
#define GTW_UPDATE_CHECKSUM			0x32

//Data Sender Message IDs	 
#define ERROR_FLAGS				0x05
#define NAME                                    0x06
#define FIRMWARE_VERSION                        0x07
#define DATA_TYPE				0x08
#define BOOTLOAD_SEND_NEXT_RECORD       	0x09
#define BOOTLOAD_RESEND_RECORD  		0x0A
#define DATA_01					0x11
#define DATA_02 				0x12
#define DATA_03					0x13
#define DATA_04 				0x14
#define DATA_05					0x15
#define DATA_06 				0x16
#define DATA_07					0x17
#define DATA_08 				0x18
#define DATA_09					0x19
#define DATA_10					0x1A
#define DATA_11					0x1B
#define DATA_12					0x1C
#define DATA_13					0x1D
#define DATA_14					0x1E
#define DATA_15					0x1F
#define DATA_16					0x20
#define DATA_17					0x21
#define DATA_18					0x22
#define DATA_19					0x23
#define DATA_20					0x24
#define DATA_21					0x25
#define DATA_22					0x26
#define DATA_23					0x27
#define DATA_24					0x28
//Should we keep defining these or switch to some other logic folowing the map below?
//#define DATA NN						0X(1+N)N

//don't forget structs go LSB first
typedef struct Message
{
    unsigned char messageID :7; //The device ID as defined by our CAN wiki page
    unsigned char deviceID :4; //The device ID as defined by our CAN wiki page
    unsigned char data[8]; //all the data that we got
    unsigned int dataLen :4; //the number of data bytes that are valid
} Message;
