/*
 * File: IO_networkManager.c
 * Created: 4/1/2017
 *
 * Responsible for collecting data from other applications and packaging the
 * data into formatted frames for transmission on the CAN bus.
*/

#include "IO_networkManager.h"
#include "IO_CAN.h"

/* ============================================================================
 * Enumerated Type Definitions
 * ============================================================================
*/


/* ============================================================================
 * Private Module Variables
 * ============================================================================
*/


/* ============================================================================
 * Private Module Function Declarations
 * ============================================================================
*/

#ifdef __DEVICE_IMU__
void package_IMU_data1(io_network_IMU_data1_S * contents, io_can_message_S * message);
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_errors(io_network_IMU_errors_S * contents, io_can_message_S * message);
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_data2(io_network_IMU_data2_S * contents, io_can_message_S * message);
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_BMS__
void package_BMS_data1(io_network_BMS_data1_S * contents, io_can_message_S * message);
#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
void package_BMS_data2(io_network_BMS_data2_S * contents, io_can_message_S * message);
#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
void package_BMS_data3(io_network_BMS_data3_S * contents, io_can_message_S * message);
#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
void package_BMS_data4(io_network_BMS_data4_S * contents, io_can_message_S * message);
#endif /* __DEVICE_BMS__ */


/* ============================================================================
 * Module Function Definitions
 * ============================================================================
*/

/* Initializes the network manager IO layer. */
void io_networkManager_init()
{
    return;
}


/* Instructs the network manager to package a CAN data frame formatted based on
 * a CAN ID with data collected from an application and send it. */
void io_networkManager_processFrame(uint16_t id, void * data)
{
    /* Each case in this switch statement represents a different CAN Message as
     * it is defined in the DBC file. Each case runs a unique function
     * generated for that message to package the bits as defined by that
     * message and sends it to IO_CAN. */
    io_can_message_S message;

    switch (id)
    {
        
#ifdef __DEVICE_IMU__
        case 32:
        {
            package_IMU_data1((io_network_IMU_data1_S *) data, &message);
            break;
        }
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
        case 34:
        {
            package_IMU_errors((io_network_IMU_errors_S *) data, &message);
            break;
        }
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
        case 33:
        {
            package_IMU_data2((io_network_IMU_data2_S *) data, &message);
            break;
        }
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_BMS__
        case 16:
        {
            package_BMS_data1((io_network_BMS_data1_S *) data, &message);
            break;
        }
#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
        case 11:
        {
            package_BMS_data2((io_network_BMS_data2_S *) data, &message);
            break;
        }
#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
        case 18:
        {
            package_BMS_data3((io_network_BMS_data3_S *) data, &message);
            break;
        }
#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
        case 19:
        {
            package_BMS_data4((io_network_BMS_data4_S *) data, &message);
            break;
        }
#endif /* __DEVICE_BMS__ */

        default:
        {
            /* Error. */
        }
    }

    io_can_transmitMessage(&message);

    return;
}


#ifdef __DEVICE_IMU__
void package_IMU_data1(io_network_IMU_data1_S * contents, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 32;

    message->data[0] = (((contents->accel_x >> 0) & 0xff) << 0);
    message->data[1] = ((contents->accel_x >> 8) ) | (((contents->accel_y >> 0) & 0x0f) << 4);
    message->data[2] = ((contents->accel_y >> 4) );
    message->data[3] = (((contents->accel_z >> 0) & 0xff) << 0);
    message->data[4] = ((contents->accel_z >> 8) ) | (((contents->roll >> 0) & 0x0f) << 4);
    message->data[5] = ((contents->roll >> 4) ) | (((contents->pitch >> 0) & 0x0f) << 4);
    message->data[6] = ((contents->pitch >> 4) ) | (((contents->yaw >> 0) & 0x03) << 6);
    message->data[7] = ((contents->yaw >> 2) );
}
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_errors(io_network_IMU_errors_S * contents, io_can_message_S * message)
{
    message->numBytes = 1;
    message->address = 34;

    message->data[0] = ((contents->bar_read_error >> 0) ) | ((contents->bar_write_error >> 0) ) | ((contents->coprocessor_error >> 0) ) | ((contents->accel_error >> 0) );
}
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_data2(io_network_IMU_data2_S * contents, io_can_message_S * message)
{
    message->numBytes = 3;
    message->address = 33;

    message->data[0] = (((contents->altitude >> 0) & 0xff) << 0);
    message->data[1] = ((contents->altitude >> 8) ) | (((contents->heading >> 0) & 0x3f) << 2);
    message->data[2] = ((contents->heading >> 6) ) | (((contents->imu_temp >> 0) & 0x0f) << 4);
}
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_BMS__
void package_BMS_data1(io_network_BMS_data1_S * contents, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 16;

    message->data[0] = ((contents->cell_v0 >> 0) );
    message->data[1] = ((contents->cell_v1 >> 0) );
    message->data[2] = (((contents->cell_v2 >> 0) & 0xff) << 0);
    message->data[3] = ((contents->cell_v2 >> 8) );
    message->data[4] = (((contents->cell_v3 >> 0) & 0xff) << 0);
    message->data[5] = ((contents->cell_v3 >> 8) );
    message->data[6] = (((contents->cell_v4 >> 0) & 0xff) << 0);
    message->data[7] = ((contents->cell_v4 >> 8) );
}
#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
void package_BMS_data2(io_network_BMS_data2_S * contents, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 11;

    message->data[0] = (((contents->cell_v5 >> 0) & 0xff) << 0);
    message->data[1] = ((contents->cell_v5 >> 8) );
    message->data[2] = (((contents->cell_v6 >> 0) & 0xff) << 0);
    message->data[3] = ((contents->cell_v6 >> 8) );
    message->data[4] = (((contents->cell_v7 >> 0) & 0xff) << 0);
    message->data[5] = ((contents->cell_v7 >> 8) );
    message->data[6] = (((contents->cell_v8 >> 0) & 0xff) << 0);
    message->data[7] = ((contents->cell_v8 >> 8) );
}
#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
void package_BMS_data3(io_network_BMS_data3_S * contents, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 18;

    message->data[0] = (((contents->cell_v9 >> 0) & 0xff) << 0);
    message->data[1] = ((contents->cell_v9 >> 8) );
    message->data[2] = (((contents->cell_v10 >> 0) & 0xff) << 0);
    message->data[3] = ((contents->cell_v10 >> 8) );
    message->data[4] = (((contents->cell_v11 >> 0) & 0xff) << 0);
    message->data[5] = ((contents->cell_v11 >> 8) );
    message->data[6] = (((contents->cell_v12 >> 0) & 0xff) << 0);
    message->data[7] = ((contents->cell_v12 >> 8) );
}
#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
void package_BMS_data4(io_network_BMS_data4_S * contents, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 19;

    message->data[0] = (((contents->cell_v13 >> 0) & 0xff) << 0);
    message->data[1] = ((contents->cell_v13 >> 8) );
    message->data[2] = (((contents->cell_v14 >> 0) & 0xff) << 0);
    message->data[3] = ((contents->cell_v14 >> 8) );
    message->data[4] = (((contents->cell_v15 >> 0) & 0xff) << 0);
    message->data[5] = ((contents->cell_v15 >> 8) );
    message->data[6] = (((contents->cell_v16 >> 0) & 0xff) << 0);
    message->data[7] = ((contents->cell_v16 >> 8) );
}
#endif /* __DEVICE_BMS__ */
