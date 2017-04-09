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

#ifdef __DEVICE_GTW__
void package_GTW_requests(io_network_GTW_requests_S * data, io_can_message_S * message);
#endif /* __DEVICE_GTW__ */

#ifdef __DEVICE_IMU__
void package_IMU_accelerations(io_network_IMU_accelerations_S * data, io_can_message_S * message);
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_angular_positions(io_network_IMU_angular_positions_S * data, io_can_message_S * message);
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_gyro(io_network_IMU_gyro_S * data, io_can_message_S * message);
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_magnetometer(io_network_IMU_magnetometer_S * data, io_can_message_S * message);
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_orientation(io_network_IMU_orientation_S * data, io_can_message_S * message);
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_altimeter(io_network_IMU_altimeter_S * data, io_can_message_S * message);
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_voltages1(io_network_BMS0_module_voltages1_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_voltages2(io_network_BMS0_module_voltages2_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_voltages3(io_network_BMS0_module_voltages3_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_voltages4(io_network_BMS0_module_voltages4_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_voltages5(io_network_BMS0_module_voltages5_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_voltages6(io_network_BMS0_module_voltages6_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_pack_info(io_network_BMS0_pack_info_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_temp1(io_network_BMS0_temp1_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_temp2(io_network_BMS0_temp2_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS1__
void package_BMS1_temp1(io_network_BMS1_temp1_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS1__ */

#ifdef __DEVICE_BMS1__
void package_BMS1_temp2(io_network_BMS1_temp2_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS1__ */

#ifdef __DEVICE_BMS2__
void package_BMS2_temp1(io_network_BMS2_temp1_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS2__ */

#ifdef __DEVICE_BMS2__
void package_BMS2_temp2(io_network_BMS2_temp2_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS2__ */

#ifdef __DEVICE_BMS3__
void package_BMS3_temp1(io_network_BMS3_temp1_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS3__ */

#ifdef __DEVICE_BMS3__
void package_BMS3_temp2(io_network_BMS3_temp2_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS3__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_discharge(io_network_BMS0_module_discharge_S * data, io_can_message_S * message);
#endif /* __DEVICE_BMS0__ */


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
        
#ifdef __DEVICE_GTW__
        case 22:
        {
            package_GTW_requests(&data, &message);
            break;
        }
#endif /* __DEVICE_GTW__ */

#ifdef __DEVICE_IMU__
        case 4736:
        {
            package_IMU_accelerations(&data, &message);
            break;
        }
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
        case 4738:
        {
            package_IMU_angular_positions(&data, &message);
            break;
        }
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
        case 4739:
        {
            package_IMU_gyro(&data, &message);
            break;
        }
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
        case 4740:
        {
            package_IMU_magnetometer(&data, &message);
            break;
        }
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
        case 4741:
        {
            package_IMU_orientation(&data, &message);
            break;
        }
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
        case 4737:
        {
            package_IMU_altimeter(&data, &message);
            break;
        }
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_BMS0__
        case 306:
        {
            package_BMS0_module_voltages1(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
        case 307:
        {
            package_BMS0_module_voltages2(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
        case 308:
        {
            package_BMS0_module_voltages3(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
        case 309:
        {
            package_BMS0_module_voltages4(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
        case 310:
        {
            package_BMS0_module_voltages5(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
        case 311:
        {
            package_BMS0_module_voltages6(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
        case 304:
        {
            package_BMS0_pack_info(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
        case 296:
        {
            package_BMS0_temp1(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
        case 297:
        {
            package_BMS0_temp2(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS1__
        case 598:
        {
            package_BMS1_temp1(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS1__ */

#ifdef __DEVICE_BMS1__
        case 599:
        {
            package_BMS1_temp2(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS1__ */

#ifdef __DEVICE_BMS2__
        case 900:
        {
            package_BMS2_temp1(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS2__ */

#ifdef __DEVICE_BMS2__
        case 901:
        {
            package_BMS2_temp2(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS2__ */

#ifdef __DEVICE_BMS3__
        case 1298:
        {
            package_BMS3_temp1(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS3__ */

#ifdef __DEVICE_BMS3__
        case 1299:
        {
            package_BMS3_temp2(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS3__ */

#ifdef __DEVICE_BMS0__
        case 305:
        {
            package_BMS0_module_discharge(&data, &message);
            break;
        }
#endif /* __DEVICE_BMS0__ */

        default:
        {
            /* Error. */
        }
    }

    io_can_transmitMessage(&message);

    return;
}


#ifdef __DEVICE_GTW__
void package_GTW_requests(io_network_GTW_requests_S * data, io_can_message_S * message)
{
    message->numBytes = 1;
    message->address = 22;

    message->data[0] = (((*data.bms_state_request >> 0) & 0x01 ) << 0) | (((*data.transmit_request >> 0) & 0x01 ) << 1);
}
#endif /* __DEVICE_GTW__ */

#ifdef __DEVICE_IMU__
void package_IMU_accelerations(io_network_IMU_accelerations_S * data, io_can_message_S * message)
{
    message->numBytes = 7;
    message->address = 4736;

    message->data[6] = (((*data.accel_x >> 0) & 0xff ) << 0);
    message->data[5] = (((*data.accel_x >> 8) & 0xff ) << 0);
    message->data[4] = (((*data.accel_y >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.accel_y >> 8) & 0xff ) << 0);
    message->data[2] = (((*data.accel_z >> 0) & 0xff ) << 0);
    message->data[1] = (((*data.accel_z >> 8) & 0xff ) << 0);
    message->data[0] = (((*data.shake_accel >> 0) & 0xff ) << 0);
}
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_angular_positions(io_network_IMU_angular_positions_S * data, io_can_message_S * message)
{
    message->numBytes = 6;
    message->address = 4738;

    message->data[5] = (((*data.pitch_y >> 0) & 0xff ) << 0);
    message->data[4] = (((*data.pitch_y >> 8) & 0xff ) << 0);
    message->data[3] = (((*data.roll_x >> 0) & 0xff ) << 0);
    message->data[2] = (((*data.roll_x >> 8) & 0xff ) << 0);
    message->data[1] = (((*data.yaw_z >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.yaw_z >> 8) & 0xff ) << 0);
}
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_gyro(io_network_IMU_gyro_S * data, io_can_message_S * message)
{
    message->numBytes = 7;
    message->address = 4739;

    message->data[6] = (((*data.gyro_x >> 0) & 0xff ) << 0);
    message->data[5] = (((*data.gyro_x >> 8) & 0xff ) << 0);
    message->data[4] = (((*data.gyro_y >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.gyro_y >> 8) & 0xff ) << 0);
    message->data[2] = (((*data.gyro_z >> 0) & 0xff ) << 0);
    message->data[1] = (((*data.gyro_z >> 8) & 0xff ) << 0);
    message->data[0] = (((*data.shake_gyro >> 0) & 0xff ) << 0);
}
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_magnetometer(io_network_IMU_magnetometer_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 4740;

    message->data[7] = (((*data.flux_x >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.flux_x >> 8) & 0xff ) << 0);
    message->data[5] = (((*data.flux_y >> 0) & 0xff ) << 0);
    message->data[4] = (((*data.flux_y >> 8) & 0xff ) << 0);
    message->data[3] = (((*data.flux_z >> 0) & 0xff ) << 0);
    message->data[2] = (((*data.flux_z >> 8) & 0xff ) << 0);
    message->data[1] = (((*data.north >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.north >> 8) & 0xff ) << 0);
}
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_orientation(io_network_IMU_orientation_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 4741;

    message->data[7] = (((*data.orientation_x >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.orientation_x >> 8) & 0xff ) << 0);
    message->data[5] = (((*data.orientation_y >> 0) & 0xff ) << 0);
    message->data[4] = (((*data.orientation_y >> 8) & 0xff ) << 0);
    message->data[3] = (((*data.orientation_z >> 0) & 0xff ) << 0);
    message->data[2] = (((*data.orientation_z >> 8) & 0xff ) << 0);
    message->data[1] = (((*data.orientation_w >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.orientation_w >> 8) & 0xff ) << 0);
}
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
void package_IMU_altimeter(io_network_IMU_altimeter_S * data, io_can_message_S * message)
{
    message->numBytes = 4;
    message->address = 4737;

    message->data[3] = (((*data.altitude >> 0) & 0xff ) << 0);
    message->data[2] = (((*data.altitude >> 8) & 0xff ) << 0);
    message->data[1] = (((*data.altitude >> 16) & 0x0f ) << 0) | (((*data.imu_ambient_temp >> 0) & 0xff ) << 4);
    message->data[0] = (((*data.imu_ambient_temp >> 4) & 0xff ) << 0);
}
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_voltages1(io_network_BMS0_module_voltages1_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 306;

    message->data[7] = (((*data.module_v1 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.module_v1 >> 8) & 0x0f ) << 0) | (((*data.module_v2 >> 0) & 0xff ) << 4);
    message->data[5] = (((*data.module_v2 >> 4) & 0xff ) << 0);
    message->data[4] = (((*data.module_v3 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.module_v3 >> 8) & 0x0f ) << 0) | (((*data.module_v4 >> 0) & 0xff ) << 4);
    message->data[2] = (((*data.module_v4 >> 4) & 0xff ) << 0);
    message->data[1] = (((*data.module_v5 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.module_v5 >> 8) & 0x0f ) << 0);
}
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_voltages2(io_network_BMS0_module_voltages2_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 307;

    message->data[7] = (((*data.module_v6 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.module_v6 >> 8) & 0x0f ) << 0) | (((*data.module_v7 >> 0) & 0xff ) << 4);
    message->data[5] = (((*data.module_v7 >> 4) & 0xff ) << 0);
    message->data[4] = (((*data.module_v8 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.module_v8 >> 8) & 0x0f ) << 0) | (((*data.module_v9 >> 0) & 0xff ) << 4);
    message->data[2] = (((*data.module_v9 >> 4) & 0xff ) << 0);
    message->data[1] = (((*data.module_v10 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.module_v10 >> 8) & 0x0f ) << 0);
}
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_voltages3(io_network_BMS0_module_voltages3_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 308;

    message->data[7] = (((*data.module_v11 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.module_v11 >> 8) & 0x0f ) << 0) | (((*data.module_v12 >> 0) & 0xff ) << 4);
    message->data[5] = (((*data.module_v12 >> 4) & 0xff ) << 0);
    message->data[4] = (((*data.module_v13 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.module_v13 >> 8) & 0x0f ) << 0) | (((*data.module_v14 >> 0) & 0xff ) << 4);
    message->data[2] = (((*data.module_v14 >> 4) & 0xff ) << 0);
    message->data[1] = (((*data.module_v15 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.module_v15 >> 8) & 0x0f ) << 0);
}
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_voltages4(io_network_BMS0_module_voltages4_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 309;

    message->data[7] = (((*data.module_v16 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.module_v16 >> 8) & 0x0f ) << 0) | (((*data.module_v17 >> 0) & 0xff ) << 4);
    message->data[5] = (((*data.module_v17 >> 4) & 0xff ) << 0);
    message->data[4] = (((*data.module_v18 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.module_v18 >> 8) & 0x0f ) << 0) | (((*data.module_v19 >> 0) & 0xff ) << 4);
    message->data[2] = (((*data.module_v19 >> 4) & 0xff ) << 0);
    message->data[1] = (((*data.module_v20 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.module_v20 >> 8) & 0x0f ) << 0);
}
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_voltages5(io_network_BMS0_module_voltages5_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 310;

    message->data[7] = (((*data.module_v21 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.module_v21 >> 8) & 0x0f ) << 0) | (((*data.module_v22 >> 0) & 0xff ) << 4);
    message->data[5] = (((*data.module_v22 >> 4) & 0xff ) << 0);
    message->data[4] = (((*data.module_v23 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.module_v23 >> 8) & 0x0f ) << 0) | (((*data.module_v24 >> 0) & 0xff ) << 4);
    message->data[2] = (((*data.module_v24 >> 4) & 0xff ) << 0);
    message->data[1] = (((*data.module_v25 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.module_v25 >> 8) & 0x0f ) << 0);
}
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_voltages6(io_network_BMS0_module_voltages6_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 311;

    message->data[7] = (((*data.module_v26 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.module_v26 >> 8) & 0x0f ) << 0) | (((*data.module_v27 >> 0) & 0xff ) << 4);
    message->data[5] = (((*data.module_v27 >> 4) & 0xff ) << 0);
    message->data[4] = (((*data.module_v28 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.module_v28 >> 8) & 0x0f ) << 0) | (((*data.module_v29 >> 0) & 0xff ) << 4);
    message->data[2] = (((*data.module_v29 >> 4) & 0xff ) << 0);
    message->data[1] = (((*data.module_v30 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.module_v30 >> 8) & 0x0f ) << 0);
}
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_pack_info(io_network_BMS0_pack_info_S * data, io_can_message_S * message)
{
    message->numBytes = 7;
    message->address = 304;

    message->data[6] = (((*data.pack_current >> 0) & 0xff ) << 0);
    message->data[5] = (((*data.pack_current >> 8) & 0xff ) << 0);
    message->data[4] = (((*data.pack_voltage >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.pack_voltage >> 8) & 0x03 ) << 0) | (((*data.pack_power >> 0) & 0xff ) << 2);
    message->data[2] = (((*data.pack_power >> 6) & 0xff ) << 0);
    message->data[1] = (((*data.pack_power >> 14) & 0x3f ) << 0) | (((*data.pack_soc >> 0) & 0xff ) << 6);
    message->data[0] = (((*data.pack_soc >> 2) & 0x3f ) << 0);
}
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_temp1(io_network_BMS0_temp1_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 296;

    message->data[7] = (((*data.cell_temp1 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.cell_temp2 >> 0) & 0xff ) << 0);
    message->data[5] = (((*data.cell_temp3 >> 0) & 0xff ) << 0);
    message->data[4] = (((*data.cell_temp4 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.cell_temp5 >> 0) & 0xff ) << 0);
    message->data[2] = (((*data.cell_temp6 >> 0) & 0xff ) << 0);
    message->data[1] = (((*data.cell_temp7 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.cell_temp8 >> 0) & 0xff ) << 0);
}
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_temp2(io_network_BMS0_temp2_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 297;

    message->data[7] = (((*data.cell_temp9 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.cell_temp10 >> 0) & 0xff ) << 0);
    message->data[5] = (((*data.cell_temp11 >> 0) & 0xff ) << 0);
    message->data[4] = (((*data.cell_temp12 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.cell_temp13 >> 0) & 0xff ) << 0);
    message->data[2] = (((*data.cell_temp14 >> 0) & 0xff ) << 0);
    message->data[1] = (((*data.cell_temp15 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.bms0_ambient_temp >> 0) & 0xff ) << 0);
}
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS1__
void package_BMS1_temp1(io_network_BMS1_temp1_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 598;

    message->data[7] = (((*data.cell_temp16 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.cell_temp17 >> 0) & 0xff ) << 0);
    message->data[5] = (((*data.cell_temp18 >> 0) & 0xff ) << 0);
    message->data[4] = (((*data.cell_temp19 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.cell_temp20 >> 0) & 0xff ) << 0);
    message->data[2] = (((*data.cell_temp21 >> 0) & 0xff ) << 0);
    message->data[1] = (((*data.cell_temp22 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.cell_temp23 >> 0) & 0xff ) << 0);
}
#endif /* __DEVICE_BMS1__ */

#ifdef __DEVICE_BMS1__
void package_BMS1_temp2(io_network_BMS1_temp2_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 599;

    message->data[7] = (((*data.cell_temp24 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.cell_temp25 >> 0) & 0xff ) << 0);
    message->data[5] = (((*data.cell_temp26 >> 0) & 0xff ) << 0);
    message->data[4] = (((*data.cell_temp27 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.cell_temp28 >> 0) & 0xff ) << 0);
    message->data[2] = (((*data.cell_temp29 >> 0) & 0xff ) << 0);
    message->data[1] = (((*data.cell_temp30 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.bms1_ambient_temp >> 0) & 0xff ) << 0);
}
#endif /* __DEVICE_BMS1__ */

#ifdef __DEVICE_BMS2__
void package_BMS2_temp1(io_network_BMS2_temp1_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 900;

    message->data[7] = (((*data.cell_temp31 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.cell_temp32 >> 0) & 0xff ) << 0);
    message->data[5] = (((*data.cell_temp33 >> 0) & 0xff ) << 0);
    message->data[4] = (((*data.cell_temp34 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.cell_temp35 >> 0) & 0xff ) << 0);
    message->data[2] = (((*data.cell_temp36 >> 0) & 0xff ) << 0);
    message->data[1] = (((*data.cell_temp37 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.cell_temp38 >> 0) & 0xff ) << 0);
}
#endif /* __DEVICE_BMS2__ */

#ifdef __DEVICE_BMS2__
void package_BMS2_temp2(io_network_BMS2_temp2_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 901;

    message->data[7] = (((*data.cell_temp39 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.cell_temp40 >> 0) & 0xff ) << 0);
    message->data[5] = (((*data.cell_temp41 >> 0) & 0xff ) << 0);
    message->data[4] = (((*data.cell_temp42 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.cell_temp43 >> 0) & 0xff ) << 0);
    message->data[2] = (((*data.cell_temp44 >> 0) & 0xff ) << 0);
    message->data[1] = (((*data.cell_temp45 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.bms2_ambient_temp >> 0) & 0xff ) << 0);
}
#endif /* __DEVICE_BMS2__ */

#ifdef __DEVICE_BMS3__
void package_BMS3_temp1(io_network_BMS3_temp1_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 1298;

    message->data[7] = (((*data.cell_temp46 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.cell_temp47 >> 0) & 0xff ) << 0);
    message->data[5] = (((*data.cell_temp48 >> 0) & 0xff ) << 0);
    message->data[4] = (((*data.cell_temp49 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.cell_temp50 >> 0) & 0xff ) << 0);
    message->data[2] = (((*data.cell_temp51 >> 0) & 0xff ) << 0);
    message->data[1] = (((*data.cell_temp52 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.cell_temp53 >> 0) & 0xff ) << 0);
}
#endif /* __DEVICE_BMS3__ */

#ifdef __DEVICE_BMS3__
void package_BMS3_temp2(io_network_BMS3_temp2_S * data, io_can_message_S * message)
{
    message->numBytes = 8;
    message->address = 1299;

    message->data[7] = (((*data.cell_temp54 >> 0) & 0xff ) << 0);
    message->data[6] = (((*data.cell_temp55 >> 0) & 0xff ) << 0);
    message->data[5] = (((*data.cell_temp56 >> 0) & 0xff ) << 0);
    message->data[4] = (((*data.cell_temp57 >> 0) & 0xff ) << 0);
    message->data[3] = (((*data.cell_temp58 >> 0) & 0xff ) << 0);
    message->data[2] = (((*data.cell_temp59 >> 0) & 0xff ) << 0);
    message->data[1] = (((*data.cell_temp60 >> 0) & 0xff ) << 0);
    message->data[0] = (((*data.bms3_ambient_temp >> 0) & 0xff ) << 0);
}
#endif /* __DEVICE_BMS3__ */

#ifdef __DEVICE_BMS0__
void package_BMS0_module_discharge(io_network_BMS0_module_discharge_S * data, io_can_message_S * message)
{
    message->numBytes = 4;
    message->address = 305;

    message->data[3] = (((*data.module_discharge_8 >> 0) & 0x01 ) << 0) | (((*data.module_discharge_7 >> 0) & 0x01 ) << 1) | (((*data.module_discharge_6 >> 0) & 0x01 ) << 2) | (((*data.module_discharge_5 >> 0) & 0x01 ) << 3) | (((*data.module_discharge_4 >> 0) & 0x01 ) << 4) | (((*data.module_discharge_3 >> 0) & 0x01 ) << 5) | (((*data.module_discharge_2 >> 0) & 0x01 ) << 6) | (((*data.module_discharge_1 >> 0) & 0x01 ) << 7);
    message->data[2] = (((*data.module_discharge_16 >> 0) & 0x01 ) << 0) | (((*data.module_discharge_15 >> 0) & 0x01 ) << 1) | (((*data.module_discharge_14 >> 0) & 0x01 ) << 2) | (((*data.module_discharge_13 >> 0) & 0x01 ) << 3) | (((*data.module_discharge_12 >> 0) & 0x01 ) << 4) | (((*data.module_discharge_11 >> 0) & 0x01 ) << 5) | (((*data.module_discharge_10 >> 0) & 0x01 ) << 6) | (((*data.module_discharge_9 >> 0) & 0x01 ) << 7);
    message->data[1] = (((*data.module_discharge_24 >> 0) & 0x01 ) << 0) | (((*data.module_discharge_23 >> 0) & 0x01 ) << 1) | (((*data.module_discharge_22 >> 0) & 0x01 ) << 2) | (((*data.module_discharge_21 >> 0) & 0x01 ) << 3) | (((*data.module_discharge_20 >> 0) & 0x01 ) << 4) | (((*data.module_discharge_19 >> 0) & 0x01 ) << 5) | (((*data.module_discharge_18 >> 0) & 0x01 ) << 6) | (((*data.module_discharge_17 >> 0) & 0x01 ) << 7);
    message->data[0] = (((*data.module_discharge_30 >> 0) & 0x01 ) << 0) | (((*data.module_discharge_29 >> 0) & 0x01 ) << 1) | (((*data.module_discharge_28 >> 0) & 0x01 ) << 2) | (((*data.module_discharge_27 >> 0) & 0x01 ) << 3) | (((*data.module_discharge_26 >> 0) & 0x01 ) << 4) | (((*data.module_discharge_25 >> 0) & 0x01 ) << 5);
}
#endif /* __DEVICE_BMS0__ */
