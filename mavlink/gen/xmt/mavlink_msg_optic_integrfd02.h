#pragma once
// MESSAGE OPTIC_INTEGRFD02 PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_OPTIC_INTEGRFD02 13004


typedef struct __mavlink_optic_integrfd02_t {
 int64_t utc_us; /*< [ms] utc */
 float ang_vel_x; /*< [degree/second] X-axis angular velocity of vehicle*/
 float ang_vel_y; /*< [degree/second] Y-axis-axis angular velocity of carrier machine system*/
 float ang_vel_z; /*< [degree/second] Z-axis angular velocity of carrier machine system*/
 float ang_acc_x; /*< [m/s2] X-orient acceleration*/
 float ang_acc_y; /*< [m/s2] Y-orient acceleration*/
 float ang_acc_z; /*< [m/s2] Z-orient acceleration*/
 int32_t latitude; /*< [degree] latitude, [-90,90], LSB：10e-7*/
 int32_t longitude; /*< [degree] longitude, [-180,180], LSB：10e-7*/
 float atitude; /*< [m] atitude*/
 int16_t speed_N; /*< [m/s] north speed of vehicle,	LSB：0.01*/
 int16_t speed_E; /*< [m/s] east speed of vehicle, LSB：0.01*/
 int16_t speed_G; /*< [m/s]  ground speed of vehicle, LSB：0.01*/
 int16_t roll; /*< [degree] Yaw of vehicle, [-180,180], LSB：0.01*/
 int16_t pitch; /*< [degree] Pitch of vehicle, [-90,90], LSB：0.01*/
 uint16_t yaw; /*< [degree] Campass of vehicle, [0,360], LSB：0.01*/
 int16_t roll_iner; /*< [degree] Pure inertia roll angle, [-180,180], LSB：0.01*/
 int16_t pitch_iner; /*< [degree] Pure inertia pitch angle, [-90,90], LSB：0.01*/
 uint16_t yaw_iner; /*< [degree] Pure inertia yaw angle, [0,360], LSB：0.01*/
 int16_t roll_attitude; /*< [degree] Attitude roll angle, [-180,180], LSB：0.01*/
 int16_t pitch_attitude; /*< [degree] Attitude pitch angle, [-90,90], LSB：0.01*/
 uint16_t yaw_attitude; /*< [degree] Attitude yaw angle, [0,360], LSB：0.01*/
 uint8_t work_status; /*<  Work status： Bit0, 0：对准 1：导航; Bit1~2, 00：wait 01：粗对准 10：精对准 11：对准故障; Bit3~4, 00: 纯惯性导航信息 01: M_BD/惯性组合导航信息 10: S_BD/惯性组合导航信息 11: 预留; Bit5 滤波状态字预留; Bit6-7, 1: 对准精度等级I(精度最高) 02: 对准精度等级II 03: 对准精度等级III(精度最差，退出流程)*/
 uint8_t nav_deceived_f; /*<  Navigation deceived flag, Equal to 1 indicates being deceived; Equal to 0 indicates normal operation. This symbol is mainly aimed at identifying whether satellite navigation has been deceived by combining navigation or inertial navigation*/
 uint8_t sensor_flag; /*<  Sensor flag, 1：故障，0：正常; Bit0：X陀螺状态，Bit1：Y陀螺状态, Bit2：Z陀螺状态, Bit3：陀螺采集板状态, Bit4：X加表状态, Bit5：Y加表状态, Bit6：Z加表状态, Bit7：加表采集板状态*/
 uint8_t seq; /*<  fram sequence*/
 uint8_t correct_flag; /*<  Sensor flag, 0：disable，1：enable*/
} mavlink_optic_integrfd02_t;

#define MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN 73
#define MAVLINK_MSG_ID_OPTIC_INTEGRFD02_MIN_LEN 73
#define MAVLINK_MSG_ID_13004_LEN 73
#define MAVLINK_MSG_ID_13004_MIN_LEN 73

#define MAVLINK_MSG_ID_OPTIC_INTEGRFD02_CRC 222
#define MAVLINK_MSG_ID_13004_CRC 222



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_OPTIC_INTEGRFD02 { \
    13004, \
    "OPTIC_INTEGRFD02", \
    27, \
    {  { "work_status", NULL, MAVLINK_TYPE_UINT8_T, 0, 68, offsetof(mavlink_optic_integrfd02_t, work_status) }, \
         { "ang_vel_x", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_optic_integrfd02_t, ang_vel_x) }, \
         { "ang_vel_y", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_optic_integrfd02_t, ang_vel_y) }, \
         { "ang_vel_z", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_optic_integrfd02_t, ang_vel_z) }, \
         { "ang_acc_x", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_optic_integrfd02_t, ang_acc_x) }, \
         { "ang_acc_y", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_optic_integrfd02_t, ang_acc_y) }, \
         { "ang_acc_z", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_optic_integrfd02_t, ang_acc_z) }, \
         { "latitude", NULL, MAVLINK_TYPE_INT32_T, 0, 32, offsetof(mavlink_optic_integrfd02_t, latitude) }, \
         { "longitude", NULL, MAVLINK_TYPE_INT32_T, 0, 36, offsetof(mavlink_optic_integrfd02_t, longitude) }, \
         { "atitude", NULL, MAVLINK_TYPE_FLOAT, 0, 40, offsetof(mavlink_optic_integrfd02_t, atitude) }, \
         { "speed_N", NULL, MAVLINK_TYPE_INT16_T, 0, 44, offsetof(mavlink_optic_integrfd02_t, speed_N) }, \
         { "speed_E", NULL, MAVLINK_TYPE_INT16_T, 0, 46, offsetof(mavlink_optic_integrfd02_t, speed_E) }, \
         { "speed_G", NULL, MAVLINK_TYPE_INT16_T, 0, 48, offsetof(mavlink_optic_integrfd02_t, speed_G) }, \
         { "roll", NULL, MAVLINK_TYPE_INT16_T, 0, 50, offsetof(mavlink_optic_integrfd02_t, roll) }, \
         { "pitch", NULL, MAVLINK_TYPE_INT16_T, 0, 52, offsetof(mavlink_optic_integrfd02_t, pitch) }, \
         { "yaw", NULL, MAVLINK_TYPE_UINT16_T, 0, 54, offsetof(mavlink_optic_integrfd02_t, yaw) }, \
         { "roll_iner", NULL, MAVLINK_TYPE_INT16_T, 0, 56, offsetof(mavlink_optic_integrfd02_t, roll_iner) }, \
         { "pitch_iner", NULL, MAVLINK_TYPE_INT16_T, 0, 58, offsetof(mavlink_optic_integrfd02_t, pitch_iner) }, \
         { "yaw_iner", NULL, MAVLINK_TYPE_UINT16_T, 0, 60, offsetof(mavlink_optic_integrfd02_t, yaw_iner) }, \
         { "roll_attitude", NULL, MAVLINK_TYPE_INT16_T, 0, 62, offsetof(mavlink_optic_integrfd02_t, roll_attitude) }, \
         { "pitch_attitude", NULL, MAVLINK_TYPE_INT16_T, 0, 64, offsetof(mavlink_optic_integrfd02_t, pitch_attitude) }, \
         { "yaw_attitude", NULL, MAVLINK_TYPE_UINT16_T, 0, 66, offsetof(mavlink_optic_integrfd02_t, yaw_attitude) }, \
         { "nav_deceived_f", NULL, MAVLINK_TYPE_UINT8_T, 0, 69, offsetof(mavlink_optic_integrfd02_t, nav_deceived_f) }, \
         { "sensor_flag", NULL, MAVLINK_TYPE_UINT8_T, 0, 70, offsetof(mavlink_optic_integrfd02_t, sensor_flag) }, \
         { "seq", NULL, MAVLINK_TYPE_UINT8_T, 0, 71, offsetof(mavlink_optic_integrfd02_t, seq) }, \
         { "correct_flag", NULL, MAVLINK_TYPE_UINT8_T, 0, 72, offsetof(mavlink_optic_integrfd02_t, correct_flag) }, \
         { "utc_us", NULL, MAVLINK_TYPE_INT64_T, 0, 0, offsetof(mavlink_optic_integrfd02_t, utc_us) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_OPTIC_INTEGRFD02 { \
    "OPTIC_INTEGRFD02", \
    27, \
    {  { "work_status", NULL, MAVLINK_TYPE_UINT8_T, 0, 68, offsetof(mavlink_optic_integrfd02_t, work_status) }, \
         { "ang_vel_x", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_optic_integrfd02_t, ang_vel_x) }, \
         { "ang_vel_y", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_optic_integrfd02_t, ang_vel_y) }, \
         { "ang_vel_z", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_optic_integrfd02_t, ang_vel_z) }, \
         { "ang_acc_x", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_optic_integrfd02_t, ang_acc_x) }, \
         { "ang_acc_y", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_optic_integrfd02_t, ang_acc_y) }, \
         { "ang_acc_z", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_optic_integrfd02_t, ang_acc_z) }, \
         { "latitude", NULL, MAVLINK_TYPE_INT32_T, 0, 32, offsetof(mavlink_optic_integrfd02_t, latitude) }, \
         { "longitude", NULL, MAVLINK_TYPE_INT32_T, 0, 36, offsetof(mavlink_optic_integrfd02_t, longitude) }, \
         { "atitude", NULL, MAVLINK_TYPE_FLOAT, 0, 40, offsetof(mavlink_optic_integrfd02_t, atitude) }, \
         { "speed_N", NULL, MAVLINK_TYPE_INT16_T, 0, 44, offsetof(mavlink_optic_integrfd02_t, speed_N) }, \
         { "speed_E", NULL, MAVLINK_TYPE_INT16_T, 0, 46, offsetof(mavlink_optic_integrfd02_t, speed_E) }, \
         { "speed_G", NULL, MAVLINK_TYPE_INT16_T, 0, 48, offsetof(mavlink_optic_integrfd02_t, speed_G) }, \
         { "roll", NULL, MAVLINK_TYPE_INT16_T, 0, 50, offsetof(mavlink_optic_integrfd02_t, roll) }, \
         { "pitch", NULL, MAVLINK_TYPE_INT16_T, 0, 52, offsetof(mavlink_optic_integrfd02_t, pitch) }, \
         { "yaw", NULL, MAVLINK_TYPE_UINT16_T, 0, 54, offsetof(mavlink_optic_integrfd02_t, yaw) }, \
         { "roll_iner", NULL, MAVLINK_TYPE_INT16_T, 0, 56, offsetof(mavlink_optic_integrfd02_t, roll_iner) }, \
         { "pitch_iner", NULL, MAVLINK_TYPE_INT16_T, 0, 58, offsetof(mavlink_optic_integrfd02_t, pitch_iner) }, \
         { "yaw_iner", NULL, MAVLINK_TYPE_UINT16_T, 0, 60, offsetof(mavlink_optic_integrfd02_t, yaw_iner) }, \
         { "roll_attitude", NULL, MAVLINK_TYPE_INT16_T, 0, 62, offsetof(mavlink_optic_integrfd02_t, roll_attitude) }, \
         { "pitch_attitude", NULL, MAVLINK_TYPE_INT16_T, 0, 64, offsetof(mavlink_optic_integrfd02_t, pitch_attitude) }, \
         { "yaw_attitude", NULL, MAVLINK_TYPE_UINT16_T, 0, 66, offsetof(mavlink_optic_integrfd02_t, yaw_attitude) }, \
         { "nav_deceived_f", NULL, MAVLINK_TYPE_UINT8_T, 0, 69, offsetof(mavlink_optic_integrfd02_t, nav_deceived_f) }, \
         { "sensor_flag", NULL, MAVLINK_TYPE_UINT8_T, 0, 70, offsetof(mavlink_optic_integrfd02_t, sensor_flag) }, \
         { "seq", NULL, MAVLINK_TYPE_UINT8_T, 0, 71, offsetof(mavlink_optic_integrfd02_t, seq) }, \
         { "correct_flag", NULL, MAVLINK_TYPE_UINT8_T, 0, 72, offsetof(mavlink_optic_integrfd02_t, correct_flag) }, \
         { "utc_us", NULL, MAVLINK_TYPE_INT64_T, 0, 0, offsetof(mavlink_optic_integrfd02_t, utc_us) }, \
         } \
}
#endif

/**
 * @brief Pack a optic_integrfd02 message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param work_status  Work status： Bit0, 0：对准 1：导航; Bit1~2, 00：wait 01：粗对准 10：精对准 11：对准故障; Bit3~4, 00: 纯惯性导航信息 01: M_BD/惯性组合导航信息 10: S_BD/惯性组合导航信息 11: 预留; Bit5 滤波状态字预留; Bit6-7, 1: 对准精度等级I(精度最高) 02: 对准精度等级II 03: 对准精度等级III(精度最差，退出流程)
 * @param ang_vel_x [degree/second] X-axis angular velocity of vehicle
 * @param ang_vel_y [degree/second] Y-axis-axis angular velocity of carrier machine system
 * @param ang_vel_z [degree/second] Z-axis angular velocity of carrier machine system
 * @param ang_acc_x [m/s2] X-orient acceleration
 * @param ang_acc_y [m/s2] Y-orient acceleration
 * @param ang_acc_z [m/s2] Z-orient acceleration
 * @param latitude [degree] latitude, [-90,90], LSB：10e-7
 * @param longitude [degree] longitude, [-180,180], LSB：10e-7
 * @param atitude [m] atitude
 * @param speed_N [m/s] north speed of vehicle,	LSB：0.01
 * @param speed_E [m/s] east speed of vehicle, LSB：0.01
 * @param speed_G [m/s]  ground speed of vehicle, LSB：0.01
 * @param roll [degree] Yaw of vehicle, [-180,180], LSB：0.01
 * @param pitch [degree] Pitch of vehicle, [-90,90], LSB：0.01
 * @param yaw [degree] Campass of vehicle, [0,360], LSB：0.01
 * @param roll_iner [degree] Pure inertia roll angle, [-180,180], LSB：0.01
 * @param pitch_iner [degree] Pure inertia pitch angle, [-90,90], LSB：0.01
 * @param yaw_iner [degree] Pure inertia yaw angle, [0,360], LSB：0.01
 * @param roll_attitude [degree] Attitude roll angle, [-180,180], LSB：0.01
 * @param pitch_attitude [degree] Attitude pitch angle, [-90,90], LSB：0.01
 * @param yaw_attitude [degree] Attitude yaw angle, [0,360], LSB：0.01
 * @param nav_deceived_f  Navigation deceived flag, Equal to 1 indicates being deceived; Equal to 0 indicates normal operation. This symbol is mainly aimed at identifying whether satellite navigation has been deceived by combining navigation or inertial navigation
 * @param sensor_flag  Sensor flag, 1：故障，0：正常; Bit0：X陀螺状态，Bit1：Y陀螺状态, Bit2：Z陀螺状态, Bit3：陀螺采集板状态, Bit4：X加表状态, Bit5：Y加表状态, Bit6：Z加表状态, Bit7：加表采集板状态
 * @param seq  fram sequence
 * @param correct_flag  Sensor flag, 0：disable，1：enable
 * @param utc_us [ms] utc 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_optic_integrfd02_pack(uint32_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t work_status, float ang_vel_x, float ang_vel_y, float ang_vel_z, float ang_acc_x, float ang_acc_y, float ang_acc_z, int32_t latitude, int32_t longitude, float atitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, int16_t roll, int16_t pitch, uint16_t yaw, int16_t roll_iner, int16_t pitch_iner, uint16_t yaw_iner, int16_t roll_attitude, int16_t pitch_attitude, uint16_t yaw_attitude, uint8_t nav_deceived_f, uint8_t sensor_flag, uint8_t seq, uint8_t correct_flag, int64_t utc_us)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN];
    _mav_put_int64_t(buf, 0, utc_us);
    _mav_put_float(buf, 8, ang_vel_x);
    _mav_put_float(buf, 12, ang_vel_y);
    _mav_put_float(buf, 16, ang_vel_z);
    _mav_put_float(buf, 20, ang_acc_x);
    _mav_put_float(buf, 24, ang_acc_y);
    _mav_put_float(buf, 28, ang_acc_z);
    _mav_put_int32_t(buf, 32, latitude);
    _mav_put_int32_t(buf, 36, longitude);
    _mav_put_float(buf, 40, atitude);
    _mav_put_int16_t(buf, 44, speed_N);
    _mav_put_int16_t(buf, 46, speed_E);
    _mav_put_int16_t(buf, 48, speed_G);
    _mav_put_int16_t(buf, 50, roll);
    _mav_put_int16_t(buf, 52, pitch);
    _mav_put_uint16_t(buf, 54, yaw);
    _mav_put_int16_t(buf, 56, roll_iner);
    _mav_put_int16_t(buf, 58, pitch_iner);
    _mav_put_uint16_t(buf, 60, yaw_iner);
    _mav_put_int16_t(buf, 62, roll_attitude);
    _mav_put_int16_t(buf, 64, pitch_attitude);
    _mav_put_uint16_t(buf, 66, yaw_attitude);
    _mav_put_uint8_t(buf, 68, work_status);
    _mav_put_uint8_t(buf, 69, nav_deceived_f);
    _mav_put_uint8_t(buf, 70, sensor_flag);
    _mav_put_uint8_t(buf, 71, seq);
    _mav_put_uint8_t(buf, 72, correct_flag);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN);
#else
    mavlink_optic_integrfd02_t packet;
    packet.utc_us = utc_us;
    packet.ang_vel_x = ang_vel_x;
    packet.ang_vel_y = ang_vel_y;
    packet.ang_vel_z = ang_vel_z;
    packet.ang_acc_x = ang_acc_x;
    packet.ang_acc_y = ang_acc_y;
    packet.ang_acc_z = ang_acc_z;
    packet.latitude = latitude;
    packet.longitude = longitude;
    packet.atitude = atitude;
    packet.speed_N = speed_N;
    packet.speed_E = speed_E;
    packet.speed_G = speed_G;
    packet.roll = roll;
    packet.pitch = pitch;
    packet.yaw = yaw;
    packet.roll_iner = roll_iner;
    packet.pitch_iner = pitch_iner;
    packet.yaw_iner = yaw_iner;
    packet.roll_attitude = roll_attitude;
    packet.pitch_attitude = pitch_attitude;
    packet.yaw_attitude = yaw_attitude;
    packet.work_status = work_status;
    packet.nav_deceived_f = nav_deceived_f;
    packet.sensor_flag = sensor_flag;
    packet.seq = seq;
    packet.correct_flag = correct_flag;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_OPTIC_INTEGRFD02;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_MIN_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_CRC);
}

/**
 * @brief Pack a optic_integrfd02 message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param work_status  Work status： Bit0, 0：对准 1：导航; Bit1~2, 00：wait 01：粗对准 10：精对准 11：对准故障; Bit3~4, 00: 纯惯性导航信息 01: M_BD/惯性组合导航信息 10: S_BD/惯性组合导航信息 11: 预留; Bit5 滤波状态字预留; Bit6-7, 1: 对准精度等级I(精度最高) 02: 对准精度等级II 03: 对准精度等级III(精度最差，退出流程)
 * @param ang_vel_x [degree/second] X-axis angular velocity of vehicle
 * @param ang_vel_y [degree/second] Y-axis-axis angular velocity of carrier machine system
 * @param ang_vel_z [degree/second] Z-axis angular velocity of carrier machine system
 * @param ang_acc_x [m/s2] X-orient acceleration
 * @param ang_acc_y [m/s2] Y-orient acceleration
 * @param ang_acc_z [m/s2] Z-orient acceleration
 * @param latitude [degree] latitude, [-90,90], LSB：10e-7
 * @param longitude [degree] longitude, [-180,180], LSB：10e-7
 * @param atitude [m] atitude
 * @param speed_N [m/s] north speed of vehicle,	LSB：0.01
 * @param speed_E [m/s] east speed of vehicle, LSB：0.01
 * @param speed_G [m/s]  ground speed of vehicle, LSB：0.01
 * @param roll [degree] Yaw of vehicle, [-180,180], LSB：0.01
 * @param pitch [degree] Pitch of vehicle, [-90,90], LSB：0.01
 * @param yaw [degree] Campass of vehicle, [0,360], LSB：0.01
 * @param roll_iner [degree] Pure inertia roll angle, [-180,180], LSB：0.01
 * @param pitch_iner [degree] Pure inertia pitch angle, [-90,90], LSB：0.01
 * @param yaw_iner [degree] Pure inertia yaw angle, [0,360], LSB：0.01
 * @param roll_attitude [degree] Attitude roll angle, [-180,180], LSB：0.01
 * @param pitch_attitude [degree] Attitude pitch angle, [-90,90], LSB：0.01
 * @param yaw_attitude [degree] Attitude yaw angle, [0,360], LSB：0.01
 * @param nav_deceived_f  Navigation deceived flag, Equal to 1 indicates being deceived; Equal to 0 indicates normal operation. This symbol is mainly aimed at identifying whether satellite navigation has been deceived by combining navigation or inertial navigation
 * @param sensor_flag  Sensor flag, 1：故障，0：正常; Bit0：X陀螺状态，Bit1：Y陀螺状态, Bit2：Z陀螺状态, Bit3：陀螺采集板状态, Bit4：X加表状态, Bit5：Y加表状态, Bit6：Z加表状态, Bit7：加表采集板状态
 * @param seq  fram sequence
 * @param correct_flag  Sensor flag, 0：disable，1：enable
 * @param utc_us [ms] utc 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_optic_integrfd02_pack_status(uint32_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint8_t work_status, float ang_vel_x, float ang_vel_y, float ang_vel_z, float ang_acc_x, float ang_acc_y, float ang_acc_z, int32_t latitude, int32_t longitude, float atitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, int16_t roll, int16_t pitch, uint16_t yaw, int16_t roll_iner, int16_t pitch_iner, uint16_t yaw_iner, int16_t roll_attitude, int16_t pitch_attitude, uint16_t yaw_attitude, uint8_t nav_deceived_f, uint8_t sensor_flag, uint8_t seq, uint8_t correct_flag, int64_t utc_us)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN];
    _mav_put_int64_t(buf, 0, utc_us);
    _mav_put_float(buf, 8, ang_vel_x);
    _mav_put_float(buf, 12, ang_vel_y);
    _mav_put_float(buf, 16, ang_vel_z);
    _mav_put_float(buf, 20, ang_acc_x);
    _mav_put_float(buf, 24, ang_acc_y);
    _mav_put_float(buf, 28, ang_acc_z);
    _mav_put_int32_t(buf, 32, latitude);
    _mav_put_int32_t(buf, 36, longitude);
    _mav_put_float(buf, 40, atitude);
    _mav_put_int16_t(buf, 44, speed_N);
    _mav_put_int16_t(buf, 46, speed_E);
    _mav_put_int16_t(buf, 48, speed_G);
    _mav_put_int16_t(buf, 50, roll);
    _mav_put_int16_t(buf, 52, pitch);
    _mav_put_uint16_t(buf, 54, yaw);
    _mav_put_int16_t(buf, 56, roll_iner);
    _mav_put_int16_t(buf, 58, pitch_iner);
    _mav_put_uint16_t(buf, 60, yaw_iner);
    _mav_put_int16_t(buf, 62, roll_attitude);
    _mav_put_int16_t(buf, 64, pitch_attitude);
    _mav_put_uint16_t(buf, 66, yaw_attitude);
    _mav_put_uint8_t(buf, 68, work_status);
    _mav_put_uint8_t(buf, 69, nav_deceived_f);
    _mav_put_uint8_t(buf, 70, sensor_flag);
    _mav_put_uint8_t(buf, 71, seq);
    _mav_put_uint8_t(buf, 72, correct_flag);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN);
#else
    mavlink_optic_integrfd02_t packet;
    packet.utc_us = utc_us;
    packet.ang_vel_x = ang_vel_x;
    packet.ang_vel_y = ang_vel_y;
    packet.ang_vel_z = ang_vel_z;
    packet.ang_acc_x = ang_acc_x;
    packet.ang_acc_y = ang_acc_y;
    packet.ang_acc_z = ang_acc_z;
    packet.latitude = latitude;
    packet.longitude = longitude;
    packet.atitude = atitude;
    packet.speed_N = speed_N;
    packet.speed_E = speed_E;
    packet.speed_G = speed_G;
    packet.roll = roll;
    packet.pitch = pitch;
    packet.yaw = yaw;
    packet.roll_iner = roll_iner;
    packet.pitch_iner = pitch_iner;
    packet.yaw_iner = yaw_iner;
    packet.roll_attitude = roll_attitude;
    packet.pitch_attitude = pitch_attitude;
    packet.yaw_attitude = yaw_attitude;
    packet.work_status = work_status;
    packet.nav_deceived_f = nav_deceived_f;
    packet.sensor_flag = sensor_flag;
    packet.seq = seq;
    packet.correct_flag = correct_flag;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_OPTIC_INTEGRFD02;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_MIN_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_MIN_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN, 0);
#endif
}

/**
 * @brief Pack a optic_integrfd02 message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param work_status  Work status： Bit0, 0：对准 1：导航; Bit1~2, 00：wait 01：粗对准 10：精对准 11：对准故障; Bit3~4, 00: 纯惯性导航信息 01: M_BD/惯性组合导航信息 10: S_BD/惯性组合导航信息 11: 预留; Bit5 滤波状态字预留; Bit6-7, 1: 对准精度等级I(精度最高) 02: 对准精度等级II 03: 对准精度等级III(精度最差，退出流程)
 * @param ang_vel_x [degree/second] X-axis angular velocity of vehicle
 * @param ang_vel_y [degree/second] Y-axis-axis angular velocity of carrier machine system
 * @param ang_vel_z [degree/second] Z-axis angular velocity of carrier machine system
 * @param ang_acc_x [m/s2] X-orient acceleration
 * @param ang_acc_y [m/s2] Y-orient acceleration
 * @param ang_acc_z [m/s2] Z-orient acceleration
 * @param latitude [degree] latitude, [-90,90], LSB：10e-7
 * @param longitude [degree] longitude, [-180,180], LSB：10e-7
 * @param atitude [m] atitude
 * @param speed_N [m/s] north speed of vehicle,	LSB：0.01
 * @param speed_E [m/s] east speed of vehicle, LSB：0.01
 * @param speed_G [m/s]  ground speed of vehicle, LSB：0.01
 * @param roll [degree] Yaw of vehicle, [-180,180], LSB：0.01
 * @param pitch [degree] Pitch of vehicle, [-90,90], LSB：0.01
 * @param yaw [degree] Campass of vehicle, [0,360], LSB：0.01
 * @param roll_iner [degree] Pure inertia roll angle, [-180,180], LSB：0.01
 * @param pitch_iner [degree] Pure inertia pitch angle, [-90,90], LSB：0.01
 * @param yaw_iner [degree] Pure inertia yaw angle, [0,360], LSB：0.01
 * @param roll_attitude [degree] Attitude roll angle, [-180,180], LSB：0.01
 * @param pitch_attitude [degree] Attitude pitch angle, [-90,90], LSB：0.01
 * @param yaw_attitude [degree] Attitude yaw angle, [0,360], LSB：0.01
 * @param nav_deceived_f  Navigation deceived flag, Equal to 1 indicates being deceived; Equal to 0 indicates normal operation. This symbol is mainly aimed at identifying whether satellite navigation has been deceived by combining navigation or inertial navigation
 * @param sensor_flag  Sensor flag, 1：故障，0：正常; Bit0：X陀螺状态，Bit1：Y陀螺状态, Bit2：Z陀螺状态, Bit3：陀螺采集板状态, Bit4：X加表状态, Bit5：Y加表状态, Bit6：Z加表状态, Bit7：加表采集板状态
 * @param seq  fram sequence
 * @param correct_flag  Sensor flag, 0：disable，1：enable
 * @param utc_us [ms] utc 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_optic_integrfd02_pack_chan(uint32_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t work_status,float ang_vel_x,float ang_vel_y,float ang_vel_z,float ang_acc_x,float ang_acc_y,float ang_acc_z,int32_t latitude,int32_t longitude,float atitude,int16_t speed_N,int16_t speed_E,int16_t speed_G,int16_t roll,int16_t pitch,uint16_t yaw,int16_t roll_iner,int16_t pitch_iner,uint16_t yaw_iner,int16_t roll_attitude,int16_t pitch_attitude,uint16_t yaw_attitude,uint8_t nav_deceived_f,uint8_t sensor_flag,uint8_t seq,uint8_t correct_flag,int64_t utc_us)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN];
    _mav_put_int64_t(buf, 0, utc_us);
    _mav_put_float(buf, 8, ang_vel_x);
    _mav_put_float(buf, 12, ang_vel_y);
    _mav_put_float(buf, 16, ang_vel_z);
    _mav_put_float(buf, 20, ang_acc_x);
    _mav_put_float(buf, 24, ang_acc_y);
    _mav_put_float(buf, 28, ang_acc_z);
    _mav_put_int32_t(buf, 32, latitude);
    _mav_put_int32_t(buf, 36, longitude);
    _mav_put_float(buf, 40, atitude);
    _mav_put_int16_t(buf, 44, speed_N);
    _mav_put_int16_t(buf, 46, speed_E);
    _mav_put_int16_t(buf, 48, speed_G);
    _mav_put_int16_t(buf, 50, roll);
    _mav_put_int16_t(buf, 52, pitch);
    _mav_put_uint16_t(buf, 54, yaw);
    _mav_put_int16_t(buf, 56, roll_iner);
    _mav_put_int16_t(buf, 58, pitch_iner);
    _mav_put_uint16_t(buf, 60, yaw_iner);
    _mav_put_int16_t(buf, 62, roll_attitude);
    _mav_put_int16_t(buf, 64, pitch_attitude);
    _mav_put_uint16_t(buf, 66, yaw_attitude);
    _mav_put_uint8_t(buf, 68, work_status);
    _mav_put_uint8_t(buf, 69, nav_deceived_f);
    _mav_put_uint8_t(buf, 70, sensor_flag);
    _mav_put_uint8_t(buf, 71, seq);
    _mav_put_uint8_t(buf, 72, correct_flag);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN);
#else
    mavlink_optic_integrfd02_t packet;
    packet.utc_us = utc_us;
    packet.ang_vel_x = ang_vel_x;
    packet.ang_vel_y = ang_vel_y;
    packet.ang_vel_z = ang_vel_z;
    packet.ang_acc_x = ang_acc_x;
    packet.ang_acc_y = ang_acc_y;
    packet.ang_acc_z = ang_acc_z;
    packet.latitude = latitude;
    packet.longitude = longitude;
    packet.atitude = atitude;
    packet.speed_N = speed_N;
    packet.speed_E = speed_E;
    packet.speed_G = speed_G;
    packet.roll = roll;
    packet.pitch = pitch;
    packet.yaw = yaw;
    packet.roll_iner = roll_iner;
    packet.pitch_iner = pitch_iner;
    packet.yaw_iner = yaw_iner;
    packet.roll_attitude = roll_attitude;
    packet.pitch_attitude = pitch_attitude;
    packet.yaw_attitude = yaw_attitude;
    packet.work_status = work_status;
    packet.nav_deceived_f = nav_deceived_f;
    packet.sensor_flag = sensor_flag;
    packet.seq = seq;
    packet.correct_flag = correct_flag;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_OPTIC_INTEGRFD02;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_MIN_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_CRC);
}

/**
 * @brief Encode a optic_integrfd02 struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param optic_integrfd02 C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_optic_integrfd02_encode(uint32_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_optic_integrfd02_t* optic_integrfd02)
{
    return mavlink_msg_optic_integrfd02_pack(system_id, component_id, msg, optic_integrfd02->work_status, optic_integrfd02->ang_vel_x, optic_integrfd02->ang_vel_y, optic_integrfd02->ang_vel_z, optic_integrfd02->ang_acc_x, optic_integrfd02->ang_acc_y, optic_integrfd02->ang_acc_z, optic_integrfd02->latitude, optic_integrfd02->longitude, optic_integrfd02->atitude, optic_integrfd02->speed_N, optic_integrfd02->speed_E, optic_integrfd02->speed_G, optic_integrfd02->roll, optic_integrfd02->pitch, optic_integrfd02->yaw, optic_integrfd02->roll_iner, optic_integrfd02->pitch_iner, optic_integrfd02->yaw_iner, optic_integrfd02->roll_attitude, optic_integrfd02->pitch_attitude, optic_integrfd02->yaw_attitude, optic_integrfd02->nav_deceived_f, optic_integrfd02->sensor_flag, optic_integrfd02->seq, optic_integrfd02->correct_flag, optic_integrfd02->utc_us);
}

/**
 * @brief Encode a optic_integrfd02 struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param optic_integrfd02 C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_optic_integrfd02_encode_chan(uint32_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_optic_integrfd02_t* optic_integrfd02)
{
    return mavlink_msg_optic_integrfd02_pack_chan(system_id, component_id, chan, msg, optic_integrfd02->work_status, optic_integrfd02->ang_vel_x, optic_integrfd02->ang_vel_y, optic_integrfd02->ang_vel_z, optic_integrfd02->ang_acc_x, optic_integrfd02->ang_acc_y, optic_integrfd02->ang_acc_z, optic_integrfd02->latitude, optic_integrfd02->longitude, optic_integrfd02->atitude, optic_integrfd02->speed_N, optic_integrfd02->speed_E, optic_integrfd02->speed_G, optic_integrfd02->roll, optic_integrfd02->pitch, optic_integrfd02->yaw, optic_integrfd02->roll_iner, optic_integrfd02->pitch_iner, optic_integrfd02->yaw_iner, optic_integrfd02->roll_attitude, optic_integrfd02->pitch_attitude, optic_integrfd02->yaw_attitude, optic_integrfd02->nav_deceived_f, optic_integrfd02->sensor_flag, optic_integrfd02->seq, optic_integrfd02->correct_flag, optic_integrfd02->utc_us);
}

/**
 * @brief Encode a optic_integrfd02 struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param optic_integrfd02 C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_optic_integrfd02_encode_status(uint32_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_optic_integrfd02_t* optic_integrfd02)
{
    return mavlink_msg_optic_integrfd02_pack_status(system_id, component_id, _status, msg,  optic_integrfd02->work_status, optic_integrfd02->ang_vel_x, optic_integrfd02->ang_vel_y, optic_integrfd02->ang_vel_z, optic_integrfd02->ang_acc_x, optic_integrfd02->ang_acc_y, optic_integrfd02->ang_acc_z, optic_integrfd02->latitude, optic_integrfd02->longitude, optic_integrfd02->atitude, optic_integrfd02->speed_N, optic_integrfd02->speed_E, optic_integrfd02->speed_G, optic_integrfd02->roll, optic_integrfd02->pitch, optic_integrfd02->yaw, optic_integrfd02->roll_iner, optic_integrfd02->pitch_iner, optic_integrfd02->yaw_iner, optic_integrfd02->roll_attitude, optic_integrfd02->pitch_attitude, optic_integrfd02->yaw_attitude, optic_integrfd02->nav_deceived_f, optic_integrfd02->sensor_flag, optic_integrfd02->seq, optic_integrfd02->correct_flag, optic_integrfd02->utc_us);
}

/**
 * @brief Send a optic_integrfd02 message
 * @param chan MAVLink channel to send the message
 *
 * @param work_status  Work status： Bit0, 0：对准 1：导航; Bit1~2, 00：wait 01：粗对准 10：精对准 11：对准故障; Bit3~4, 00: 纯惯性导航信息 01: M_BD/惯性组合导航信息 10: S_BD/惯性组合导航信息 11: 预留; Bit5 滤波状态字预留; Bit6-7, 1: 对准精度等级I(精度最高) 02: 对准精度等级II 03: 对准精度等级III(精度最差，退出流程)
 * @param ang_vel_x [degree/second] X-axis angular velocity of vehicle
 * @param ang_vel_y [degree/second] Y-axis-axis angular velocity of carrier machine system
 * @param ang_vel_z [degree/second] Z-axis angular velocity of carrier machine system
 * @param ang_acc_x [m/s2] X-orient acceleration
 * @param ang_acc_y [m/s2] Y-orient acceleration
 * @param ang_acc_z [m/s2] Z-orient acceleration
 * @param latitude [degree] latitude, [-90,90], LSB：10e-7
 * @param longitude [degree] longitude, [-180,180], LSB：10e-7
 * @param atitude [m] atitude
 * @param speed_N [m/s] north speed of vehicle,	LSB：0.01
 * @param speed_E [m/s] east speed of vehicle, LSB：0.01
 * @param speed_G [m/s]  ground speed of vehicle, LSB：0.01
 * @param roll [degree] Yaw of vehicle, [-180,180], LSB：0.01
 * @param pitch [degree] Pitch of vehicle, [-90,90], LSB：0.01
 * @param yaw [degree] Campass of vehicle, [0,360], LSB：0.01
 * @param roll_iner [degree] Pure inertia roll angle, [-180,180], LSB：0.01
 * @param pitch_iner [degree] Pure inertia pitch angle, [-90,90], LSB：0.01
 * @param yaw_iner [degree] Pure inertia yaw angle, [0,360], LSB：0.01
 * @param roll_attitude [degree] Attitude roll angle, [-180,180], LSB：0.01
 * @param pitch_attitude [degree] Attitude pitch angle, [-90,90], LSB：0.01
 * @param yaw_attitude [degree] Attitude yaw angle, [0,360], LSB：0.01
 * @param nav_deceived_f  Navigation deceived flag, Equal to 1 indicates being deceived; Equal to 0 indicates normal operation. This symbol is mainly aimed at identifying whether satellite navigation has been deceived by combining navigation or inertial navigation
 * @param sensor_flag  Sensor flag, 1：故障，0：正常; Bit0：X陀螺状态，Bit1：Y陀螺状态, Bit2：Z陀螺状态, Bit3：陀螺采集板状态, Bit4：X加表状态, Bit5：Y加表状态, Bit6：Z加表状态, Bit7：加表采集板状态
 * @param seq  fram sequence
 * @param correct_flag  Sensor flag, 0：disable，1：enable
 * @param utc_us [ms] utc 
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_optic_integrfd02_send(mavlink_channel_t chan, uint8_t work_status, float ang_vel_x, float ang_vel_y, float ang_vel_z, float ang_acc_x, float ang_acc_y, float ang_acc_z, int32_t latitude, int32_t longitude, float atitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, int16_t roll, int16_t pitch, uint16_t yaw, int16_t roll_iner, int16_t pitch_iner, uint16_t yaw_iner, int16_t roll_attitude, int16_t pitch_attitude, uint16_t yaw_attitude, uint8_t nav_deceived_f, uint8_t sensor_flag, uint8_t seq, uint8_t correct_flag, int64_t utc_us)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN];
    _mav_put_int64_t(buf, 0, utc_us);
    _mav_put_float(buf, 8, ang_vel_x);
    _mav_put_float(buf, 12, ang_vel_y);
    _mav_put_float(buf, 16, ang_vel_z);
    _mav_put_float(buf, 20, ang_acc_x);
    _mav_put_float(buf, 24, ang_acc_y);
    _mav_put_float(buf, 28, ang_acc_z);
    _mav_put_int32_t(buf, 32, latitude);
    _mav_put_int32_t(buf, 36, longitude);
    _mav_put_float(buf, 40, atitude);
    _mav_put_int16_t(buf, 44, speed_N);
    _mav_put_int16_t(buf, 46, speed_E);
    _mav_put_int16_t(buf, 48, speed_G);
    _mav_put_int16_t(buf, 50, roll);
    _mav_put_int16_t(buf, 52, pitch);
    _mav_put_uint16_t(buf, 54, yaw);
    _mav_put_int16_t(buf, 56, roll_iner);
    _mav_put_int16_t(buf, 58, pitch_iner);
    _mav_put_uint16_t(buf, 60, yaw_iner);
    _mav_put_int16_t(buf, 62, roll_attitude);
    _mav_put_int16_t(buf, 64, pitch_attitude);
    _mav_put_uint16_t(buf, 66, yaw_attitude);
    _mav_put_uint8_t(buf, 68, work_status);
    _mav_put_uint8_t(buf, 69, nav_deceived_f);
    _mav_put_uint8_t(buf, 70, sensor_flag);
    _mav_put_uint8_t(buf, 71, seq);
    _mav_put_uint8_t(buf, 72, correct_flag);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_OPTIC_INTEGRFD02, buf, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_MIN_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_CRC);
#else
    mavlink_optic_integrfd02_t packet;
    packet.utc_us = utc_us;
    packet.ang_vel_x = ang_vel_x;
    packet.ang_vel_y = ang_vel_y;
    packet.ang_vel_z = ang_vel_z;
    packet.ang_acc_x = ang_acc_x;
    packet.ang_acc_y = ang_acc_y;
    packet.ang_acc_z = ang_acc_z;
    packet.latitude = latitude;
    packet.longitude = longitude;
    packet.atitude = atitude;
    packet.speed_N = speed_N;
    packet.speed_E = speed_E;
    packet.speed_G = speed_G;
    packet.roll = roll;
    packet.pitch = pitch;
    packet.yaw = yaw;
    packet.roll_iner = roll_iner;
    packet.pitch_iner = pitch_iner;
    packet.yaw_iner = yaw_iner;
    packet.roll_attitude = roll_attitude;
    packet.pitch_attitude = pitch_attitude;
    packet.yaw_attitude = yaw_attitude;
    packet.work_status = work_status;
    packet.nav_deceived_f = nav_deceived_f;
    packet.sensor_flag = sensor_flag;
    packet.seq = seq;
    packet.correct_flag = correct_flag;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_OPTIC_INTEGRFD02, (const char *)&packet, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_MIN_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_CRC);
#endif
}

/**
 * @brief Send a optic_integrfd02 message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_optic_integrfd02_send_struct(mavlink_channel_t chan, const mavlink_optic_integrfd02_t* optic_integrfd02)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_optic_integrfd02_send(chan, optic_integrfd02->work_status, optic_integrfd02->ang_vel_x, optic_integrfd02->ang_vel_y, optic_integrfd02->ang_vel_z, optic_integrfd02->ang_acc_x, optic_integrfd02->ang_acc_y, optic_integrfd02->ang_acc_z, optic_integrfd02->latitude, optic_integrfd02->longitude, optic_integrfd02->atitude, optic_integrfd02->speed_N, optic_integrfd02->speed_E, optic_integrfd02->speed_G, optic_integrfd02->roll, optic_integrfd02->pitch, optic_integrfd02->yaw, optic_integrfd02->roll_iner, optic_integrfd02->pitch_iner, optic_integrfd02->yaw_iner, optic_integrfd02->roll_attitude, optic_integrfd02->pitch_attitude, optic_integrfd02->yaw_attitude, optic_integrfd02->nav_deceived_f, optic_integrfd02->sensor_flag, optic_integrfd02->seq, optic_integrfd02->correct_flag, optic_integrfd02->utc_us);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_OPTIC_INTEGRFD02, (const char *)optic_integrfd02, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_MIN_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_CRC);
#endif
}

#if MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_optic_integrfd02_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t work_status, float ang_vel_x, float ang_vel_y, float ang_vel_z, float ang_acc_x, float ang_acc_y, float ang_acc_z, int32_t latitude, int32_t longitude, float atitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, int16_t roll, int16_t pitch, uint16_t yaw, int16_t roll_iner, int16_t pitch_iner, uint16_t yaw_iner, int16_t roll_attitude, int16_t pitch_attitude, uint16_t yaw_attitude, uint8_t nav_deceived_f, uint8_t sensor_flag, uint8_t seq, uint8_t correct_flag, int64_t utc_us)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_int64_t(buf, 0, utc_us);
    _mav_put_float(buf, 8, ang_vel_x);
    _mav_put_float(buf, 12, ang_vel_y);
    _mav_put_float(buf, 16, ang_vel_z);
    _mav_put_float(buf, 20, ang_acc_x);
    _mav_put_float(buf, 24, ang_acc_y);
    _mav_put_float(buf, 28, ang_acc_z);
    _mav_put_int32_t(buf, 32, latitude);
    _mav_put_int32_t(buf, 36, longitude);
    _mav_put_float(buf, 40, atitude);
    _mav_put_int16_t(buf, 44, speed_N);
    _mav_put_int16_t(buf, 46, speed_E);
    _mav_put_int16_t(buf, 48, speed_G);
    _mav_put_int16_t(buf, 50, roll);
    _mav_put_int16_t(buf, 52, pitch);
    _mav_put_uint16_t(buf, 54, yaw);
    _mav_put_int16_t(buf, 56, roll_iner);
    _mav_put_int16_t(buf, 58, pitch_iner);
    _mav_put_uint16_t(buf, 60, yaw_iner);
    _mav_put_int16_t(buf, 62, roll_attitude);
    _mav_put_int16_t(buf, 64, pitch_attitude);
    _mav_put_uint16_t(buf, 66, yaw_attitude);
    _mav_put_uint8_t(buf, 68, work_status);
    _mav_put_uint8_t(buf, 69, nav_deceived_f);
    _mav_put_uint8_t(buf, 70, sensor_flag);
    _mav_put_uint8_t(buf, 71, seq);
    _mav_put_uint8_t(buf, 72, correct_flag);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_OPTIC_INTEGRFD02, buf, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_MIN_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_CRC);
#else
    mavlink_optic_integrfd02_t *packet = (mavlink_optic_integrfd02_t *)msgbuf;
    packet->utc_us = utc_us;
    packet->ang_vel_x = ang_vel_x;
    packet->ang_vel_y = ang_vel_y;
    packet->ang_vel_z = ang_vel_z;
    packet->ang_acc_x = ang_acc_x;
    packet->ang_acc_y = ang_acc_y;
    packet->ang_acc_z = ang_acc_z;
    packet->latitude = latitude;
    packet->longitude = longitude;
    packet->atitude = atitude;
    packet->speed_N = speed_N;
    packet->speed_E = speed_E;
    packet->speed_G = speed_G;
    packet->roll = roll;
    packet->pitch = pitch;
    packet->yaw = yaw;
    packet->roll_iner = roll_iner;
    packet->pitch_iner = pitch_iner;
    packet->yaw_iner = yaw_iner;
    packet->roll_attitude = roll_attitude;
    packet->pitch_attitude = pitch_attitude;
    packet->yaw_attitude = yaw_attitude;
    packet->work_status = work_status;
    packet->nav_deceived_f = nav_deceived_f;
    packet->sensor_flag = sensor_flag;
    packet->seq = seq;
    packet->correct_flag = correct_flag;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_OPTIC_INTEGRFD02, (const char *)packet, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_MIN_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_CRC);
#endif
}
#endif

#endif

// MESSAGE OPTIC_INTEGRFD02 UNPACKING


/**
 * @brief Get field work_status from optic_integrfd02 message
 *
 * @return  Work status： Bit0, 0：对准 1：导航; Bit1~2, 00：wait 01：粗对准 10：精对准 11：对准故障; Bit3~4, 00: 纯惯性导航信息 01: M_BD/惯性组合导航信息 10: S_BD/惯性组合导航信息 11: 预留; Bit5 滤波状态字预留; Bit6-7, 1: 对准精度等级I(精度最高) 02: 对准精度等级II 03: 对准精度等级III(精度最差，退出流程)
 */
static inline uint8_t mavlink_msg_optic_integrfd02_get_work_status(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  68);
}

/**
 * @brief Get field ang_vel_x from optic_integrfd02 message
 *
 * @return [degree/second] X-axis angular velocity of vehicle
 */
static inline float mavlink_msg_optic_integrfd02_get_ang_vel_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Get field ang_vel_y from optic_integrfd02 message
 *
 * @return [degree/second] Y-axis-axis angular velocity of carrier machine system
 */
static inline float mavlink_msg_optic_integrfd02_get_ang_vel_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field ang_vel_z from optic_integrfd02 message
 *
 * @return [degree/second] Z-axis angular velocity of carrier machine system
 */
static inline float mavlink_msg_optic_integrfd02_get_ang_vel_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field ang_acc_x from optic_integrfd02 message
 *
 * @return [m/s2] X-orient acceleration
 */
static inline float mavlink_msg_optic_integrfd02_get_ang_acc_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Get field ang_acc_y from optic_integrfd02 message
 *
 * @return [m/s2] Y-orient acceleration
 */
static inline float mavlink_msg_optic_integrfd02_get_ang_acc_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  24);
}

/**
 * @brief Get field ang_acc_z from optic_integrfd02 message
 *
 * @return [m/s2] Z-orient acceleration
 */
static inline float mavlink_msg_optic_integrfd02_get_ang_acc_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  28);
}

/**
 * @brief Get field latitude from optic_integrfd02 message
 *
 * @return [degree] latitude, [-90,90], LSB：10e-7
 */
static inline int32_t mavlink_msg_optic_integrfd02_get_latitude(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  32);
}

/**
 * @brief Get field longitude from optic_integrfd02 message
 *
 * @return [degree] longitude, [-180,180], LSB：10e-7
 */
static inline int32_t mavlink_msg_optic_integrfd02_get_longitude(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  36);
}

/**
 * @brief Get field atitude from optic_integrfd02 message
 *
 * @return [m] atitude
 */
static inline float mavlink_msg_optic_integrfd02_get_atitude(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  40);
}

/**
 * @brief Get field speed_N from optic_integrfd02 message
 *
 * @return [m/s] north speed of vehicle,	LSB：0.01
 */
static inline int16_t mavlink_msg_optic_integrfd02_get_speed_N(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  44);
}

/**
 * @brief Get field speed_E from optic_integrfd02 message
 *
 * @return [m/s] east speed of vehicle, LSB：0.01
 */
static inline int16_t mavlink_msg_optic_integrfd02_get_speed_E(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  46);
}

/**
 * @brief Get field speed_G from optic_integrfd02 message
 *
 * @return [m/s]  ground speed of vehicle, LSB：0.01
 */
static inline int16_t mavlink_msg_optic_integrfd02_get_speed_G(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  48);
}

/**
 * @brief Get field roll from optic_integrfd02 message
 *
 * @return [degree] Yaw of vehicle, [-180,180], LSB：0.01
 */
static inline int16_t mavlink_msg_optic_integrfd02_get_roll(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  50);
}

/**
 * @brief Get field pitch from optic_integrfd02 message
 *
 * @return [degree] Pitch of vehicle, [-90,90], LSB：0.01
 */
static inline int16_t mavlink_msg_optic_integrfd02_get_pitch(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  52);
}

/**
 * @brief Get field yaw from optic_integrfd02 message
 *
 * @return [degree] Campass of vehicle, [0,360], LSB：0.01
 */
static inline uint16_t mavlink_msg_optic_integrfd02_get_yaw(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  54);
}

/**
 * @brief Get field roll_iner from optic_integrfd02 message
 *
 * @return [degree] Pure inertia roll angle, [-180,180], LSB：0.01
 */
static inline int16_t mavlink_msg_optic_integrfd02_get_roll_iner(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  56);
}

/**
 * @brief Get field pitch_iner from optic_integrfd02 message
 *
 * @return [degree] Pure inertia pitch angle, [-90,90], LSB：0.01
 */
static inline int16_t mavlink_msg_optic_integrfd02_get_pitch_iner(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  58);
}

/**
 * @brief Get field yaw_iner from optic_integrfd02 message
 *
 * @return [degree] Pure inertia yaw angle, [0,360], LSB：0.01
 */
static inline uint16_t mavlink_msg_optic_integrfd02_get_yaw_iner(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  60);
}

/**
 * @brief Get field roll_attitude from optic_integrfd02 message
 *
 * @return [degree] Attitude roll angle, [-180,180], LSB：0.01
 */
static inline int16_t mavlink_msg_optic_integrfd02_get_roll_attitude(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  62);
}

/**
 * @brief Get field pitch_attitude from optic_integrfd02 message
 *
 * @return [degree] Attitude pitch angle, [-90,90], LSB：0.01
 */
static inline int16_t mavlink_msg_optic_integrfd02_get_pitch_attitude(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  64);
}

/**
 * @brief Get field yaw_attitude from optic_integrfd02 message
 *
 * @return [degree] Attitude yaw angle, [0,360], LSB：0.01
 */
static inline uint16_t mavlink_msg_optic_integrfd02_get_yaw_attitude(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  66);
}

/**
 * @brief Get field nav_deceived_f from optic_integrfd02 message
 *
 * @return  Navigation deceived flag, Equal to 1 indicates being deceived; Equal to 0 indicates normal operation. This symbol is mainly aimed at identifying whether satellite navigation has been deceived by combining navigation or inertial navigation
 */
static inline uint8_t mavlink_msg_optic_integrfd02_get_nav_deceived_f(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  69);
}

/**
 * @brief Get field sensor_flag from optic_integrfd02 message
 *
 * @return  Sensor flag, 1：故障，0：正常; Bit0：X陀螺状态，Bit1：Y陀螺状态, Bit2：Z陀螺状态, Bit3：陀螺采集板状态, Bit4：X加表状态, Bit5：Y加表状态, Bit6：Z加表状态, Bit7：加表采集板状态
 */
static inline uint8_t mavlink_msg_optic_integrfd02_get_sensor_flag(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  70);
}

/**
 * @brief Get field seq from optic_integrfd02 message
 *
 * @return  fram sequence
 */
static inline uint8_t mavlink_msg_optic_integrfd02_get_seq(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  71);
}

/**
 * @brief Get field correct_flag from optic_integrfd02 message
 *
 * @return  Sensor flag, 0：disable，1：enable
 */
static inline uint8_t mavlink_msg_optic_integrfd02_get_correct_flag(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  72);
}

/**
 * @brief Get field utc_us from optic_integrfd02 message
 *
 * @return [ms] utc 
 */
static inline int64_t mavlink_msg_optic_integrfd02_get_utc_us(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int64_t(msg,  0);
}

/**
 * @brief Decode a optic_integrfd02 message into a struct
 *
 * @param msg The message to decode
 * @param optic_integrfd02 C-struct to decode the message contents into
 */
static inline void mavlink_msg_optic_integrfd02_decode(const mavlink_message_t* msg, mavlink_optic_integrfd02_t* optic_integrfd02)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    optic_integrfd02->utc_us = mavlink_msg_optic_integrfd02_get_utc_us(msg);
    optic_integrfd02->ang_vel_x = mavlink_msg_optic_integrfd02_get_ang_vel_x(msg);
    optic_integrfd02->ang_vel_y = mavlink_msg_optic_integrfd02_get_ang_vel_y(msg);
    optic_integrfd02->ang_vel_z = mavlink_msg_optic_integrfd02_get_ang_vel_z(msg);
    optic_integrfd02->ang_acc_x = mavlink_msg_optic_integrfd02_get_ang_acc_x(msg);
    optic_integrfd02->ang_acc_y = mavlink_msg_optic_integrfd02_get_ang_acc_y(msg);
    optic_integrfd02->ang_acc_z = mavlink_msg_optic_integrfd02_get_ang_acc_z(msg);
    optic_integrfd02->latitude = mavlink_msg_optic_integrfd02_get_latitude(msg);
    optic_integrfd02->longitude = mavlink_msg_optic_integrfd02_get_longitude(msg);
    optic_integrfd02->atitude = mavlink_msg_optic_integrfd02_get_atitude(msg);
    optic_integrfd02->speed_N = mavlink_msg_optic_integrfd02_get_speed_N(msg);
    optic_integrfd02->speed_E = mavlink_msg_optic_integrfd02_get_speed_E(msg);
    optic_integrfd02->speed_G = mavlink_msg_optic_integrfd02_get_speed_G(msg);
    optic_integrfd02->roll = mavlink_msg_optic_integrfd02_get_roll(msg);
    optic_integrfd02->pitch = mavlink_msg_optic_integrfd02_get_pitch(msg);
    optic_integrfd02->yaw = mavlink_msg_optic_integrfd02_get_yaw(msg);
    optic_integrfd02->roll_iner = mavlink_msg_optic_integrfd02_get_roll_iner(msg);
    optic_integrfd02->pitch_iner = mavlink_msg_optic_integrfd02_get_pitch_iner(msg);
    optic_integrfd02->yaw_iner = mavlink_msg_optic_integrfd02_get_yaw_iner(msg);
    optic_integrfd02->roll_attitude = mavlink_msg_optic_integrfd02_get_roll_attitude(msg);
    optic_integrfd02->pitch_attitude = mavlink_msg_optic_integrfd02_get_pitch_attitude(msg);
    optic_integrfd02->yaw_attitude = mavlink_msg_optic_integrfd02_get_yaw_attitude(msg);
    optic_integrfd02->work_status = mavlink_msg_optic_integrfd02_get_work_status(msg);
    optic_integrfd02->nav_deceived_f = mavlink_msg_optic_integrfd02_get_nav_deceived_f(msg);
    optic_integrfd02->sensor_flag = mavlink_msg_optic_integrfd02_get_sensor_flag(msg);
    optic_integrfd02->seq = mavlink_msg_optic_integrfd02_get_seq(msg);
    optic_integrfd02->correct_flag = mavlink_msg_optic_integrfd02_get_correct_flag(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN? msg->len : MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN;
        memset(optic_integrfd02, 0, MAVLINK_MSG_ID_OPTIC_INTEGRFD02_LEN);
    memcpy(optic_integrfd02, _MAV_PAYLOAD(msg), len);
#endif

}
