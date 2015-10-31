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
#define GTW_REQUEST_STOP_TRANSMIT           0x10
#define GTW_REQUEST_TRANSMIT_DATA           0x11
#define GTW_REQUEST_NAME_FIRMWARE_VERSION   0x12
#define GTW_REQUEST_DEVICE_DATA_TYPES       0x13
#define GTW_RESET_ALL_DATA_SENDERS          0x20
//Gateway does not reset itself
#define GTW_RESET_DATA_SENDER_2             0x22
//GTW_RESET_DATA_SENDER_N 0x2N with N in range [2,F]
#define GTW_RESET_DATA_SENDER_F             0x2F
#define GTW_UPDATE_NOTIFIER                 0x30
#define GTW_UPDATE_DATA                     0x31
#define GTW_UPDATE_CHECKSUM                 0x32

//Data Sender Message IDs
#define DS_ERROR_FLAGS                      0x05
#define DS_NAME                             0x06
#define DS_FIRMWARE_VERSION                 0x07
#define DS_DATA_TYPE                        0x08
#define DS_BOOTLOAD_SEND_NEXT_RECORD        0x09
#define DS_BOOTLOAD_RESEND_RECORD           0x0A
#define DS_DATA_START                       0x10
//111 available data messages
#define DS_DATA_END                         0x7F

//don't forget structs go LSB first
typedef struct Message
{
    unsigned char messageID :7; //The device ID as defined by our CAN wiki page
    unsigned char deviceID :4; //The device ID as defined by our CAN wiki page
    unsigned char data[8]; //all the data that we got
    unsigned int dataLen :4; //the number of data bytes that are valid
} Message;
