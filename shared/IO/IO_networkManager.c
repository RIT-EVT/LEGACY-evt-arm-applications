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
void package_IMU_data1(io_network_IMU_data1_S * data, io_can_message_S * message);

#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_errors(io_network_IMU_errors_S * data, io_can_message_S * message);

#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_data2(io_network_IMU_data2_S * data, io_can_message_S * message);

#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_BMS__
void package_BMS_data1(io_network_BMS_data1_S * data, io_can_message_S * message);

#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
void package_BMS_data2(io_network_BMS_data2_S * data, io_can_message_S * message);

#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
void package_BMS_data3(io_network_BMS_data3_S * data, io_can_message_S * message);

#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
void package_BMS_data4(io_network_BMS_data4_S * data, io_can_message_S * message);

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
        case 50:
        {
            package_IMU_data1(&data, &message);
            break;
        }

#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
        case 52:
        {
            package_IMU_errors(&data, &message);
            break;
        }

#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
        case 51:
        {
            package_IMU_data2(&data, &message);
            break;
        }

#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_BMS__
        case 22:
        {
            package_BMS_data1(&data, &message);
            break;
        }

#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
        case 17:
        {
            package_BMS_data2(&data, &message);
            break;
        }

#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
        case 24:
        {
            package_BMS_data3(&data, &message);
            break;
        }

#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
        case 25:
        {
            package_BMS_data4(&data, &message);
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
void package_IMU_data1(io_network_IMU_data1_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 50;

    message->data[0] = ((*data.accel_x >> 4) & 0xff);
    message->data[1] = ((*data.accel_x & 0x0f) << 4) | ((*data.accel_y >> 8) & 0xff);
    message->data[2] = ((*data.accel_y & 0xff) << 0);
    message->data[3] = ((*data.accel_z >> 4) & 0xff);
    message->data[4] = ((*data.accel_z & 0x0f) << 4) | ((*data.roll >> 4) & 0xff);
    message->data[5] = ((*data.roll & 0x0f) << 4) | ((*data.pitch >> 6) & 0xff);
    message->data[6] = ((*data.pitch & 0x3f) << 2) | ((*data.yaw >> 8) & 0xff);
    message->data[7] = ((*data.yaw & 0xff) << 0);
}

#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_errors(io_network_IMU_errors_S * data, io_can_message_S * message)
{
    message->numBytes = 1;
    message->address = 52;

    message->data[0] = ((*data.bar_read_error & 0x01) << 7) | ((*data.bar_write_error & 0x01) << 6) | ((*data.coprocessor_error & 0x0f) << 2) | ((*data.accel_error & 0x03) << 0);
}

#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_data2(io_network_IMU_data2_S * data, io_can_message_S * message)
{
    message->numBytes = 3;
    message->address = 51;

    message->data[0] = ((*data.altitude >> 2) & 0xff);
    message->data[1] = ((*data.altitude & 0x03) << 6) | ((*data.heading >> 4) & 0xff);
    message->data[2] = ((*data.heading & 0x0f) << 4) | ((*data.imu_temp >> 4) & 0xff);
}

#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_BMS__
void package_BMS_data1(io_network_BMS_data1_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 22;

    message->data[0] = ((*data.cell_v0 & 0xff) << 0);
    message->data[1] = ((*data.cell_v1 & 0xff) << 0);
    message->data[2] = ((*data.cell_v2 >> 8) & 0xff);
    message->data[3] = ((*data.cell_v2 & 0xff) << 0);
    message->data[4] = ((*data.cell_v3 >> 8) & 0xff);
    message->data[5] = ((*data.cell_v3 & 0xff) << 0);
    message->data[6] = ((*data.cell_v4 >> 8) & 0xff);
    message->data[7] = ((*data.cell_v4 & 0xff) << 0);
}

#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
void package_BMS_data2(io_network_BMS_data2_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 17;

    message->data[0] = ((*data.cell_v5 >> 8) & 0xff);
    message->data[1] = ((*data.cell_v5 & 0xff) << 0);
    message->data[2] = ((*data.cell_v6 >> 8) & 0xff);
    message->data[3] = ((*data.cell_v6 & 0xff) << 0);
    message->data[4] = ((*data.cell_v7 >> 8) & 0xff);
    message->data[5] = ((*data.cell_v7 & 0xff) << 0);
    message->data[6] = ((*data.cell_v8 >> 8) & 0xff);
    message->data[7] = ((*data.cell_v8 & 0xff) << 0);
}

#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
void package_BMS_data3(io_network_BMS_data3_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 24;

    message->data[0] = ((*data.cell_v9 >> 8) & 0xff);
    message->data[1] = ((*data.cell_v9 & 0xff) << 0);
    message->data[2] = ((*data.cell_v10 >> 8) & 0xff);
    message->data[3] = ((*data.cell_v10 & 0xff) << 0);
    message->data[4] = ((*data.cell_v11 >> 8) & 0xff);
    message->data[5] = ((*data.cell_v11 & 0xff) << 0);
    message->data[6] = ((*data.cell_v12 >> 8) & 0xff);
    message->data[7] = ((*data.cell_v12 & 0xff) << 0);
}

#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
void package_BMS_data4(io_network_BMS_data4_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 25;

    message->data[0] = ((*data.cell_v13 >> 8) & 0xff);
    message->data[1] = ((*data.cell_v13 & 0xff) << 0);
    message->data[2] = ((*data.cell_v14 >> 8) & 0xff);
    message->data[3] = ((*data.cell_v14 & 0xff) << 0);
    message->data[4] = ((*data.cell_v15 >> 8) & 0xff);
    message->data[5] = ((*data.cell_v15 & 0xff) << 0);
    message->data[6] = ((*data.cell_v16 >> 8) & 0xff);
    message->data[7] = ((*data.cell_v16 & 0xff) << 0);
}

#endif /* __DEVICE_BMS__ */
