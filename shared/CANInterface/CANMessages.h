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
#define NAME_AND_FIRMWARE_VERSION               0x06
#define DATA_TYPE				0x07
#define UPDATE_CLEAR_TO_SEND			0x08
#define UPDATE_CHECKSUM				0x09
#define DATA_01					0x11
#define DATA_02 				0x12
#define DATA_03					0x13
#define DATA_04 				0x14
#define DATA_05					0x15
#define DATA_06 				0x16
#define DATA_07					0x17
#define DATA_08 				0x18
//Should we keep defining these or switch to some other logic folowing the map below?
//#define DATA NN						0X(1+N)N

//don't forget structs go LSB first
/*typedef struct Message
{
	unsigned char data[8]; //all the data that we got
	unsigned int dataLen :4; //the number of data bytes that are valid
    
    union{
    	unsigned int ID; //
    	struct //register bitfield definition
    	{
        	//lsb
        	//unsigned char messageID :7; //The device ID as defined by our CAN wiki page
        	//unsigned char deviceID :4; //The device ID as defined by our CAN wiki page
            unsigned char IDL :3;
            unsigned char IDH :8;
            //unsigned char :5;
                //msb
    	};
    };
} Message;
 */

typedef struct Message{
    union{
        unsigned int addr;
        struct{
            unsigned int addr0_2 :3;
            unsigned int addr3_10 :8;
            unsigned int extra :5;
        };
    };

    unsigned char data[8];
    unsigned char numBytes;
    unsigned char priority;

} Message;
