#pragma once
// MESSAGE XMT_STATUS PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_XMT_STATUS 13003


typedef struct __mavlink_xmt_status_t {
 uint32_t time_boot_ms; /*< [ms] 系统时标（字节 1~4）*/
 int32_t lon; /*< [degree] 经度（字节 5~8），[-180,180]，LSB：180/(2^31-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）*/
 int32_t lat; /*< [degree] 纬度（字节 9~12），[-90,90]，LSB：90/(2^31-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）*/
 int32_t q1; /*<  四元数1（w，body→NED，字节 27~30），[-1,1]，LSB：1/(2^31-1)*/
 int32_t q2; /*<  四元数2（x，body→NED，字节 31~34），[-1,1]，LSB：1/(2^31-1)*/
 int32_t q3; /*<  四元数3（y，body→NED，字节 35~38），[-1,1]，LSB：1/(2^31-1)*/
 int32_t q4; /*<  四元数4（z，body→NED，字节 39~42），[-1,1]，LSB：1/(2^31-1)*/
 uint32_t target_dis; /*< [m] 机目距离（字节 77~80），[0, 4294967295]，LSB：0.01*/
 uint32_t sys_stat; /*<  系统状态字（字节 81~84）：bit0~1 自检状态（0 N/A，1 自检中，2 自检好，3 自检故障），bit2 GPS定位状态（0 未定位，1 已定位），bit3 主惯导数据接收状态（0 未接收，1 已接收），bit4~5 对准状态（0 准备，1 对准中，2 对准/装订完成，3 对准失败），bit6 对准模式（0 A传递对准，1 B仿真装订），bit7 导航模式（0 纯惯性，1 组合导航），bit8 导引头观测情况（0 观测无效，1 观测有效），bit9 导引头锁定情况（0 搜索状态，1 锁定），bit10~31 保留（填 0）*/
 uint32_t sys_data; /*<  系统数据字（字节 85~88）*/
 uint16_t altitude; /*< [m] 高度（字节 13~14），[-500,5000]，LSB：0.1，零偏：-500；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）*/
 int16_t speed_N; /*< [m/s] 北向速度（字节 15~16），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）*/
 int16_t speed_E; /*< [m/s] 东向速度（字节 17~18），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）*/
 int16_t speed_G; /*< [m/s] 地向速度（字节 19~20），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）*/
 int16_t roll; /*< [degree] 滚转角（字节 21~22），[-180,180]，LSB：180/(2^15-1)*/
 int16_t pitch; /*< [degree] 俯仰角（字节 23~24），[-90,90]，LSB：180/(2^15-1)*/
 int16_t yaw; /*< [degree] 偏航角（字节 25~26），[-180,180]，LSB：180/(2^15-1)*/
 int16_t acc_X; /*< [m/s^2] 加速度X（字节 43~44），[-160,160]，LSB：160/(2^15-1)*/
 int16_t acc_Y; /*< [m/s^2] 加速度Y（字节 45~46），[-160,160]，LSB：160/(2^15-1)*/
 int16_t acc_Z; /*< [m/s^2] 加速度Z（字节 47~48），[-160,160]，LSB：160/(2^15-1)*/
 int16_t angu_vel_X; /*< [degree/s] 角速度X（字节 49~50），[-400,400]，LSB：400/(2^15-1)*/
 int16_t angu_vel_Y; /*< [degree/s] 角速度Y（字节 51~52），[-400,400]，LSB：400/(2^15-1)*/
 int16_t angu_vel_Z; /*< [degree/s] 角速度Z（字节 53~54），[-400,400]，LSB：400/(2^15-1)*/
 int16_t ctrl_rudder_1; /*< [degree] 电机控1（字节 55~56），[-30,30]，LSB：30/(2^15-1)*/
 int16_t ctrl_rudder_2; /*< [degree] 电机控2（字节 57~58），[-30,30]，LSB：30/(2^15-1)*/
 int16_t ctrl_rudder_3; /*< [degree] 电机控3（字节 59~60），[-30,30]，LSB：30/(2^15-1)*/
 int16_t ctrl_rudder_4; /*< [degree] 电机控4（字节 61~62），[-30,30]，LSB：30/(2^15-1)*/
 int16_t fdbk_rudder_1; /*< [degree] 电机控反馈1（字节 63~64），[-30,30]，LSB：30/(2^15-1)*/
 int16_t fdbk_rudder_2; /*< [degree] 电机控反馈2（字节 65~66），[-30,30]，LSB：30/(2^15-1)*/
 int16_t fdbk_rudder_3; /*< [degree] 电机控反馈3（字节 67~68），[-30,30]，LSB：30/(2^15-1)*/
 int16_t fdbk_rudder_4; /*< [degree] 电机控反馈4（字节 69~70），[-30,30]，LSB：30/(2^15-1)*/
 int16_t attack_angu; /*< [degree] 攻角（字节 71~72），[-30,30]，LSB：30/(2^15-1)*/
 int16_t side_slip_angu; /*< [degree] 侧滑角（字节 73~74），[-30,30]，LSB：30/(2^15-1)*/
 uint16_t throttle; /*<  油门（字节 75~76），[0,1]，LSB：0.0001*/
} mavlink_xmt_status_t;

#define MAVLINK_MSG_ID_XMT_STATUS_LEN 88
#define MAVLINK_MSG_ID_XMT_STATUS_MIN_LEN 88
#define MAVLINK_MSG_ID_13003_LEN 88
#define MAVLINK_MSG_ID_13003_MIN_LEN 88

#define MAVLINK_MSG_ID_XMT_STATUS_CRC 221
#define MAVLINK_MSG_ID_13003_CRC 221



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_XMT_STATUS { \
    13003, \
    "XMT_STATUS", \
    34, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_xmt_status_t, time_boot_ms) }, \
         { "lon", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_xmt_status_t, lon) }, \
         { "lat", NULL, MAVLINK_TYPE_INT32_T, 0, 8, offsetof(mavlink_xmt_status_t, lat) }, \
         { "altitude", NULL, MAVLINK_TYPE_UINT16_T, 0, 40, offsetof(mavlink_xmt_status_t, altitude) }, \
         { "speed_N", NULL, MAVLINK_TYPE_INT16_T, 0, 42, offsetof(mavlink_xmt_status_t, speed_N) }, \
         { "speed_E", NULL, MAVLINK_TYPE_INT16_T, 0, 44, offsetof(mavlink_xmt_status_t, speed_E) }, \
         { "speed_G", NULL, MAVLINK_TYPE_INT16_T, 0, 46, offsetof(mavlink_xmt_status_t, speed_G) }, \
         { "roll", NULL, MAVLINK_TYPE_INT16_T, 0, 48, offsetof(mavlink_xmt_status_t, roll) }, \
         { "pitch", NULL, MAVLINK_TYPE_INT16_T, 0, 50, offsetof(mavlink_xmt_status_t, pitch) }, \
         { "yaw", NULL, MAVLINK_TYPE_INT16_T, 0, 52, offsetof(mavlink_xmt_status_t, yaw) }, \
         { "q1", NULL, MAVLINK_TYPE_INT32_T, 0, 12, offsetof(mavlink_xmt_status_t, q1) }, \
         { "q2", NULL, MAVLINK_TYPE_INT32_T, 0, 16, offsetof(mavlink_xmt_status_t, q2) }, \
         { "q3", NULL, MAVLINK_TYPE_INT32_T, 0, 20, offsetof(mavlink_xmt_status_t, q3) }, \
         { "q4", NULL, MAVLINK_TYPE_INT32_T, 0, 24, offsetof(mavlink_xmt_status_t, q4) }, \
         { "acc_X", NULL, MAVLINK_TYPE_INT16_T, 0, 54, offsetof(mavlink_xmt_status_t, acc_X) }, \
         { "acc_Y", NULL, MAVLINK_TYPE_INT16_T, 0, 56, offsetof(mavlink_xmt_status_t, acc_Y) }, \
         { "acc_Z", NULL, MAVLINK_TYPE_INT16_T, 0, 58, offsetof(mavlink_xmt_status_t, acc_Z) }, \
         { "angu_vel_X", NULL, MAVLINK_TYPE_INT16_T, 0, 60, offsetof(mavlink_xmt_status_t, angu_vel_X) }, \
         { "angu_vel_Y", NULL, MAVLINK_TYPE_INT16_T, 0, 62, offsetof(mavlink_xmt_status_t, angu_vel_Y) }, \
         { "angu_vel_Z", NULL, MAVLINK_TYPE_INT16_T, 0, 64, offsetof(mavlink_xmt_status_t, angu_vel_Z) }, \
         { "ctrl_rudder_1", NULL, MAVLINK_TYPE_INT16_T, 0, 66, offsetof(mavlink_xmt_status_t, ctrl_rudder_1) }, \
         { "ctrl_rudder_2", NULL, MAVLINK_TYPE_INT16_T, 0, 68, offsetof(mavlink_xmt_status_t, ctrl_rudder_2) }, \
         { "ctrl_rudder_3", NULL, MAVLINK_TYPE_INT16_T, 0, 70, offsetof(mavlink_xmt_status_t, ctrl_rudder_3) }, \
         { "ctrl_rudder_4", NULL, MAVLINK_TYPE_INT16_T, 0, 72, offsetof(mavlink_xmt_status_t, ctrl_rudder_4) }, \
         { "fdbk_rudder_1", NULL, MAVLINK_TYPE_INT16_T, 0, 74, offsetof(mavlink_xmt_status_t, fdbk_rudder_1) }, \
         { "fdbk_rudder_2", NULL, MAVLINK_TYPE_INT16_T, 0, 76, offsetof(mavlink_xmt_status_t, fdbk_rudder_2) }, \
         { "fdbk_rudder_3", NULL, MAVLINK_TYPE_INT16_T, 0, 78, offsetof(mavlink_xmt_status_t, fdbk_rudder_3) }, \
         { "fdbk_rudder_4", NULL, MAVLINK_TYPE_INT16_T, 0, 80, offsetof(mavlink_xmt_status_t, fdbk_rudder_4) }, \
         { "attack_angu", NULL, MAVLINK_TYPE_INT16_T, 0, 82, offsetof(mavlink_xmt_status_t, attack_angu) }, \
         { "side_slip_angu", NULL, MAVLINK_TYPE_INT16_T, 0, 84, offsetof(mavlink_xmt_status_t, side_slip_angu) }, \
         { "throttle", NULL, MAVLINK_TYPE_UINT16_T, 0, 86, offsetof(mavlink_xmt_status_t, throttle) }, \
         { "target_dis", NULL, MAVLINK_TYPE_UINT32_T, 0, 28, offsetof(mavlink_xmt_status_t, target_dis) }, \
         { "sys_stat", NULL, MAVLINK_TYPE_UINT32_T, 0, 32, offsetof(mavlink_xmt_status_t, sys_stat) }, \
         { "sys_data", NULL, MAVLINK_TYPE_UINT32_T, 0, 36, offsetof(mavlink_xmt_status_t, sys_data) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_XMT_STATUS { \
    "XMT_STATUS", \
    34, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_xmt_status_t, time_boot_ms) }, \
         { "lon", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_xmt_status_t, lon) }, \
         { "lat", NULL, MAVLINK_TYPE_INT32_T, 0, 8, offsetof(mavlink_xmt_status_t, lat) }, \
         { "altitude", NULL, MAVLINK_TYPE_UINT16_T, 0, 40, offsetof(mavlink_xmt_status_t, altitude) }, \
         { "speed_N", NULL, MAVLINK_TYPE_INT16_T, 0, 42, offsetof(mavlink_xmt_status_t, speed_N) }, \
         { "speed_E", NULL, MAVLINK_TYPE_INT16_T, 0, 44, offsetof(mavlink_xmt_status_t, speed_E) }, \
         { "speed_G", NULL, MAVLINK_TYPE_INT16_T, 0, 46, offsetof(mavlink_xmt_status_t, speed_G) }, \
         { "roll", NULL, MAVLINK_TYPE_INT16_T, 0, 48, offsetof(mavlink_xmt_status_t, roll) }, \
         { "pitch", NULL, MAVLINK_TYPE_INT16_T, 0, 50, offsetof(mavlink_xmt_status_t, pitch) }, \
         { "yaw", NULL, MAVLINK_TYPE_INT16_T, 0, 52, offsetof(mavlink_xmt_status_t, yaw) }, \
         { "q1", NULL, MAVLINK_TYPE_INT32_T, 0, 12, offsetof(mavlink_xmt_status_t, q1) }, \
         { "q2", NULL, MAVLINK_TYPE_INT32_T, 0, 16, offsetof(mavlink_xmt_status_t, q2) }, \
         { "q3", NULL, MAVLINK_TYPE_INT32_T, 0, 20, offsetof(mavlink_xmt_status_t, q3) }, \
         { "q4", NULL, MAVLINK_TYPE_INT32_T, 0, 24, offsetof(mavlink_xmt_status_t, q4) }, \
         { "acc_X", NULL, MAVLINK_TYPE_INT16_T, 0, 54, offsetof(mavlink_xmt_status_t, acc_X) }, \
         { "acc_Y", NULL, MAVLINK_TYPE_INT16_T, 0, 56, offsetof(mavlink_xmt_status_t, acc_Y) }, \
         { "acc_Z", NULL, MAVLINK_TYPE_INT16_T, 0, 58, offsetof(mavlink_xmt_status_t, acc_Z) }, \
         { "angu_vel_X", NULL, MAVLINK_TYPE_INT16_T, 0, 60, offsetof(mavlink_xmt_status_t, angu_vel_X) }, \
         { "angu_vel_Y", NULL, MAVLINK_TYPE_INT16_T, 0, 62, offsetof(mavlink_xmt_status_t, angu_vel_Y) }, \
         { "angu_vel_Z", NULL, MAVLINK_TYPE_INT16_T, 0, 64, offsetof(mavlink_xmt_status_t, angu_vel_Z) }, \
         { "ctrl_rudder_1", NULL, MAVLINK_TYPE_INT16_T, 0, 66, offsetof(mavlink_xmt_status_t, ctrl_rudder_1) }, \
         { "ctrl_rudder_2", NULL, MAVLINK_TYPE_INT16_T, 0, 68, offsetof(mavlink_xmt_status_t, ctrl_rudder_2) }, \
         { "ctrl_rudder_3", NULL, MAVLINK_TYPE_INT16_T, 0, 70, offsetof(mavlink_xmt_status_t, ctrl_rudder_3) }, \
         { "ctrl_rudder_4", NULL, MAVLINK_TYPE_INT16_T, 0, 72, offsetof(mavlink_xmt_status_t, ctrl_rudder_4) }, \
         { "fdbk_rudder_1", NULL, MAVLINK_TYPE_INT16_T, 0, 74, offsetof(mavlink_xmt_status_t, fdbk_rudder_1) }, \
         { "fdbk_rudder_2", NULL, MAVLINK_TYPE_INT16_T, 0, 76, offsetof(mavlink_xmt_status_t, fdbk_rudder_2) }, \
         { "fdbk_rudder_3", NULL, MAVLINK_TYPE_INT16_T, 0, 78, offsetof(mavlink_xmt_status_t, fdbk_rudder_3) }, \
         { "fdbk_rudder_4", NULL, MAVLINK_TYPE_INT16_T, 0, 80, offsetof(mavlink_xmt_status_t, fdbk_rudder_4) }, \
         { "attack_angu", NULL, MAVLINK_TYPE_INT16_T, 0, 82, offsetof(mavlink_xmt_status_t, attack_angu) }, \
         { "side_slip_angu", NULL, MAVLINK_TYPE_INT16_T, 0, 84, offsetof(mavlink_xmt_status_t, side_slip_angu) }, \
         { "throttle", NULL, MAVLINK_TYPE_UINT16_T, 0, 86, offsetof(mavlink_xmt_status_t, throttle) }, \
         { "target_dis", NULL, MAVLINK_TYPE_UINT32_T, 0, 28, offsetof(mavlink_xmt_status_t, target_dis) }, \
         { "sys_stat", NULL, MAVLINK_TYPE_UINT32_T, 0, 32, offsetof(mavlink_xmt_status_t, sys_stat) }, \
         { "sys_data", NULL, MAVLINK_TYPE_UINT32_T, 0, 36, offsetof(mavlink_xmt_status_t, sys_data) }, \
         } \
}
#endif

/**
 * @brief Pack a xmt_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] 系统时标（字节 1~4）
 * @param lon [degree] 经度（字节 5~8），[-180,180]，LSB：180/(2^31-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param lat [degree] 纬度（字节 9~12），[-90,90]，LSB：90/(2^31-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param altitude [m] 高度（字节 13~14），[-500,5000]，LSB：0.1，零偏：-500；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param speed_N [m/s] 北向速度（字节 15~16），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param speed_E [m/s] 东向速度（字节 17~18），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param speed_G [m/s] 地向速度（字节 19~20），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param roll [degree] 滚转角（字节 21~22），[-180,180]，LSB：180/(2^15-1)
 * @param pitch [degree] 俯仰角（字节 23~24），[-90,90]，LSB：180/(2^15-1)
 * @param yaw [degree] 偏航角（字节 25~26），[-180,180]，LSB：180/(2^15-1)
 * @param q1  四元数1（w，body→NED，字节 27~30），[-1,1]，LSB：1/(2^31-1)
 * @param q2  四元数2（x，body→NED，字节 31~34），[-1,1]，LSB：1/(2^31-1)
 * @param q3  四元数3（y，body→NED，字节 35~38），[-1,1]，LSB：1/(2^31-1)
 * @param q4  四元数4（z，body→NED，字节 39~42），[-1,1]，LSB：1/(2^31-1)
 * @param acc_X [m/s^2] 加速度X（字节 43~44），[-160,160]，LSB：160/(2^15-1)
 * @param acc_Y [m/s^2] 加速度Y（字节 45~46），[-160,160]，LSB：160/(2^15-1)
 * @param acc_Z [m/s^2] 加速度Z（字节 47~48），[-160,160]，LSB：160/(2^15-1)
 * @param angu_vel_X [degree/s] 角速度X（字节 49~50），[-400,400]，LSB：400/(2^15-1)
 * @param angu_vel_Y [degree/s] 角速度Y（字节 51~52），[-400,400]，LSB：400/(2^15-1)
 * @param angu_vel_Z [degree/s] 角速度Z（字节 53~54），[-400,400]，LSB：400/(2^15-1)
 * @param ctrl_rudder_1 [degree] 电机控1（字节 55~56），[-30,30]，LSB：30/(2^15-1)
 * @param ctrl_rudder_2 [degree] 电机控2（字节 57~58），[-30,30]，LSB：30/(2^15-1)
 * @param ctrl_rudder_3 [degree] 电机控3（字节 59~60），[-30,30]，LSB：30/(2^15-1)
 * @param ctrl_rudder_4 [degree] 电机控4（字节 61~62），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_1 [degree] 电机控反馈1（字节 63~64），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_2 [degree] 电机控反馈2（字节 65~66），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_3 [degree] 电机控反馈3（字节 67~68），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_4 [degree] 电机控反馈4（字节 69~70），[-30,30]，LSB：30/(2^15-1)
 * @param attack_angu [degree] 攻角（字节 71~72），[-30,30]，LSB：30/(2^15-1)
 * @param side_slip_angu [degree] 侧滑角（字节 73~74），[-30,30]，LSB：30/(2^15-1)
 * @param throttle  油门（字节 75~76），[0,1]，LSB：0.0001
 * @param target_dis [m] 机目距离（字节 77~80），[0, 4294967295]，LSB：0.01
 * @param sys_stat  系统状态字（字节 81~84）：bit0~1 自检状态（0 N/A，1 自检中，2 自检好，3 自检故障），bit2 GPS定位状态（0 未定位，1 已定位），bit3 主惯导数据接收状态（0 未接收，1 已接收），bit4~5 对准状态（0 准备，1 对准中，2 对准/装订完成，3 对准失败），bit6 对准模式（0 A传递对准，1 B仿真装订），bit7 导航模式（0 纯惯性，1 组合导航），bit8 导引头观测情况（0 观测无效，1 观测有效），bit9 导引头锁定情况（0 搜索状态，1 锁定），bit10~31 保留（填 0）
 * @param sys_data  系统数据字（字节 85~88）
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_xmt_status_pack(uint32_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t time_boot_ms, int32_t lon, int32_t lat, uint16_t altitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, int16_t roll, int16_t pitch, int16_t yaw, int32_t q1, int32_t q2, int32_t q3, int32_t q4, int16_t acc_X, int16_t acc_Y, int16_t acc_Z, int16_t angu_vel_X, int16_t angu_vel_Y, int16_t angu_vel_Z, int16_t ctrl_rudder_1, int16_t ctrl_rudder_2, int16_t ctrl_rudder_3, int16_t ctrl_rudder_4, int16_t fdbk_rudder_1, int16_t fdbk_rudder_2, int16_t fdbk_rudder_3, int16_t fdbk_rudder_4, int16_t attack_angu, int16_t side_slip_angu, uint16_t throttle, uint32_t target_dis, uint32_t sys_stat, uint32_t sys_data)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_XMT_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_int32_t(buf, 4, lon);
    _mav_put_int32_t(buf, 8, lat);
    _mav_put_int32_t(buf, 12, q1);
    _mav_put_int32_t(buf, 16, q2);
    _mav_put_int32_t(buf, 20, q3);
    _mav_put_int32_t(buf, 24, q4);
    _mav_put_uint32_t(buf, 28, target_dis);
    _mav_put_uint32_t(buf, 32, sys_stat);
    _mav_put_uint32_t(buf, 36, sys_data);
    _mav_put_uint16_t(buf, 40, altitude);
    _mav_put_int16_t(buf, 42, speed_N);
    _mav_put_int16_t(buf, 44, speed_E);
    _mav_put_int16_t(buf, 46, speed_G);
    _mav_put_int16_t(buf, 48, roll);
    _mav_put_int16_t(buf, 50, pitch);
    _mav_put_int16_t(buf, 52, yaw);
    _mav_put_int16_t(buf, 54, acc_X);
    _mav_put_int16_t(buf, 56, acc_Y);
    _mav_put_int16_t(buf, 58, acc_Z);
    _mav_put_int16_t(buf, 60, angu_vel_X);
    _mav_put_int16_t(buf, 62, angu_vel_Y);
    _mav_put_int16_t(buf, 64, angu_vel_Z);
    _mav_put_int16_t(buf, 66, ctrl_rudder_1);
    _mav_put_int16_t(buf, 68, ctrl_rudder_2);
    _mav_put_int16_t(buf, 70, ctrl_rudder_3);
    _mav_put_int16_t(buf, 72, ctrl_rudder_4);
    _mav_put_int16_t(buf, 74, fdbk_rudder_1);
    _mav_put_int16_t(buf, 76, fdbk_rudder_2);
    _mav_put_int16_t(buf, 78, fdbk_rudder_3);
    _mav_put_int16_t(buf, 80, fdbk_rudder_4);
    _mav_put_int16_t(buf, 82, attack_angu);
    _mav_put_int16_t(buf, 84, side_slip_angu);
    _mav_put_uint16_t(buf, 86, throttle);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_XMT_STATUS_LEN);
#else
    mavlink_xmt_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.lon = lon;
    packet.lat = lat;
    packet.q1 = q1;
    packet.q2 = q2;
    packet.q3 = q3;
    packet.q4 = q4;
    packet.target_dis = target_dis;
    packet.sys_stat = sys_stat;
    packet.sys_data = sys_data;
    packet.altitude = altitude;
    packet.speed_N = speed_N;
    packet.speed_E = speed_E;
    packet.speed_G = speed_G;
    packet.roll = roll;
    packet.pitch = pitch;
    packet.yaw = yaw;
    packet.acc_X = acc_X;
    packet.acc_Y = acc_Y;
    packet.acc_Z = acc_Z;
    packet.angu_vel_X = angu_vel_X;
    packet.angu_vel_Y = angu_vel_Y;
    packet.angu_vel_Z = angu_vel_Z;
    packet.ctrl_rudder_1 = ctrl_rudder_1;
    packet.ctrl_rudder_2 = ctrl_rudder_2;
    packet.ctrl_rudder_3 = ctrl_rudder_3;
    packet.ctrl_rudder_4 = ctrl_rudder_4;
    packet.fdbk_rudder_1 = fdbk_rudder_1;
    packet.fdbk_rudder_2 = fdbk_rudder_2;
    packet.fdbk_rudder_3 = fdbk_rudder_3;
    packet.fdbk_rudder_4 = fdbk_rudder_4;
    packet.attack_angu = attack_angu;
    packet.side_slip_angu = side_slip_angu;
    packet.throttle = throttle;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_XMT_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_XMT_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_XMT_STATUS_MIN_LEN, MAVLINK_MSG_ID_XMT_STATUS_LEN, MAVLINK_MSG_ID_XMT_STATUS_CRC);
}

/**
 * @brief Pack a xmt_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] 系统时标（字节 1~4）
 * @param lon [degree] 经度（字节 5~8），[-180,180]，LSB：180/(2^31-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param lat [degree] 纬度（字节 9~12），[-90,90]，LSB：90/(2^31-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param altitude [m] 高度（字节 13~14），[-500,5000]，LSB：0.1，零偏：-500；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param speed_N [m/s] 北向速度（字节 15~16），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param speed_E [m/s] 东向速度（字节 17~18），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param speed_G [m/s] 地向速度（字节 19~20），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param roll [degree] 滚转角（字节 21~22），[-180,180]，LSB：180/(2^15-1)
 * @param pitch [degree] 俯仰角（字节 23~24），[-90,90]，LSB：180/(2^15-1)
 * @param yaw [degree] 偏航角（字节 25~26），[-180,180]，LSB：180/(2^15-1)
 * @param q1  四元数1（w，body→NED，字节 27~30），[-1,1]，LSB：1/(2^31-1)
 * @param q2  四元数2（x，body→NED，字节 31~34），[-1,1]，LSB：1/(2^31-1)
 * @param q3  四元数3（y，body→NED，字节 35~38），[-1,1]，LSB：1/(2^31-1)
 * @param q4  四元数4（z，body→NED，字节 39~42），[-1,1]，LSB：1/(2^31-1)
 * @param acc_X [m/s^2] 加速度X（字节 43~44），[-160,160]，LSB：160/(2^15-1)
 * @param acc_Y [m/s^2] 加速度Y（字节 45~46），[-160,160]，LSB：160/(2^15-1)
 * @param acc_Z [m/s^2] 加速度Z（字节 47~48），[-160,160]，LSB：160/(2^15-1)
 * @param angu_vel_X [degree/s] 角速度X（字节 49~50），[-400,400]，LSB：400/(2^15-1)
 * @param angu_vel_Y [degree/s] 角速度Y（字节 51~52），[-400,400]，LSB：400/(2^15-1)
 * @param angu_vel_Z [degree/s] 角速度Z（字节 53~54），[-400,400]，LSB：400/(2^15-1)
 * @param ctrl_rudder_1 [degree] 电机控1（字节 55~56），[-30,30]，LSB：30/(2^15-1)
 * @param ctrl_rudder_2 [degree] 电机控2（字节 57~58），[-30,30]，LSB：30/(2^15-1)
 * @param ctrl_rudder_3 [degree] 电机控3（字节 59~60），[-30,30]，LSB：30/(2^15-1)
 * @param ctrl_rudder_4 [degree] 电机控4（字节 61~62），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_1 [degree] 电机控反馈1（字节 63~64），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_2 [degree] 电机控反馈2（字节 65~66），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_3 [degree] 电机控反馈3（字节 67~68），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_4 [degree] 电机控反馈4（字节 69~70），[-30,30]，LSB：30/(2^15-1)
 * @param attack_angu [degree] 攻角（字节 71~72），[-30,30]，LSB：30/(2^15-1)
 * @param side_slip_angu [degree] 侧滑角（字节 73~74），[-30,30]，LSB：30/(2^15-1)
 * @param throttle  油门（字节 75~76），[0,1]，LSB：0.0001
 * @param target_dis [m] 机目距离（字节 77~80），[0, 4294967295]，LSB：0.01
 * @param sys_stat  系统状态字（字节 81~84）：bit0~1 自检状态（0 N/A，1 自检中，2 自检好，3 自检故障），bit2 GPS定位状态（0 未定位，1 已定位），bit3 主惯导数据接收状态（0 未接收，1 已接收），bit4~5 对准状态（0 准备，1 对准中，2 对准/装订完成，3 对准失败），bit6 对准模式（0 A传递对准，1 B仿真装订），bit7 导航模式（0 纯惯性，1 组合导航），bit8 导引头观测情况（0 观测无效，1 观测有效），bit9 导引头锁定情况（0 搜索状态，1 锁定），bit10~31 保留（填 0）
 * @param sys_data  系统数据字（字节 85~88）
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_xmt_status_pack_status(uint32_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t time_boot_ms, int32_t lon, int32_t lat, uint16_t altitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, int16_t roll, int16_t pitch, int16_t yaw, int32_t q1, int32_t q2, int32_t q3, int32_t q4, int16_t acc_X, int16_t acc_Y, int16_t acc_Z, int16_t angu_vel_X, int16_t angu_vel_Y, int16_t angu_vel_Z, int16_t ctrl_rudder_1, int16_t ctrl_rudder_2, int16_t ctrl_rudder_3, int16_t ctrl_rudder_4, int16_t fdbk_rudder_1, int16_t fdbk_rudder_2, int16_t fdbk_rudder_3, int16_t fdbk_rudder_4, int16_t attack_angu, int16_t side_slip_angu, uint16_t throttle, uint32_t target_dis, uint32_t sys_stat, uint32_t sys_data)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_XMT_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_int32_t(buf, 4, lon);
    _mav_put_int32_t(buf, 8, lat);
    _mav_put_int32_t(buf, 12, q1);
    _mav_put_int32_t(buf, 16, q2);
    _mav_put_int32_t(buf, 20, q3);
    _mav_put_int32_t(buf, 24, q4);
    _mav_put_uint32_t(buf, 28, target_dis);
    _mav_put_uint32_t(buf, 32, sys_stat);
    _mav_put_uint32_t(buf, 36, sys_data);
    _mav_put_uint16_t(buf, 40, altitude);
    _mav_put_int16_t(buf, 42, speed_N);
    _mav_put_int16_t(buf, 44, speed_E);
    _mav_put_int16_t(buf, 46, speed_G);
    _mav_put_int16_t(buf, 48, roll);
    _mav_put_int16_t(buf, 50, pitch);
    _mav_put_int16_t(buf, 52, yaw);
    _mav_put_int16_t(buf, 54, acc_X);
    _mav_put_int16_t(buf, 56, acc_Y);
    _mav_put_int16_t(buf, 58, acc_Z);
    _mav_put_int16_t(buf, 60, angu_vel_X);
    _mav_put_int16_t(buf, 62, angu_vel_Y);
    _mav_put_int16_t(buf, 64, angu_vel_Z);
    _mav_put_int16_t(buf, 66, ctrl_rudder_1);
    _mav_put_int16_t(buf, 68, ctrl_rudder_2);
    _mav_put_int16_t(buf, 70, ctrl_rudder_3);
    _mav_put_int16_t(buf, 72, ctrl_rudder_4);
    _mav_put_int16_t(buf, 74, fdbk_rudder_1);
    _mav_put_int16_t(buf, 76, fdbk_rudder_2);
    _mav_put_int16_t(buf, 78, fdbk_rudder_3);
    _mav_put_int16_t(buf, 80, fdbk_rudder_4);
    _mav_put_int16_t(buf, 82, attack_angu);
    _mav_put_int16_t(buf, 84, side_slip_angu);
    _mav_put_uint16_t(buf, 86, throttle);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_XMT_STATUS_LEN);
#else
    mavlink_xmt_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.lon = lon;
    packet.lat = lat;
    packet.q1 = q1;
    packet.q2 = q2;
    packet.q3 = q3;
    packet.q4 = q4;
    packet.target_dis = target_dis;
    packet.sys_stat = sys_stat;
    packet.sys_data = sys_data;
    packet.altitude = altitude;
    packet.speed_N = speed_N;
    packet.speed_E = speed_E;
    packet.speed_G = speed_G;
    packet.roll = roll;
    packet.pitch = pitch;
    packet.yaw = yaw;
    packet.acc_X = acc_X;
    packet.acc_Y = acc_Y;
    packet.acc_Z = acc_Z;
    packet.angu_vel_X = angu_vel_X;
    packet.angu_vel_Y = angu_vel_Y;
    packet.angu_vel_Z = angu_vel_Z;
    packet.ctrl_rudder_1 = ctrl_rudder_1;
    packet.ctrl_rudder_2 = ctrl_rudder_2;
    packet.ctrl_rudder_3 = ctrl_rudder_3;
    packet.ctrl_rudder_4 = ctrl_rudder_4;
    packet.fdbk_rudder_1 = fdbk_rudder_1;
    packet.fdbk_rudder_2 = fdbk_rudder_2;
    packet.fdbk_rudder_3 = fdbk_rudder_3;
    packet.fdbk_rudder_4 = fdbk_rudder_4;
    packet.attack_angu = attack_angu;
    packet.side_slip_angu = side_slip_angu;
    packet.throttle = throttle;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_XMT_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_XMT_STATUS;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_XMT_STATUS_MIN_LEN, MAVLINK_MSG_ID_XMT_STATUS_LEN, MAVLINK_MSG_ID_XMT_STATUS_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_XMT_STATUS_MIN_LEN, MAVLINK_MSG_ID_XMT_STATUS_LEN, 0);
#endif
}

/**
 * @brief Pack a xmt_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param time_boot_ms [ms] 系统时标（字节 1~4）
 * @param lon [degree] 经度（字节 5~8），[-180,180]，LSB：180/(2^31-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param lat [degree] 纬度（字节 9~12），[-90,90]，LSB：90/(2^31-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param altitude [m] 高度（字节 13~14），[-500,5000]，LSB：0.1，零偏：-500；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param speed_N [m/s] 北向速度（字节 15~16），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param speed_E [m/s] 东向速度（字节 17~18），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param speed_G [m/s] 地向速度（字节 19~20），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param roll [degree] 滚转角（字节 21~22），[-180,180]，LSB：180/(2^15-1)
 * @param pitch [degree] 俯仰角（字节 23~24），[-90,90]，LSB：180/(2^15-1)
 * @param yaw [degree] 偏航角（字节 25~26），[-180,180]，LSB：180/(2^15-1)
 * @param q1  四元数1（w，body→NED，字节 27~30），[-1,1]，LSB：1/(2^31-1)
 * @param q2  四元数2（x，body→NED，字节 31~34），[-1,1]，LSB：1/(2^31-1)
 * @param q3  四元数3（y，body→NED，字节 35~38），[-1,1]，LSB：1/(2^31-1)
 * @param q4  四元数4（z，body→NED，字节 39~42），[-1,1]，LSB：1/(2^31-1)
 * @param acc_X [m/s^2] 加速度X（字节 43~44），[-160,160]，LSB：160/(2^15-1)
 * @param acc_Y [m/s^2] 加速度Y（字节 45~46），[-160,160]，LSB：160/(2^15-1)
 * @param acc_Z [m/s^2] 加速度Z（字节 47~48），[-160,160]，LSB：160/(2^15-1)
 * @param angu_vel_X [degree/s] 角速度X（字节 49~50），[-400,400]，LSB：400/(2^15-1)
 * @param angu_vel_Y [degree/s] 角速度Y（字节 51~52），[-400,400]，LSB：400/(2^15-1)
 * @param angu_vel_Z [degree/s] 角速度Z（字节 53~54），[-400,400]，LSB：400/(2^15-1)
 * @param ctrl_rudder_1 [degree] 电机控1（字节 55~56），[-30,30]，LSB：30/(2^15-1)
 * @param ctrl_rudder_2 [degree] 电机控2（字节 57~58），[-30,30]，LSB：30/(2^15-1)
 * @param ctrl_rudder_3 [degree] 电机控3（字节 59~60），[-30,30]，LSB：30/(2^15-1)
 * @param ctrl_rudder_4 [degree] 电机控4（字节 61~62），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_1 [degree] 电机控反馈1（字节 63~64），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_2 [degree] 电机控反馈2（字节 65~66），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_3 [degree] 电机控反馈3（字节 67~68），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_4 [degree] 电机控反馈4（字节 69~70），[-30,30]，LSB：30/(2^15-1)
 * @param attack_angu [degree] 攻角（字节 71~72），[-30,30]，LSB：30/(2^15-1)
 * @param side_slip_angu [degree] 侧滑角（字节 73~74），[-30,30]，LSB：30/(2^15-1)
 * @param throttle  油门（字节 75~76），[0,1]，LSB：0.0001
 * @param target_dis [m] 机目距离（字节 77~80），[0, 4294967295]，LSB：0.01
 * @param sys_stat  系统状态字（字节 81~84）：bit0~1 自检状态（0 N/A，1 自检中，2 自检好，3 自检故障），bit2 GPS定位状态（0 未定位，1 已定位），bit3 主惯导数据接收状态（0 未接收，1 已接收），bit4~5 对准状态（0 准备，1 对准中，2 对准/装订完成，3 对准失败），bit6 对准模式（0 A传递对准，1 B仿真装订），bit7 导航模式（0 纯惯性，1 组合导航），bit8 导引头观测情况（0 观测无效，1 观测有效），bit9 导引头锁定情况（0 搜索状态，1 锁定），bit10~31 保留（填 0）
 * @param sys_data  系统数据字（字节 85~88）
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_xmt_status_pack_chan(uint32_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t time_boot_ms,int32_t lon,int32_t lat,uint16_t altitude,int16_t speed_N,int16_t speed_E,int16_t speed_G,int16_t roll,int16_t pitch,int16_t yaw,int32_t q1,int32_t q2,int32_t q3,int32_t q4,int16_t acc_X,int16_t acc_Y,int16_t acc_Z,int16_t angu_vel_X,int16_t angu_vel_Y,int16_t angu_vel_Z,int16_t ctrl_rudder_1,int16_t ctrl_rudder_2,int16_t ctrl_rudder_3,int16_t ctrl_rudder_4,int16_t fdbk_rudder_1,int16_t fdbk_rudder_2,int16_t fdbk_rudder_3,int16_t fdbk_rudder_4,int16_t attack_angu,int16_t side_slip_angu,uint16_t throttle,uint32_t target_dis,uint32_t sys_stat,uint32_t sys_data)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_XMT_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_int32_t(buf, 4, lon);
    _mav_put_int32_t(buf, 8, lat);
    _mav_put_int32_t(buf, 12, q1);
    _mav_put_int32_t(buf, 16, q2);
    _mav_put_int32_t(buf, 20, q3);
    _mav_put_int32_t(buf, 24, q4);
    _mav_put_uint32_t(buf, 28, target_dis);
    _mav_put_uint32_t(buf, 32, sys_stat);
    _mav_put_uint32_t(buf, 36, sys_data);
    _mav_put_uint16_t(buf, 40, altitude);
    _mav_put_int16_t(buf, 42, speed_N);
    _mav_put_int16_t(buf, 44, speed_E);
    _mav_put_int16_t(buf, 46, speed_G);
    _mav_put_int16_t(buf, 48, roll);
    _mav_put_int16_t(buf, 50, pitch);
    _mav_put_int16_t(buf, 52, yaw);
    _mav_put_int16_t(buf, 54, acc_X);
    _mav_put_int16_t(buf, 56, acc_Y);
    _mav_put_int16_t(buf, 58, acc_Z);
    _mav_put_int16_t(buf, 60, angu_vel_X);
    _mav_put_int16_t(buf, 62, angu_vel_Y);
    _mav_put_int16_t(buf, 64, angu_vel_Z);
    _mav_put_int16_t(buf, 66, ctrl_rudder_1);
    _mav_put_int16_t(buf, 68, ctrl_rudder_2);
    _mav_put_int16_t(buf, 70, ctrl_rudder_3);
    _mav_put_int16_t(buf, 72, ctrl_rudder_4);
    _mav_put_int16_t(buf, 74, fdbk_rudder_1);
    _mav_put_int16_t(buf, 76, fdbk_rudder_2);
    _mav_put_int16_t(buf, 78, fdbk_rudder_3);
    _mav_put_int16_t(buf, 80, fdbk_rudder_4);
    _mav_put_int16_t(buf, 82, attack_angu);
    _mav_put_int16_t(buf, 84, side_slip_angu);
    _mav_put_uint16_t(buf, 86, throttle);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_XMT_STATUS_LEN);
#else
    mavlink_xmt_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.lon = lon;
    packet.lat = lat;
    packet.q1 = q1;
    packet.q2 = q2;
    packet.q3 = q3;
    packet.q4 = q4;
    packet.target_dis = target_dis;
    packet.sys_stat = sys_stat;
    packet.sys_data = sys_data;
    packet.altitude = altitude;
    packet.speed_N = speed_N;
    packet.speed_E = speed_E;
    packet.speed_G = speed_G;
    packet.roll = roll;
    packet.pitch = pitch;
    packet.yaw = yaw;
    packet.acc_X = acc_X;
    packet.acc_Y = acc_Y;
    packet.acc_Z = acc_Z;
    packet.angu_vel_X = angu_vel_X;
    packet.angu_vel_Y = angu_vel_Y;
    packet.angu_vel_Z = angu_vel_Z;
    packet.ctrl_rudder_1 = ctrl_rudder_1;
    packet.ctrl_rudder_2 = ctrl_rudder_2;
    packet.ctrl_rudder_3 = ctrl_rudder_3;
    packet.ctrl_rudder_4 = ctrl_rudder_4;
    packet.fdbk_rudder_1 = fdbk_rudder_1;
    packet.fdbk_rudder_2 = fdbk_rudder_2;
    packet.fdbk_rudder_3 = fdbk_rudder_3;
    packet.fdbk_rudder_4 = fdbk_rudder_4;
    packet.attack_angu = attack_angu;
    packet.side_slip_angu = side_slip_angu;
    packet.throttle = throttle;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_XMT_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_XMT_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_XMT_STATUS_MIN_LEN, MAVLINK_MSG_ID_XMT_STATUS_LEN, MAVLINK_MSG_ID_XMT_STATUS_CRC);
}

/**
 * @brief Encode a xmt_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param xmt_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_xmt_status_encode(uint32_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_xmt_status_t* xmt_status)
{
    return mavlink_msg_xmt_status_pack(system_id, component_id, msg, xmt_status->time_boot_ms, xmt_status->lon, xmt_status->lat, xmt_status->altitude, xmt_status->speed_N, xmt_status->speed_E, xmt_status->speed_G, xmt_status->roll, xmt_status->pitch, xmt_status->yaw, xmt_status->q1, xmt_status->q2, xmt_status->q3, xmt_status->q4, xmt_status->acc_X, xmt_status->acc_Y, xmt_status->acc_Z, xmt_status->angu_vel_X, xmt_status->angu_vel_Y, xmt_status->angu_vel_Z, xmt_status->ctrl_rudder_1, xmt_status->ctrl_rudder_2, xmt_status->ctrl_rudder_3, xmt_status->ctrl_rudder_4, xmt_status->fdbk_rudder_1, xmt_status->fdbk_rudder_2, xmt_status->fdbk_rudder_3, xmt_status->fdbk_rudder_4, xmt_status->attack_angu, xmt_status->side_slip_angu, xmt_status->throttle, xmt_status->target_dis, xmt_status->sys_stat, xmt_status->sys_data);
}

/**
 * @brief Encode a xmt_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param xmt_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_xmt_status_encode_chan(uint32_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_xmt_status_t* xmt_status)
{
    return mavlink_msg_xmt_status_pack_chan(system_id, component_id, chan, msg, xmt_status->time_boot_ms, xmt_status->lon, xmt_status->lat, xmt_status->altitude, xmt_status->speed_N, xmt_status->speed_E, xmt_status->speed_G, xmt_status->roll, xmt_status->pitch, xmt_status->yaw, xmt_status->q1, xmt_status->q2, xmt_status->q3, xmt_status->q4, xmt_status->acc_X, xmt_status->acc_Y, xmt_status->acc_Z, xmt_status->angu_vel_X, xmt_status->angu_vel_Y, xmt_status->angu_vel_Z, xmt_status->ctrl_rudder_1, xmt_status->ctrl_rudder_2, xmt_status->ctrl_rudder_3, xmt_status->ctrl_rudder_4, xmt_status->fdbk_rudder_1, xmt_status->fdbk_rudder_2, xmt_status->fdbk_rudder_3, xmt_status->fdbk_rudder_4, xmt_status->attack_angu, xmt_status->side_slip_angu, xmt_status->throttle, xmt_status->target_dis, xmt_status->sys_stat, xmt_status->sys_data);
}

/**
 * @brief Encode a xmt_status struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param xmt_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_xmt_status_encode_status(uint32_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_xmt_status_t* xmt_status)
{
    return mavlink_msg_xmt_status_pack_status(system_id, component_id, _status, msg,  xmt_status->time_boot_ms, xmt_status->lon, xmt_status->lat, xmt_status->altitude, xmt_status->speed_N, xmt_status->speed_E, xmt_status->speed_G, xmt_status->roll, xmt_status->pitch, xmt_status->yaw, xmt_status->q1, xmt_status->q2, xmt_status->q3, xmt_status->q4, xmt_status->acc_X, xmt_status->acc_Y, xmt_status->acc_Z, xmt_status->angu_vel_X, xmt_status->angu_vel_Y, xmt_status->angu_vel_Z, xmt_status->ctrl_rudder_1, xmt_status->ctrl_rudder_2, xmt_status->ctrl_rudder_3, xmt_status->ctrl_rudder_4, xmt_status->fdbk_rudder_1, xmt_status->fdbk_rudder_2, xmt_status->fdbk_rudder_3, xmt_status->fdbk_rudder_4, xmt_status->attack_angu, xmt_status->side_slip_angu, xmt_status->throttle, xmt_status->target_dis, xmt_status->sys_stat, xmt_status->sys_data);
}

/**
 * @brief Send a xmt_status message
 * @param chan MAVLink channel to send the message
 *
 * @param time_boot_ms [ms] 系统时标（字节 1~4）
 * @param lon [degree] 经度（字节 5~8），[-180,180]，LSB：180/(2^31-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param lat [degree] 纬度（字节 9~12），[-90,90]，LSB：90/(2^31-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param altitude [m] 高度（字节 13~14），[-500,5000]，LSB：0.1，零偏：-500；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param speed_N [m/s] 北向速度（字节 15~16），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param speed_E [m/s] 东向速度（字节 17~18），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param speed_G [m/s] 地向速度（字节 19~20），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 * @param roll [degree] 滚转角（字节 21~22），[-180,180]，LSB：180/(2^15-1)
 * @param pitch [degree] 俯仰角（字节 23~24），[-90,90]，LSB：180/(2^15-1)
 * @param yaw [degree] 偏航角（字节 25~26），[-180,180]，LSB：180/(2^15-1)
 * @param q1  四元数1（w，body→NED，字节 27~30），[-1,1]，LSB：1/(2^31-1)
 * @param q2  四元数2（x，body→NED，字节 31~34），[-1,1]，LSB：1/(2^31-1)
 * @param q3  四元数3（y，body→NED，字节 35~38），[-1,1]，LSB：1/(2^31-1)
 * @param q4  四元数4（z，body→NED，字节 39~42），[-1,1]，LSB：1/(2^31-1)
 * @param acc_X [m/s^2] 加速度X（字节 43~44），[-160,160]，LSB：160/(2^15-1)
 * @param acc_Y [m/s^2] 加速度Y（字节 45~46），[-160,160]，LSB：160/(2^15-1)
 * @param acc_Z [m/s^2] 加速度Z（字节 47~48），[-160,160]，LSB：160/(2^15-1)
 * @param angu_vel_X [degree/s] 角速度X（字节 49~50），[-400,400]，LSB：400/(2^15-1)
 * @param angu_vel_Y [degree/s] 角速度Y（字节 51~52），[-400,400]，LSB：400/(2^15-1)
 * @param angu_vel_Z [degree/s] 角速度Z（字节 53~54），[-400,400]，LSB：400/(2^15-1)
 * @param ctrl_rudder_1 [degree] 电机控1（字节 55~56），[-30,30]，LSB：30/(2^15-1)
 * @param ctrl_rudder_2 [degree] 电机控2（字节 57~58），[-30,30]，LSB：30/(2^15-1)
 * @param ctrl_rudder_3 [degree] 电机控3（字节 59~60），[-30,30]，LSB：30/(2^15-1)
 * @param ctrl_rudder_4 [degree] 电机控4（字节 61~62），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_1 [degree] 电机控反馈1（字节 63~64），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_2 [degree] 电机控反馈2（字节 65~66），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_3 [degree] 电机控反馈3（字节 67~68），[-30,30]，LSB：30/(2^15-1)
 * @param fdbk_rudder_4 [degree] 电机控反馈4（字节 69~70），[-30,30]，LSB：30/(2^15-1)
 * @param attack_angu [degree] 攻角（字节 71~72），[-30,30]，LSB：30/(2^15-1)
 * @param side_slip_angu [degree] 侧滑角（字节 73~74），[-30,30]，LSB：30/(2^15-1)
 * @param throttle  油门（字节 75~76），[0,1]，LSB：0.0001
 * @param target_dis [m] 机目距离（字节 77~80），[0, 4294967295]，LSB：0.01
 * @param sys_stat  系统状态字（字节 81~84）：bit0~1 自检状态（0 N/A，1 自检中，2 自检好，3 自检故障），bit2 GPS定位状态（0 未定位，1 已定位），bit3 主惯导数据接收状态（0 未接收，1 已接收），bit4~5 对准状态（0 准备，1 对准中，2 对准/装订完成，3 对准失败），bit6 对准模式（0 A传递对准，1 B仿真装订），bit7 导航模式（0 纯惯性，1 组合导航），bit8 导引头观测情况（0 观测无效，1 观测有效），bit9 导引头锁定情况（0 搜索状态，1 锁定），bit10~31 保留（填 0）
 * @param sys_data  系统数据字（字节 85~88）
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_xmt_status_send(mavlink_channel_t chan, uint32_t time_boot_ms, int32_t lon, int32_t lat, uint16_t altitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, int16_t roll, int16_t pitch, int16_t yaw, int32_t q1, int32_t q2, int32_t q3, int32_t q4, int16_t acc_X, int16_t acc_Y, int16_t acc_Z, int16_t angu_vel_X, int16_t angu_vel_Y, int16_t angu_vel_Z, int16_t ctrl_rudder_1, int16_t ctrl_rudder_2, int16_t ctrl_rudder_3, int16_t ctrl_rudder_4, int16_t fdbk_rudder_1, int16_t fdbk_rudder_2, int16_t fdbk_rudder_3, int16_t fdbk_rudder_4, int16_t attack_angu, int16_t side_slip_angu, uint16_t throttle, uint32_t target_dis, uint32_t sys_stat, uint32_t sys_data)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_XMT_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_int32_t(buf, 4, lon);
    _mav_put_int32_t(buf, 8, lat);
    _mav_put_int32_t(buf, 12, q1);
    _mav_put_int32_t(buf, 16, q2);
    _mav_put_int32_t(buf, 20, q3);
    _mav_put_int32_t(buf, 24, q4);
    _mav_put_uint32_t(buf, 28, target_dis);
    _mav_put_uint32_t(buf, 32, sys_stat);
    _mav_put_uint32_t(buf, 36, sys_data);
    _mav_put_uint16_t(buf, 40, altitude);
    _mav_put_int16_t(buf, 42, speed_N);
    _mav_put_int16_t(buf, 44, speed_E);
    _mav_put_int16_t(buf, 46, speed_G);
    _mav_put_int16_t(buf, 48, roll);
    _mav_put_int16_t(buf, 50, pitch);
    _mav_put_int16_t(buf, 52, yaw);
    _mav_put_int16_t(buf, 54, acc_X);
    _mav_put_int16_t(buf, 56, acc_Y);
    _mav_put_int16_t(buf, 58, acc_Z);
    _mav_put_int16_t(buf, 60, angu_vel_X);
    _mav_put_int16_t(buf, 62, angu_vel_Y);
    _mav_put_int16_t(buf, 64, angu_vel_Z);
    _mav_put_int16_t(buf, 66, ctrl_rudder_1);
    _mav_put_int16_t(buf, 68, ctrl_rudder_2);
    _mav_put_int16_t(buf, 70, ctrl_rudder_3);
    _mav_put_int16_t(buf, 72, ctrl_rudder_4);
    _mav_put_int16_t(buf, 74, fdbk_rudder_1);
    _mav_put_int16_t(buf, 76, fdbk_rudder_2);
    _mav_put_int16_t(buf, 78, fdbk_rudder_3);
    _mav_put_int16_t(buf, 80, fdbk_rudder_4);
    _mav_put_int16_t(buf, 82, attack_angu);
    _mav_put_int16_t(buf, 84, side_slip_angu);
    _mav_put_uint16_t(buf, 86, throttle);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_XMT_STATUS, buf, MAVLINK_MSG_ID_XMT_STATUS_MIN_LEN, MAVLINK_MSG_ID_XMT_STATUS_LEN, MAVLINK_MSG_ID_XMT_STATUS_CRC);
#else
    mavlink_xmt_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.lon = lon;
    packet.lat = lat;
    packet.q1 = q1;
    packet.q2 = q2;
    packet.q3 = q3;
    packet.q4 = q4;
    packet.target_dis = target_dis;
    packet.sys_stat = sys_stat;
    packet.sys_data = sys_data;
    packet.altitude = altitude;
    packet.speed_N = speed_N;
    packet.speed_E = speed_E;
    packet.speed_G = speed_G;
    packet.roll = roll;
    packet.pitch = pitch;
    packet.yaw = yaw;
    packet.acc_X = acc_X;
    packet.acc_Y = acc_Y;
    packet.acc_Z = acc_Z;
    packet.angu_vel_X = angu_vel_X;
    packet.angu_vel_Y = angu_vel_Y;
    packet.angu_vel_Z = angu_vel_Z;
    packet.ctrl_rudder_1 = ctrl_rudder_1;
    packet.ctrl_rudder_2 = ctrl_rudder_2;
    packet.ctrl_rudder_3 = ctrl_rudder_3;
    packet.ctrl_rudder_4 = ctrl_rudder_4;
    packet.fdbk_rudder_1 = fdbk_rudder_1;
    packet.fdbk_rudder_2 = fdbk_rudder_2;
    packet.fdbk_rudder_3 = fdbk_rudder_3;
    packet.fdbk_rudder_4 = fdbk_rudder_4;
    packet.attack_angu = attack_angu;
    packet.side_slip_angu = side_slip_angu;
    packet.throttle = throttle;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_XMT_STATUS, (const char *)&packet, MAVLINK_MSG_ID_XMT_STATUS_MIN_LEN, MAVLINK_MSG_ID_XMT_STATUS_LEN, MAVLINK_MSG_ID_XMT_STATUS_CRC);
#endif
}

/**
 * @brief Send a xmt_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_xmt_status_send_struct(mavlink_channel_t chan, const mavlink_xmt_status_t* xmt_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_xmt_status_send(chan, xmt_status->time_boot_ms, xmt_status->lon, xmt_status->lat, xmt_status->altitude, xmt_status->speed_N, xmt_status->speed_E, xmt_status->speed_G, xmt_status->roll, xmt_status->pitch, xmt_status->yaw, xmt_status->q1, xmt_status->q2, xmt_status->q3, xmt_status->q4, xmt_status->acc_X, xmt_status->acc_Y, xmt_status->acc_Z, xmt_status->angu_vel_X, xmt_status->angu_vel_Y, xmt_status->angu_vel_Z, xmt_status->ctrl_rudder_1, xmt_status->ctrl_rudder_2, xmt_status->ctrl_rudder_3, xmt_status->ctrl_rudder_4, xmt_status->fdbk_rudder_1, xmt_status->fdbk_rudder_2, xmt_status->fdbk_rudder_3, xmt_status->fdbk_rudder_4, xmt_status->attack_angu, xmt_status->side_slip_angu, xmt_status->throttle, xmt_status->target_dis, xmt_status->sys_stat, xmt_status->sys_data);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_XMT_STATUS, (const char *)xmt_status, MAVLINK_MSG_ID_XMT_STATUS_MIN_LEN, MAVLINK_MSG_ID_XMT_STATUS_LEN, MAVLINK_MSG_ID_XMT_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_XMT_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_xmt_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t time_boot_ms, int32_t lon, int32_t lat, uint16_t altitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, int16_t roll, int16_t pitch, int16_t yaw, int32_t q1, int32_t q2, int32_t q3, int32_t q4, int16_t acc_X, int16_t acc_Y, int16_t acc_Z, int16_t angu_vel_X, int16_t angu_vel_Y, int16_t angu_vel_Z, int16_t ctrl_rudder_1, int16_t ctrl_rudder_2, int16_t ctrl_rudder_3, int16_t ctrl_rudder_4, int16_t fdbk_rudder_1, int16_t fdbk_rudder_2, int16_t fdbk_rudder_3, int16_t fdbk_rudder_4, int16_t attack_angu, int16_t side_slip_angu, uint16_t throttle, uint32_t target_dis, uint32_t sys_stat, uint32_t sys_data)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_int32_t(buf, 4, lon);
    _mav_put_int32_t(buf, 8, lat);
    _mav_put_int32_t(buf, 12, q1);
    _mav_put_int32_t(buf, 16, q2);
    _mav_put_int32_t(buf, 20, q3);
    _mav_put_int32_t(buf, 24, q4);
    _mav_put_uint32_t(buf, 28, target_dis);
    _mav_put_uint32_t(buf, 32, sys_stat);
    _mav_put_uint32_t(buf, 36, sys_data);
    _mav_put_uint16_t(buf, 40, altitude);
    _mav_put_int16_t(buf, 42, speed_N);
    _mav_put_int16_t(buf, 44, speed_E);
    _mav_put_int16_t(buf, 46, speed_G);
    _mav_put_int16_t(buf, 48, roll);
    _mav_put_int16_t(buf, 50, pitch);
    _mav_put_int16_t(buf, 52, yaw);
    _mav_put_int16_t(buf, 54, acc_X);
    _mav_put_int16_t(buf, 56, acc_Y);
    _mav_put_int16_t(buf, 58, acc_Z);
    _mav_put_int16_t(buf, 60, angu_vel_X);
    _mav_put_int16_t(buf, 62, angu_vel_Y);
    _mav_put_int16_t(buf, 64, angu_vel_Z);
    _mav_put_int16_t(buf, 66, ctrl_rudder_1);
    _mav_put_int16_t(buf, 68, ctrl_rudder_2);
    _mav_put_int16_t(buf, 70, ctrl_rudder_3);
    _mav_put_int16_t(buf, 72, ctrl_rudder_4);
    _mav_put_int16_t(buf, 74, fdbk_rudder_1);
    _mav_put_int16_t(buf, 76, fdbk_rudder_2);
    _mav_put_int16_t(buf, 78, fdbk_rudder_3);
    _mav_put_int16_t(buf, 80, fdbk_rudder_4);
    _mav_put_int16_t(buf, 82, attack_angu);
    _mav_put_int16_t(buf, 84, side_slip_angu);
    _mav_put_uint16_t(buf, 86, throttle);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_XMT_STATUS, buf, MAVLINK_MSG_ID_XMT_STATUS_MIN_LEN, MAVLINK_MSG_ID_XMT_STATUS_LEN, MAVLINK_MSG_ID_XMT_STATUS_CRC);
#else
    mavlink_xmt_status_t *packet = (mavlink_xmt_status_t *)msgbuf;
    packet->time_boot_ms = time_boot_ms;
    packet->lon = lon;
    packet->lat = lat;
    packet->q1 = q1;
    packet->q2 = q2;
    packet->q3 = q3;
    packet->q4 = q4;
    packet->target_dis = target_dis;
    packet->sys_stat = sys_stat;
    packet->sys_data = sys_data;
    packet->altitude = altitude;
    packet->speed_N = speed_N;
    packet->speed_E = speed_E;
    packet->speed_G = speed_G;
    packet->roll = roll;
    packet->pitch = pitch;
    packet->yaw = yaw;
    packet->acc_X = acc_X;
    packet->acc_Y = acc_Y;
    packet->acc_Z = acc_Z;
    packet->angu_vel_X = angu_vel_X;
    packet->angu_vel_Y = angu_vel_Y;
    packet->angu_vel_Z = angu_vel_Z;
    packet->ctrl_rudder_1 = ctrl_rudder_1;
    packet->ctrl_rudder_2 = ctrl_rudder_2;
    packet->ctrl_rudder_3 = ctrl_rudder_3;
    packet->ctrl_rudder_4 = ctrl_rudder_4;
    packet->fdbk_rudder_1 = fdbk_rudder_1;
    packet->fdbk_rudder_2 = fdbk_rudder_2;
    packet->fdbk_rudder_3 = fdbk_rudder_3;
    packet->fdbk_rudder_4 = fdbk_rudder_4;
    packet->attack_angu = attack_angu;
    packet->side_slip_angu = side_slip_angu;
    packet->throttle = throttle;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_XMT_STATUS, (const char *)packet, MAVLINK_MSG_ID_XMT_STATUS_MIN_LEN, MAVLINK_MSG_ID_XMT_STATUS_LEN, MAVLINK_MSG_ID_XMT_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE XMT_STATUS UNPACKING


/**
 * @brief Get field time_boot_ms from xmt_status message
 *
 * @return [ms] 系统时标（字节 1~4）
 */
static inline uint32_t mavlink_msg_xmt_status_get_time_boot_ms(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field lon from xmt_status message
 *
 * @return [degree] 经度（字节 5~8），[-180,180]，LSB：180/(2^31-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 */
static inline int32_t mavlink_msg_xmt_status_get_lon(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  4);
}

/**
 * @brief Get field lat from xmt_status message
 *
 * @return [degree] 纬度（字节 9~12），[-90,90]，LSB：90/(2^31-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 */
static inline int32_t mavlink_msg_xmt_status_get_lat(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  8);
}

/**
 * @brief Get field altitude from xmt_status message
 *
 * @return [m] 高度（字节 13~14），[-500,5000]，LSB：0.1，零偏：-500；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 */
static inline uint16_t mavlink_msg_xmt_status_get_altitude(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  40);
}

/**
 * @brief Get field speed_N from xmt_status message
 *
 * @return [m/s] 北向速度（字节 15~16），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 */
static inline int16_t mavlink_msg_xmt_status_get_speed_N(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  42);
}

/**
 * @brief Get field speed_E from xmt_status message
 *
 * @return [m/s] 东向速度（字节 17~18），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 */
static inline int16_t mavlink_msg_xmt_status_get_speed_E(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  44);
}

/**
 * @brief Get field speed_G from xmt_status message
 *
 * @return [m/s] 地向速度（字节 19~20），[-100,100]，LSB：100/(2^15-1)；来自 Nav 原始解（不可用时回退 AHRS），原始 GPS 见 GNSS_STATUS（13005）
 */
static inline int16_t mavlink_msg_xmt_status_get_speed_G(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  46);
}

/**
 * @brief Get field roll from xmt_status message
 *
 * @return [degree] 滚转角（字节 21~22），[-180,180]，LSB：180/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_roll(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  48);
}

/**
 * @brief Get field pitch from xmt_status message
 *
 * @return [degree] 俯仰角（字节 23~24），[-90,90]，LSB：180/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_pitch(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  50);
}

/**
 * @brief Get field yaw from xmt_status message
 *
 * @return [degree] 偏航角（字节 25~26），[-180,180]，LSB：180/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_yaw(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  52);
}

/**
 * @brief Get field q1 from xmt_status message
 *
 * @return  四元数1（w，body→NED，字节 27~30），[-1,1]，LSB：1/(2^31-1)
 */
static inline int32_t mavlink_msg_xmt_status_get_q1(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  12);
}

/**
 * @brief Get field q2 from xmt_status message
 *
 * @return  四元数2（x，body→NED，字节 31~34），[-1,1]，LSB：1/(2^31-1)
 */
static inline int32_t mavlink_msg_xmt_status_get_q2(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  16);
}

/**
 * @brief Get field q3 from xmt_status message
 *
 * @return  四元数3（y，body→NED，字节 35~38），[-1,1]，LSB：1/(2^31-1)
 */
static inline int32_t mavlink_msg_xmt_status_get_q3(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  20);
}

/**
 * @brief Get field q4 from xmt_status message
 *
 * @return  四元数4（z，body→NED，字节 39~42），[-1,1]，LSB：1/(2^31-1)
 */
static inline int32_t mavlink_msg_xmt_status_get_q4(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  24);
}

/**
 * @brief Get field acc_X from xmt_status message
 *
 * @return [m/s^2] 加速度X（字节 43~44），[-160,160]，LSB：160/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_acc_X(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  54);
}

/**
 * @brief Get field acc_Y from xmt_status message
 *
 * @return [m/s^2] 加速度Y（字节 45~46），[-160,160]，LSB：160/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_acc_Y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  56);
}

/**
 * @brief Get field acc_Z from xmt_status message
 *
 * @return [m/s^2] 加速度Z（字节 47~48），[-160,160]，LSB：160/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_acc_Z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  58);
}

/**
 * @brief Get field angu_vel_X from xmt_status message
 *
 * @return [degree/s] 角速度X（字节 49~50），[-400,400]，LSB：400/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_angu_vel_X(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  60);
}

/**
 * @brief Get field angu_vel_Y from xmt_status message
 *
 * @return [degree/s] 角速度Y（字节 51~52），[-400,400]，LSB：400/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_angu_vel_Y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  62);
}

/**
 * @brief Get field angu_vel_Z from xmt_status message
 *
 * @return [degree/s] 角速度Z（字节 53~54），[-400,400]，LSB：400/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_angu_vel_Z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  64);
}

/**
 * @brief Get field ctrl_rudder_1 from xmt_status message
 *
 * @return [degree] 电机控1（字节 55~56），[-30,30]，LSB：30/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_ctrl_rudder_1(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  66);
}

/**
 * @brief Get field ctrl_rudder_2 from xmt_status message
 *
 * @return [degree] 电机控2（字节 57~58），[-30,30]，LSB：30/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_ctrl_rudder_2(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  68);
}

/**
 * @brief Get field ctrl_rudder_3 from xmt_status message
 *
 * @return [degree] 电机控3（字节 59~60），[-30,30]，LSB：30/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_ctrl_rudder_3(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  70);
}

/**
 * @brief Get field ctrl_rudder_4 from xmt_status message
 *
 * @return [degree] 电机控4（字节 61~62），[-30,30]，LSB：30/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_ctrl_rudder_4(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  72);
}

/**
 * @brief Get field fdbk_rudder_1 from xmt_status message
 *
 * @return [degree] 电机控反馈1（字节 63~64），[-30,30]，LSB：30/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_fdbk_rudder_1(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  74);
}

/**
 * @brief Get field fdbk_rudder_2 from xmt_status message
 *
 * @return [degree] 电机控反馈2（字节 65~66），[-30,30]，LSB：30/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_fdbk_rudder_2(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  76);
}

/**
 * @brief Get field fdbk_rudder_3 from xmt_status message
 *
 * @return [degree] 电机控反馈3（字节 67~68），[-30,30]，LSB：30/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_fdbk_rudder_3(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  78);
}

/**
 * @brief Get field fdbk_rudder_4 from xmt_status message
 *
 * @return [degree] 电机控反馈4（字节 69~70），[-30,30]，LSB：30/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_fdbk_rudder_4(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  80);
}

/**
 * @brief Get field attack_angu from xmt_status message
 *
 * @return [degree] 攻角（字节 71~72），[-30,30]，LSB：30/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_attack_angu(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  82);
}

/**
 * @brief Get field side_slip_angu from xmt_status message
 *
 * @return [degree] 侧滑角（字节 73~74），[-30,30]，LSB：30/(2^15-1)
 */
static inline int16_t mavlink_msg_xmt_status_get_side_slip_angu(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  84);
}

/**
 * @brief Get field throttle from xmt_status message
 *
 * @return  油门（字节 75~76），[0,1]，LSB：0.0001
 */
static inline uint16_t mavlink_msg_xmt_status_get_throttle(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  86);
}

/**
 * @brief Get field target_dis from xmt_status message
 *
 * @return [m] 机目距离（字节 77~80），[0, 4294967295]，LSB：0.01
 */
static inline uint32_t mavlink_msg_xmt_status_get_target_dis(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  28);
}

/**
 * @brief Get field sys_stat from xmt_status message
 *
 * @return  系统状态字（字节 81~84）：bit0~1 自检状态（0 N/A，1 自检中，2 自检好，3 自检故障），bit2 GPS定位状态（0 未定位，1 已定位），bit3 主惯导数据接收状态（0 未接收，1 已接收），bit4~5 对准状态（0 准备，1 对准中，2 对准/装订完成，3 对准失败），bit6 对准模式（0 A传递对准，1 B仿真装订），bit7 导航模式（0 纯惯性，1 组合导航），bit8 导引头观测情况（0 观测无效，1 观测有效），bit9 导引头锁定情况（0 搜索状态，1 锁定），bit10~31 保留（填 0）
 */
static inline uint32_t mavlink_msg_xmt_status_get_sys_stat(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  32);
}

/**
 * @brief Get field sys_data from xmt_status message
 *
 * @return  系统数据字（字节 85~88）
 */
static inline uint32_t mavlink_msg_xmt_status_get_sys_data(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  36);
}

/**
 * @brief Decode a xmt_status message into a struct
 *
 * @param msg The message to decode
 * @param xmt_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_xmt_status_decode(const mavlink_message_t* msg, mavlink_xmt_status_t* xmt_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    xmt_status->time_boot_ms = mavlink_msg_xmt_status_get_time_boot_ms(msg);
    xmt_status->lon = mavlink_msg_xmt_status_get_lon(msg);
    xmt_status->lat = mavlink_msg_xmt_status_get_lat(msg);
    xmt_status->q1 = mavlink_msg_xmt_status_get_q1(msg);
    xmt_status->q2 = mavlink_msg_xmt_status_get_q2(msg);
    xmt_status->q3 = mavlink_msg_xmt_status_get_q3(msg);
    xmt_status->q4 = mavlink_msg_xmt_status_get_q4(msg);
    xmt_status->target_dis = mavlink_msg_xmt_status_get_target_dis(msg);
    xmt_status->sys_stat = mavlink_msg_xmt_status_get_sys_stat(msg);
    xmt_status->sys_data = mavlink_msg_xmt_status_get_sys_data(msg);
    xmt_status->altitude = mavlink_msg_xmt_status_get_altitude(msg);
    xmt_status->speed_N = mavlink_msg_xmt_status_get_speed_N(msg);
    xmt_status->speed_E = mavlink_msg_xmt_status_get_speed_E(msg);
    xmt_status->speed_G = mavlink_msg_xmt_status_get_speed_G(msg);
    xmt_status->roll = mavlink_msg_xmt_status_get_roll(msg);
    xmt_status->pitch = mavlink_msg_xmt_status_get_pitch(msg);
    xmt_status->yaw = mavlink_msg_xmt_status_get_yaw(msg);
    xmt_status->acc_X = mavlink_msg_xmt_status_get_acc_X(msg);
    xmt_status->acc_Y = mavlink_msg_xmt_status_get_acc_Y(msg);
    xmt_status->acc_Z = mavlink_msg_xmt_status_get_acc_Z(msg);
    xmt_status->angu_vel_X = mavlink_msg_xmt_status_get_angu_vel_X(msg);
    xmt_status->angu_vel_Y = mavlink_msg_xmt_status_get_angu_vel_Y(msg);
    xmt_status->angu_vel_Z = mavlink_msg_xmt_status_get_angu_vel_Z(msg);
    xmt_status->ctrl_rudder_1 = mavlink_msg_xmt_status_get_ctrl_rudder_1(msg);
    xmt_status->ctrl_rudder_2 = mavlink_msg_xmt_status_get_ctrl_rudder_2(msg);
    xmt_status->ctrl_rudder_3 = mavlink_msg_xmt_status_get_ctrl_rudder_3(msg);
    xmt_status->ctrl_rudder_4 = mavlink_msg_xmt_status_get_ctrl_rudder_4(msg);
    xmt_status->fdbk_rudder_1 = mavlink_msg_xmt_status_get_fdbk_rudder_1(msg);
    xmt_status->fdbk_rudder_2 = mavlink_msg_xmt_status_get_fdbk_rudder_2(msg);
    xmt_status->fdbk_rudder_3 = mavlink_msg_xmt_status_get_fdbk_rudder_3(msg);
    xmt_status->fdbk_rudder_4 = mavlink_msg_xmt_status_get_fdbk_rudder_4(msg);
    xmt_status->attack_angu = mavlink_msg_xmt_status_get_attack_angu(msg);
    xmt_status->side_slip_angu = mavlink_msg_xmt_status_get_side_slip_angu(msg);
    xmt_status->throttle = mavlink_msg_xmt_status_get_throttle(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_XMT_STATUS_LEN? msg->len : MAVLINK_MSG_ID_XMT_STATUS_LEN;
        memset(xmt_status, 0, MAVLINK_MSG_ID_XMT_STATUS_LEN);
    memcpy(xmt_status, _MAV_PAYLOAD(msg), len);
#endif

}
