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

#ifdef __DEVICE_GTW__
typedef struct io_network_GTW_requests_S
{
    int8_t transmit_request:1;
    int8_t bms_state_request:1;
} io_network_GTW_requests_S;
#endif /* __DEVICE_GTW__ */

#ifdef __DEVICE_IMU__
typedef struct io_network_IMU_accelerations_S
{
    uint16_t accel_x:16;
    uint16_t accel_y:16;
    uint16_t accel_z:16;
    int8_t shake_accel:8;
} io_network_IMU_accelerations_S;
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
typedef struct io_network_IMU_angular_positions_S
{
    uint16_t pitch_y:16;
    uint16_t roll_x:16;
    int16_t yaw_z:16;
} io_network_IMU_angular_positions_S;
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
typedef struct io_network_IMU_gyro_S
{
    uint16_t gyro_x:16;
    uint16_t gyro_y:16;
    uint16_t gyro_z:16;
    int8_t shake_gyro:8;
} io_network_IMU_gyro_S;
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
typedef struct io_network_IMU_magnetometer_S
{
    uint16_t flux_x:16;
    uint16_t flux_y:16;
    uint16_t flux_z:16;
    int16_t north:16;
} io_network_IMU_magnetometer_S;
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
typedef struct io_network_IMU_orientation_S
{
    uint16_t orientation_x:16;
    uint16_t orientation_y:16;
    uint16_t orientation_z:16;
    uint16_t orientation_w:16;
} io_network_IMU_orientation_S;
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_IMU__
typedef struct io_network_IMU_altimeter_S
{
    uint32_t altitude:20;
    uint16_t imu_ambient_temp:12;
} io_network_IMU_altimeter_S;
#endif /* __DEVICE_IMU__ */

#ifdef __DEVICE_BMS0__
typedef struct io_network_BMS0_module_voltages1_S
{
    int16_t module_v1:12;
    int16_t module_v2:12;
    int16_t module_v3:12;
    int16_t module_v4:12;
    int16_t module_v5:12;
} io_network_BMS0_module_voltages1_S;
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
typedef struct io_network_BMS0_module_voltages2_S
{
    int16_t module_v6:12;
    int16_t module_v7:12;
    int16_t module_v8:12;
    int16_t module_v9:12;
    int16_t module_v10:12;
} io_network_BMS0_module_voltages2_S;
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
typedef struct io_network_BMS0_module_voltages3_S
{
    int16_t module_v11:12;
    int16_t module_v12:12;
    int16_t module_v13:12;
    int16_t module_v14:12;
    int16_t module_v15:12;
} io_network_BMS0_module_voltages3_S;
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
typedef struct io_network_BMS0_module_voltages4_S
{
    int16_t module_v16:12;
    int16_t module_v17:12;
    int16_t module_v18:12;
    int16_t module_v19:12;
    int16_t module_v20:12;
} io_network_BMS0_module_voltages4_S;
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
typedef struct io_network_BMS0_module_voltages5_S
{
    int16_t module_v21:12;
    int16_t module_v22:12;
    int16_t module_v23:12;
    int16_t module_v24:12;
    int16_t module_v25:12;
} io_network_BMS0_module_voltages5_S;
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
typedef struct io_network_BMS0_module_voltages6_S
{
    int16_t module_v26:12;
    int16_t module_v27:12;
    int16_t module_v28:12;
    int16_t module_v29:12;
    int16_t module_v30:12;
} io_network_BMS0_module_voltages6_S;
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
typedef struct io_network_BMS0_pack_info_S
{
    int16_t pack_voltage:10;
    uint16_t pack_current:16;
    uint32_t pack_power:20;
    int8_t pack_soc:8;
} io_network_BMS0_pack_info_S;
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
typedef struct io_network_BMS0_temp1_S
{
    int8_t cell_temp1:8;
    int8_t cell_temp2:8;
    int8_t cell_temp3:8;
    int8_t cell_temp4:8;
    int8_t cell_temp5:8;
    int8_t cell_temp6:8;
    int8_t cell_temp7:8;
    int8_t cell_temp8:8;
} io_network_BMS0_temp1_S;
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS0__
typedef struct io_network_BMS0_temp2_S
{
    int8_t cell_temp9:8;
    int8_t cell_temp10:8;
    int8_t cell_temp11:8;
    int8_t cell_temp12:8;
    int8_t cell_temp13:8;
    int8_t cell_temp14:8;
    int8_t cell_temp15:8;
    uint8_t bms0_ambient_temp:8;
} io_network_BMS0_temp2_S;
#endif /* __DEVICE_BMS0__ */

#ifdef __DEVICE_BMS1__
typedef struct io_network_BMS1_temp1_S
{
    int8_t cell_temp16:8;
    int8_t cell_temp17:8;
    int8_t cell_temp18:8;
    int8_t cell_temp19:8;
    int8_t cell_temp20:8;
    int8_t cell_temp21:8;
    int8_t cell_temp22:8;
    int8_t cell_temp23:8;
} io_network_BMS1_temp1_S;
#endif /* __DEVICE_BMS1__ */

#ifdef __DEVICE_BMS1__
typedef struct io_network_BMS1_temp2_S
{
    int8_t cell_temp24:8;
    int8_t cell_temp25:8;
    int8_t cell_temp26:8;
    int8_t cell_temp27:8;
    int8_t cell_temp28:8;
    int8_t cell_temp29:8;
    int8_t cell_temp30:8;
    uint8_t bms1_ambient_temp:8;
} io_network_BMS1_temp2_S;
#endif /* __DEVICE_BMS1__ */

#ifdef __DEVICE_BMS2__
typedef struct io_network_BMS2_temp1_S
{
    int8_t cell_temp31:8;
    int8_t cell_temp32:8;
    int8_t cell_temp33:8;
    int8_t cell_temp34:8;
    int8_t cell_temp35:8;
    int8_t cell_temp36:8;
    int8_t cell_temp37:8;
    int8_t cell_temp38:8;
} io_network_BMS2_temp1_S;
#endif /* __DEVICE_BMS2__ */

#ifdef __DEVICE_BMS2__
typedef struct io_network_BMS2_temp2_S
{
    int8_t cell_temp39:8;
    int8_t cell_temp40:8;
    int8_t cell_temp41:8;
    int8_t cell_temp42:8;
    int8_t cell_temp43:8;
    int8_t cell_temp44:8;
    int8_t cell_temp45:8;
    uint8_t bms2_ambient_temp:8;
} io_network_BMS2_temp2_S;
#endif /* __DEVICE_BMS2__ */

#ifdef __DEVICE_BMS3__
typedef struct io_network_BMS3_temp1_S
{
    int8_t cell_temp46:8;
    int8_t cell_temp47:8;
    int8_t cell_temp48:8;
    int8_t cell_temp49:8;
    int8_t cell_temp50:8;
    int8_t cell_temp51:8;
    int8_t cell_temp52:8;
    int8_t cell_temp53:8;
} io_network_BMS3_temp1_S;
#endif /* __DEVICE_BMS3__ */

#ifdef __DEVICE_BMS3__
typedef struct io_network_BMS3_temp2_S
{
    int8_t cell_temp54:8;
    int8_t cell_temp55:8;
    int8_t cell_temp56:8;
    int8_t cell_temp57:8;
    int8_t cell_temp58:8;
    int8_t cell_temp59:8;
    int8_t cell_temp60:8;
    uint8_t bms3_ambient_temp:8;
} io_network_BMS3_temp2_S;
#endif /* __DEVICE_BMS3__ */

#ifdef __DEVICE_BMS0__
typedef struct io_network_BMS0_module_discharge_S
{
    int8_t module_discharge_1:1;
    int8_t module_discharge_2:1;
    int8_t module_discharge_3:1;
    int8_t module_discharge_4:1;
    int8_t module_discharge_5:1;
    int8_t module_discharge_6:1;
    int8_t module_discharge_7:1;
    int8_t module_discharge_8:1;
    int8_t module_discharge_9:1;
    int8_t module_discharge_10:1;
    int8_t module_discharge_11:1;
    int8_t module_discharge_12:1;
    int8_t module_discharge_13:1;
    int8_t module_discharge_14:1;
    int8_t module_discharge_15:1;
    int8_t module_discharge_16:1;
    int8_t module_discharge_17:1;
    int8_t module_discharge_18:1;
    int8_t module_discharge_19:1;
    int8_t module_discharge_20:1;
    int8_t module_discharge_21:1;
    int8_t module_discharge_22:1;
    int8_t module_discharge_23:1;
    int8_t module_discharge_24:1;
    int8_t module_discharge_25:1;
    int8_t module_discharge_26:1;
    int8_t module_discharge_27:1;
    int8_t module_discharge_28:1;
    int8_t module_discharge_29:1;
    int8_t module_discharge_30:1;
} io_network_BMS0_module_discharge_S;
#endif /* __DEVICE_BMS0__ */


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
