/*
 * File: IO_networkManager.h
 * Created: 4/1/2017
 *
 * Responsible for collecting data from other applications and packaging the
 * data into formatted frames for transmission on the CAN bus.
*/

#ifndef IO_NETWORKMANAGER_H
#define IO_NETWORKMANAGER_H

#include <EVT_std_includes.h>

/* ============================================================================
 * Public Enumerated Type Definitions
 * ============================================================================
*/


/* ============================================================================
 * Public Structure Definitions
 * ============================================================================
*/

#ifdef __DEVICE_IMU__
typedef struct io_network_IMU_data1_S
{
    uint16_t accel_x;
    uint16_t accel_y;
    uint16_t pitch;
    uint8_t roll;
    int16_t yaw;
    uint16_t accel_z;
} io_network_IMU_data1_S;
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
typedef struct io_network_IMU_errors_S
{
    int8_t bar_read_error;
    int8_t bar_write_error;
    int8_t coprocessor_error;
    int8_t accel_error;
} io_network_IMU_errors_S;
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
typedef struct io_network_IMU_data2_S
{
    uint16_t altitude;
    uint8_t imu_temp;
    int16_t heading;
    int8_t shake_event_detection;
} io_network_IMU_data2_S;
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_BMS__
typedef struct io_network_BMS_data1_S
{
    int8_t cell_v1;
    int16_t cell_v2;
    int16_t cell_v3;
    int16_t cell_v4;
    int8_t cell_v0;
} io_network_BMS_data1_S;
#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
typedef struct io_network_BMS_data2_S
{
    int16_t cell_v5;
    int16_t cell_v6;
    int16_t cell_v7;
    int16_t cell_v8;
} io_network_BMS_data2_S;
#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
typedef struct io_network_BMS_data3_S
{
    int16_t cell_v9;
    int16_t cell_v10;
    int16_t cell_v11;
    int16_t cell_v12;
} io_network_BMS_data3_S;
#endif /* __DEVICE_BMS__ */

#ifdef __DEVICE_BMS__
typedef struct io_network_BMS_data4_S
{
    int16_t cell_v13;
    int16_t cell_v14;
    int16_t cell_v15;
    int16_t cell_v16;
} io_network_BMS_data4_S;
#endif /* __DEVICE_BMS__ */


/* ============================================================================
 * Public Function Declarations
 * ============================================================================
*/

/* Initializes the network manager IO layer. */
void io_networkManager_init();


/* Instructs the network manager to package a CAN data frame formatted based on
 * a CAN ID with data collected from an application and send it.
 *
 * Arguments:
 *  - id: The CAN message's bus ID.
 *  - data: A pointer to the collected data to package.
 */
void io_networkManager_processFrame(uint16_t id, void * data);

#endif /* IO_NETWORKMANAGER_H */
