#pragma once
// MESSAGE GNSS_STATUS PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_GNSS_STATUS 13005


typedef struct __mavlink_gnss_status_t {
 uint32_t time_boot_ms; /*< [ms] 系统时标*/
 int32_t lon; /*< [deg] 经度，LSB 180/(2^31-1)*/
 int32_t lat; /*< [deg] 纬度，LSB 90/(2^31-1)*/
 uint32_t utc_second_frac; /*<  UTC 秒的小数部分 [0,1]，LSB 1/(2^32-1)*/
 uint16_t altitude; /*< [m] 高度，LSB 0.1，零偏 -500*/
 int16_t speed_N; /*< [m/s] 北向速度，LSB 100/(2^15-1)*/
 int16_t speed_E; /*< [m/s] 东向速度，LSB 100/(2^15-1)*/
 int16_t speed_G; /*< [m/s] 地向速度，LSB 100/(2^15-1)*/
 uint16_t utc_year; /*<  UTC 年*/
 uint8_t utc_month; /*<  UTC 月 [1,12]*/
 uint8_t utc_day; /*<  UTC 日 [1,31]*/
 uint8_t utc_hour; /*<  UTC 时 [0,23]*/
 uint8_t utc_minute; /*<  UTC 分 [0,59]*/
 uint8_t sats; /*<  卫星数 [0,64]*/
 uint8_t pdop; /*<  PDOP，LSB 0.1*/
 uint8_t gnss_status; /*<  状态字：bit0..3 fix_type，bit4 位置有效，bit5 速度有效*/
} mavlink_gnss_status_t;

#define MAVLINK_MSG_ID_GNSS_STATUS_LEN 33
#define MAVLINK_MSG_ID_GNSS_STATUS_MIN_LEN 33
#define MAVLINK_MSG_ID_13005_LEN 33
#define MAVLINK_MSG_ID_13005_MIN_LEN 33

#define MAVLINK_MSG_ID_GNSS_STATUS_CRC 39
#define MAVLINK_MSG_ID_13005_CRC 39



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_GNSS_STATUS { \
    13005, \
    "GNSS_STATUS", \
    16, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_gnss_status_t, time_boot_ms) }, \
         { "lon", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_gnss_status_t, lon) }, \
         { "lat", NULL, MAVLINK_TYPE_INT32_T, 0, 8, offsetof(mavlink_gnss_status_t, lat) }, \
         { "altitude", NULL, MAVLINK_TYPE_UINT16_T, 0, 16, offsetof(mavlink_gnss_status_t, altitude) }, \
         { "speed_N", NULL, MAVLINK_TYPE_INT16_T, 0, 18, offsetof(mavlink_gnss_status_t, speed_N) }, \
         { "speed_E", NULL, MAVLINK_TYPE_INT16_T, 0, 20, offsetof(mavlink_gnss_status_t, speed_E) }, \
         { "speed_G", NULL, MAVLINK_TYPE_INT16_T, 0, 22, offsetof(mavlink_gnss_status_t, speed_G) }, \
         { "utc_year", NULL, MAVLINK_TYPE_UINT16_T, 0, 24, offsetof(mavlink_gnss_status_t, utc_year) }, \
         { "utc_month", NULL, MAVLINK_TYPE_UINT8_T, 0, 26, offsetof(mavlink_gnss_status_t, utc_month) }, \
         { "utc_day", NULL, MAVLINK_TYPE_UINT8_T, 0, 27, offsetof(mavlink_gnss_status_t, utc_day) }, \
         { "utc_hour", NULL, MAVLINK_TYPE_UINT8_T, 0, 28, offsetof(mavlink_gnss_status_t, utc_hour) }, \
         { "utc_minute", NULL, MAVLINK_TYPE_UINT8_T, 0, 29, offsetof(mavlink_gnss_status_t, utc_minute) }, \
         { "utc_second_frac", NULL, MAVLINK_TYPE_UINT32_T, 0, 12, offsetof(mavlink_gnss_status_t, utc_second_frac) }, \
         { "sats", NULL, MAVLINK_TYPE_UINT8_T, 0, 30, offsetof(mavlink_gnss_status_t, sats) }, \
         { "pdop", NULL, MAVLINK_TYPE_UINT8_T, 0, 31, offsetof(mavlink_gnss_status_t, pdop) }, \
         { "gnss_status", NULL, MAVLINK_TYPE_UINT8_T, 0, 32, offsetof(mavlink_gnss_status_t, gnss_status) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_GNSS_STATUS { \
    "GNSS_STATUS", \
    16, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_gnss_status_t, time_boot_ms) }, \
         { "lon", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_gnss_status_t, lon) }, \
         { "lat", NULL, MAVLINK_TYPE_INT32_T, 0, 8, offsetof(mavlink_gnss_status_t, lat) }, \
         { "altitude", NULL, MAVLINK_TYPE_UINT16_T, 0, 16, offsetof(mavlink_gnss_status_t, altitude) }, \
         { "speed_N", NULL, MAVLINK_TYPE_INT16_T, 0, 18, offsetof(mavlink_gnss_status_t, speed_N) }, \
         { "speed_E", NULL, MAVLINK_TYPE_INT16_T, 0, 20, offsetof(mavlink_gnss_status_t, speed_E) }, \
         { "speed_G", NULL, MAVLINK_TYPE_INT16_T, 0, 22, offsetof(mavlink_gnss_status_t, speed_G) }, \
         { "utc_year", NULL, MAVLINK_TYPE_UINT16_T, 0, 24, offsetof(mavlink_gnss_status_t, utc_year) }, \
         { "utc_month", NULL, MAVLINK_TYPE_UINT8_T, 0, 26, offsetof(mavlink_gnss_status_t, utc_month) }, \
         { "utc_day", NULL, MAVLINK_TYPE_UINT8_T, 0, 27, offsetof(mavlink_gnss_status_t, utc_day) }, \
         { "utc_hour", NULL, MAVLINK_TYPE_UINT8_T, 0, 28, offsetof(mavlink_gnss_status_t, utc_hour) }, \
         { "utc_minute", NULL, MAVLINK_TYPE_UINT8_T, 0, 29, offsetof(mavlink_gnss_status_t, utc_minute) }, \
         { "utc_second_frac", NULL, MAVLINK_TYPE_UINT32_T, 0, 12, offsetof(mavlink_gnss_status_t, utc_second_frac) }, \
         { "sats", NULL, MAVLINK_TYPE_UINT8_T, 0, 30, offsetof(mavlink_gnss_status_t, sats) }, \
         { "pdop", NULL, MAVLINK_TYPE_UINT8_T, 0, 31, offsetof(mavlink_gnss_status_t, pdop) }, \
         { "gnss_status", NULL, MAVLINK_TYPE_UINT8_T, 0, 32, offsetof(mavlink_gnss_status_t, gnss_status) }, \
         } \
}
#endif

/**
 * @brief Pack a gnss_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] 系统时标
 * @param lon [deg] 经度，LSB 180/(2^31-1)
 * @param lat [deg] 纬度，LSB 90/(2^31-1)
 * @param altitude [m] 高度，LSB 0.1，零偏 -500
 * @param speed_N [m/s] 北向速度，LSB 100/(2^15-1)
 * @param speed_E [m/s] 东向速度，LSB 100/(2^15-1)
 * @param speed_G [m/s] 地向速度，LSB 100/(2^15-1)
 * @param utc_year  UTC 年
 * @param utc_month  UTC 月 [1,12]
 * @param utc_day  UTC 日 [1,31]
 * @param utc_hour  UTC 时 [0,23]
 * @param utc_minute  UTC 分 [0,59]
 * @param utc_second_frac  UTC 秒的小数部分 [0,1]，LSB 1/(2^32-1)
 * @param sats  卫星数 [0,64]
 * @param pdop  PDOP，LSB 0.1
 * @param gnss_status  状态字：bit0..3 fix_type，bit4 位置有效，bit5 速度有效
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_gnss_status_pack(uint32_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t time_boot_ms, int32_t lon, int32_t lat, uint16_t altitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, uint16_t utc_year, uint8_t utc_month, uint8_t utc_day, uint8_t utc_hour, uint8_t utc_minute, uint32_t utc_second_frac, uint8_t sats, uint8_t pdop, uint8_t gnss_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GNSS_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_int32_t(buf, 4, lon);
    _mav_put_int32_t(buf, 8, lat);
    _mav_put_uint32_t(buf, 12, utc_second_frac);
    _mav_put_uint16_t(buf, 16, altitude);
    _mav_put_int16_t(buf, 18, speed_N);
    _mav_put_int16_t(buf, 20, speed_E);
    _mav_put_int16_t(buf, 22, speed_G);
    _mav_put_uint16_t(buf, 24, utc_year);
    _mav_put_uint8_t(buf, 26, utc_month);
    _mav_put_uint8_t(buf, 27, utc_day);
    _mav_put_uint8_t(buf, 28, utc_hour);
    _mav_put_uint8_t(buf, 29, utc_minute);
    _mav_put_uint8_t(buf, 30, sats);
    _mav_put_uint8_t(buf, 31, pdop);
    _mav_put_uint8_t(buf, 32, gnss_status);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GNSS_STATUS_LEN);
#else
    mavlink_gnss_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.lon = lon;
    packet.lat = lat;
    packet.utc_second_frac = utc_second_frac;
    packet.altitude = altitude;
    packet.speed_N = speed_N;
    packet.speed_E = speed_E;
    packet.speed_G = speed_G;
    packet.utc_year = utc_year;
    packet.utc_month = utc_month;
    packet.utc_day = utc_day;
    packet.utc_hour = utc_hour;
    packet.utc_minute = utc_minute;
    packet.sats = sats;
    packet.pdop = pdop;
    packet.gnss_status = gnss_status;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GNSS_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GNSS_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_GNSS_STATUS_MIN_LEN, MAVLINK_MSG_ID_GNSS_STATUS_LEN, MAVLINK_MSG_ID_GNSS_STATUS_CRC);
}

/**
 * @brief Pack a gnss_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] 系统时标
 * @param lon [deg] 经度，LSB 180/(2^31-1)
 * @param lat [deg] 纬度，LSB 90/(2^31-1)
 * @param altitude [m] 高度，LSB 0.1，零偏 -500
 * @param speed_N [m/s] 北向速度，LSB 100/(2^15-1)
 * @param speed_E [m/s] 东向速度，LSB 100/(2^15-1)
 * @param speed_G [m/s] 地向速度，LSB 100/(2^15-1)
 * @param utc_year  UTC 年
 * @param utc_month  UTC 月 [1,12]
 * @param utc_day  UTC 日 [1,31]
 * @param utc_hour  UTC 时 [0,23]
 * @param utc_minute  UTC 分 [0,59]
 * @param utc_second_frac  UTC 秒的小数部分 [0,1]，LSB 1/(2^32-1)
 * @param sats  卫星数 [0,64]
 * @param pdop  PDOP，LSB 0.1
 * @param gnss_status  状态字：bit0..3 fix_type，bit4 位置有效，bit5 速度有效
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_gnss_status_pack_status(uint32_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t time_boot_ms, int32_t lon, int32_t lat, uint16_t altitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, uint16_t utc_year, uint8_t utc_month, uint8_t utc_day, uint8_t utc_hour, uint8_t utc_minute, uint32_t utc_second_frac, uint8_t sats, uint8_t pdop, uint8_t gnss_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GNSS_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_int32_t(buf, 4, lon);
    _mav_put_int32_t(buf, 8, lat);
    _mav_put_uint32_t(buf, 12, utc_second_frac);
    _mav_put_uint16_t(buf, 16, altitude);
    _mav_put_int16_t(buf, 18, speed_N);
    _mav_put_int16_t(buf, 20, speed_E);
    _mav_put_int16_t(buf, 22, speed_G);
    _mav_put_uint16_t(buf, 24, utc_year);
    _mav_put_uint8_t(buf, 26, utc_month);
    _mav_put_uint8_t(buf, 27, utc_day);
    _mav_put_uint8_t(buf, 28, utc_hour);
    _mav_put_uint8_t(buf, 29, utc_minute);
    _mav_put_uint8_t(buf, 30, sats);
    _mav_put_uint8_t(buf, 31, pdop);
    _mav_put_uint8_t(buf, 32, gnss_status);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GNSS_STATUS_LEN);
#else
    mavlink_gnss_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.lon = lon;
    packet.lat = lat;
    packet.utc_second_frac = utc_second_frac;
    packet.altitude = altitude;
    packet.speed_N = speed_N;
    packet.speed_E = speed_E;
    packet.speed_G = speed_G;
    packet.utc_year = utc_year;
    packet.utc_month = utc_month;
    packet.utc_day = utc_day;
    packet.utc_hour = utc_hour;
    packet.utc_minute = utc_minute;
    packet.sats = sats;
    packet.pdop = pdop;
    packet.gnss_status = gnss_status;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GNSS_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GNSS_STATUS;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GNSS_STATUS_MIN_LEN, MAVLINK_MSG_ID_GNSS_STATUS_LEN, MAVLINK_MSG_ID_GNSS_STATUS_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GNSS_STATUS_MIN_LEN, MAVLINK_MSG_ID_GNSS_STATUS_LEN, 0);
#endif
}

/**
 * @brief Pack a gnss_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param time_boot_ms [ms] 系统时标
 * @param lon [deg] 经度，LSB 180/(2^31-1)
 * @param lat [deg] 纬度，LSB 90/(2^31-1)
 * @param altitude [m] 高度，LSB 0.1，零偏 -500
 * @param speed_N [m/s] 北向速度，LSB 100/(2^15-1)
 * @param speed_E [m/s] 东向速度，LSB 100/(2^15-1)
 * @param speed_G [m/s] 地向速度，LSB 100/(2^15-1)
 * @param utc_year  UTC 年
 * @param utc_month  UTC 月 [1,12]
 * @param utc_day  UTC 日 [1,31]
 * @param utc_hour  UTC 时 [0,23]
 * @param utc_minute  UTC 分 [0,59]
 * @param utc_second_frac  UTC 秒的小数部分 [0,1]，LSB 1/(2^32-1)
 * @param sats  卫星数 [0,64]
 * @param pdop  PDOP，LSB 0.1
 * @param gnss_status  状态字：bit0..3 fix_type，bit4 位置有效，bit5 速度有效
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_gnss_status_pack_chan(uint32_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t time_boot_ms,int32_t lon,int32_t lat,uint16_t altitude,int16_t speed_N,int16_t speed_E,int16_t speed_G,uint16_t utc_year,uint8_t utc_month,uint8_t utc_day,uint8_t utc_hour,uint8_t utc_minute,uint32_t utc_second_frac,uint8_t sats,uint8_t pdop,uint8_t gnss_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GNSS_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_int32_t(buf, 4, lon);
    _mav_put_int32_t(buf, 8, lat);
    _mav_put_uint32_t(buf, 12, utc_second_frac);
    _mav_put_uint16_t(buf, 16, altitude);
    _mav_put_int16_t(buf, 18, speed_N);
    _mav_put_int16_t(buf, 20, speed_E);
    _mav_put_int16_t(buf, 22, speed_G);
    _mav_put_uint16_t(buf, 24, utc_year);
    _mav_put_uint8_t(buf, 26, utc_month);
    _mav_put_uint8_t(buf, 27, utc_day);
    _mav_put_uint8_t(buf, 28, utc_hour);
    _mav_put_uint8_t(buf, 29, utc_minute);
    _mav_put_uint8_t(buf, 30, sats);
    _mav_put_uint8_t(buf, 31, pdop);
    _mav_put_uint8_t(buf, 32, gnss_status);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GNSS_STATUS_LEN);
#else
    mavlink_gnss_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.lon = lon;
    packet.lat = lat;
    packet.utc_second_frac = utc_second_frac;
    packet.altitude = altitude;
    packet.speed_N = speed_N;
    packet.speed_E = speed_E;
    packet.speed_G = speed_G;
    packet.utc_year = utc_year;
    packet.utc_month = utc_month;
    packet.utc_day = utc_day;
    packet.utc_hour = utc_hour;
    packet.utc_minute = utc_minute;
    packet.sats = sats;
    packet.pdop = pdop;
    packet.gnss_status = gnss_status;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GNSS_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GNSS_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_GNSS_STATUS_MIN_LEN, MAVLINK_MSG_ID_GNSS_STATUS_LEN, MAVLINK_MSG_ID_GNSS_STATUS_CRC);
}

/**
 * @brief Encode a gnss_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param gnss_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_gnss_status_encode(uint32_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_gnss_status_t* gnss_status)
{
    return mavlink_msg_gnss_status_pack(system_id, component_id, msg, gnss_status->time_boot_ms, gnss_status->lon, gnss_status->lat, gnss_status->altitude, gnss_status->speed_N, gnss_status->speed_E, gnss_status->speed_G, gnss_status->utc_year, gnss_status->utc_month, gnss_status->utc_day, gnss_status->utc_hour, gnss_status->utc_minute, gnss_status->utc_second_frac, gnss_status->sats, gnss_status->pdop, gnss_status->gnss_status);
}

/**
 * @brief Encode a gnss_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param gnss_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_gnss_status_encode_chan(uint32_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_gnss_status_t* gnss_status)
{
    return mavlink_msg_gnss_status_pack_chan(system_id, component_id, chan, msg, gnss_status->time_boot_ms, gnss_status->lon, gnss_status->lat, gnss_status->altitude, gnss_status->speed_N, gnss_status->speed_E, gnss_status->speed_G, gnss_status->utc_year, gnss_status->utc_month, gnss_status->utc_day, gnss_status->utc_hour, gnss_status->utc_minute, gnss_status->utc_second_frac, gnss_status->sats, gnss_status->pdop, gnss_status->gnss_status);
}

/**
 * @brief Encode a gnss_status struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param gnss_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_gnss_status_encode_status(uint32_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_gnss_status_t* gnss_status)
{
    return mavlink_msg_gnss_status_pack_status(system_id, component_id, _status, msg,  gnss_status->time_boot_ms, gnss_status->lon, gnss_status->lat, gnss_status->altitude, gnss_status->speed_N, gnss_status->speed_E, gnss_status->speed_G, gnss_status->utc_year, gnss_status->utc_month, gnss_status->utc_day, gnss_status->utc_hour, gnss_status->utc_minute, gnss_status->utc_second_frac, gnss_status->sats, gnss_status->pdop, gnss_status->gnss_status);
}

/**
 * @brief Send a gnss_status message
 * @param chan MAVLink channel to send the message
 *
 * @param time_boot_ms [ms] 系统时标
 * @param lon [deg] 经度，LSB 180/(2^31-1)
 * @param lat [deg] 纬度，LSB 90/(2^31-1)
 * @param altitude [m] 高度，LSB 0.1，零偏 -500
 * @param speed_N [m/s] 北向速度，LSB 100/(2^15-1)
 * @param speed_E [m/s] 东向速度，LSB 100/(2^15-1)
 * @param speed_G [m/s] 地向速度，LSB 100/(2^15-1)
 * @param utc_year  UTC 年
 * @param utc_month  UTC 月 [1,12]
 * @param utc_day  UTC 日 [1,31]
 * @param utc_hour  UTC 时 [0,23]
 * @param utc_minute  UTC 分 [0,59]
 * @param utc_second_frac  UTC 秒的小数部分 [0,1]，LSB 1/(2^32-1)
 * @param sats  卫星数 [0,64]
 * @param pdop  PDOP，LSB 0.1
 * @param gnss_status  状态字：bit0..3 fix_type，bit4 位置有效，bit5 速度有效
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_gnss_status_send(mavlink_channel_t chan, uint32_t time_boot_ms, int32_t lon, int32_t lat, uint16_t altitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, uint16_t utc_year, uint8_t utc_month, uint8_t utc_day, uint8_t utc_hour, uint8_t utc_minute, uint32_t utc_second_frac, uint8_t sats, uint8_t pdop, uint8_t gnss_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GNSS_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_int32_t(buf, 4, lon);
    _mav_put_int32_t(buf, 8, lat);
    _mav_put_uint32_t(buf, 12, utc_second_frac);
    _mav_put_uint16_t(buf, 16, altitude);
    _mav_put_int16_t(buf, 18, speed_N);
    _mav_put_int16_t(buf, 20, speed_E);
    _mav_put_int16_t(buf, 22, speed_G);
    _mav_put_uint16_t(buf, 24, utc_year);
    _mav_put_uint8_t(buf, 26, utc_month);
    _mav_put_uint8_t(buf, 27, utc_day);
    _mav_put_uint8_t(buf, 28, utc_hour);
    _mav_put_uint8_t(buf, 29, utc_minute);
    _mav_put_uint8_t(buf, 30, sats);
    _mav_put_uint8_t(buf, 31, pdop);
    _mav_put_uint8_t(buf, 32, gnss_status);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GNSS_STATUS, buf, MAVLINK_MSG_ID_GNSS_STATUS_MIN_LEN, MAVLINK_MSG_ID_GNSS_STATUS_LEN, MAVLINK_MSG_ID_GNSS_STATUS_CRC);
#else
    mavlink_gnss_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.lon = lon;
    packet.lat = lat;
    packet.utc_second_frac = utc_second_frac;
    packet.altitude = altitude;
    packet.speed_N = speed_N;
    packet.speed_E = speed_E;
    packet.speed_G = speed_G;
    packet.utc_year = utc_year;
    packet.utc_month = utc_month;
    packet.utc_day = utc_day;
    packet.utc_hour = utc_hour;
    packet.utc_minute = utc_minute;
    packet.sats = sats;
    packet.pdop = pdop;
    packet.gnss_status = gnss_status;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GNSS_STATUS, (const char *)&packet, MAVLINK_MSG_ID_GNSS_STATUS_MIN_LEN, MAVLINK_MSG_ID_GNSS_STATUS_LEN, MAVLINK_MSG_ID_GNSS_STATUS_CRC);
#endif
}

/**
 * @brief Send a gnss_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_gnss_status_send_struct(mavlink_channel_t chan, const mavlink_gnss_status_t* gnss_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_gnss_status_send(chan, gnss_status->time_boot_ms, gnss_status->lon, gnss_status->lat, gnss_status->altitude, gnss_status->speed_N, gnss_status->speed_E, gnss_status->speed_G, gnss_status->utc_year, gnss_status->utc_month, gnss_status->utc_day, gnss_status->utc_hour, gnss_status->utc_minute, gnss_status->utc_second_frac, gnss_status->sats, gnss_status->pdop, gnss_status->gnss_status);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GNSS_STATUS, (const char *)gnss_status, MAVLINK_MSG_ID_GNSS_STATUS_MIN_LEN, MAVLINK_MSG_ID_GNSS_STATUS_LEN, MAVLINK_MSG_ID_GNSS_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_GNSS_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_gnss_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t time_boot_ms, int32_t lon, int32_t lat, uint16_t altitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, uint16_t utc_year, uint8_t utc_month, uint8_t utc_day, uint8_t utc_hour, uint8_t utc_minute, uint32_t utc_second_frac, uint8_t sats, uint8_t pdop, uint8_t gnss_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_int32_t(buf, 4, lon);
    _mav_put_int32_t(buf, 8, lat);
    _mav_put_uint32_t(buf, 12, utc_second_frac);
    _mav_put_uint16_t(buf, 16, altitude);
    _mav_put_int16_t(buf, 18, speed_N);
    _mav_put_int16_t(buf, 20, speed_E);
    _mav_put_int16_t(buf, 22, speed_G);
    _mav_put_uint16_t(buf, 24, utc_year);
    _mav_put_uint8_t(buf, 26, utc_month);
    _mav_put_uint8_t(buf, 27, utc_day);
    _mav_put_uint8_t(buf, 28, utc_hour);
    _mav_put_uint8_t(buf, 29, utc_minute);
    _mav_put_uint8_t(buf, 30, sats);
    _mav_put_uint8_t(buf, 31, pdop);
    _mav_put_uint8_t(buf, 32, gnss_status);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GNSS_STATUS, buf, MAVLINK_MSG_ID_GNSS_STATUS_MIN_LEN, MAVLINK_MSG_ID_GNSS_STATUS_LEN, MAVLINK_MSG_ID_GNSS_STATUS_CRC);
#else
    mavlink_gnss_status_t *packet = (mavlink_gnss_status_t *)msgbuf;
    packet->time_boot_ms = time_boot_ms;
    packet->lon = lon;
    packet->lat = lat;
    packet->utc_second_frac = utc_second_frac;
    packet->altitude = altitude;
    packet->speed_N = speed_N;
    packet->speed_E = speed_E;
    packet->speed_G = speed_G;
    packet->utc_year = utc_year;
    packet->utc_month = utc_month;
    packet->utc_day = utc_day;
    packet->utc_hour = utc_hour;
    packet->utc_minute = utc_minute;
    packet->sats = sats;
    packet->pdop = pdop;
    packet->gnss_status = gnss_status;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GNSS_STATUS, (const char *)packet, MAVLINK_MSG_ID_GNSS_STATUS_MIN_LEN, MAVLINK_MSG_ID_GNSS_STATUS_LEN, MAVLINK_MSG_ID_GNSS_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE GNSS_STATUS UNPACKING


/**
 * @brief Get field time_boot_ms from gnss_status message
 *
 * @return [ms] 系统时标
 */
static inline uint32_t mavlink_msg_gnss_status_get_time_boot_ms(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field lon from gnss_status message
 *
 * @return [deg] 经度，LSB 180/(2^31-1)
 */
static inline int32_t mavlink_msg_gnss_status_get_lon(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  4);
}

/**
 * @brief Get field lat from gnss_status message
 *
 * @return [deg] 纬度，LSB 90/(2^31-1)
 */
static inline int32_t mavlink_msg_gnss_status_get_lat(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  8);
}

/**
 * @brief Get field altitude from gnss_status message
 *
 * @return [m] 高度，LSB 0.1，零偏 -500
 */
static inline uint16_t mavlink_msg_gnss_status_get_altitude(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  16);
}

/**
 * @brief Get field speed_N from gnss_status message
 *
 * @return [m/s] 北向速度，LSB 100/(2^15-1)
 */
static inline int16_t mavlink_msg_gnss_status_get_speed_N(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  18);
}

/**
 * @brief Get field speed_E from gnss_status message
 *
 * @return [m/s] 东向速度，LSB 100/(2^15-1)
 */
static inline int16_t mavlink_msg_gnss_status_get_speed_E(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  20);
}

/**
 * @brief Get field speed_G from gnss_status message
 *
 * @return [m/s] 地向速度，LSB 100/(2^15-1)
 */
static inline int16_t mavlink_msg_gnss_status_get_speed_G(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  22);
}

/**
 * @brief Get field utc_year from gnss_status message
 *
 * @return  UTC 年
 */
static inline uint16_t mavlink_msg_gnss_status_get_utc_year(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  24);
}

/**
 * @brief Get field utc_month from gnss_status message
 *
 * @return  UTC 月 [1,12]
 */
static inline uint8_t mavlink_msg_gnss_status_get_utc_month(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  26);
}

/**
 * @brief Get field utc_day from gnss_status message
 *
 * @return  UTC 日 [1,31]
 */
static inline uint8_t mavlink_msg_gnss_status_get_utc_day(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  27);
}

/**
 * @brief Get field utc_hour from gnss_status message
 *
 * @return  UTC 时 [0,23]
 */
static inline uint8_t mavlink_msg_gnss_status_get_utc_hour(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  28);
}

/**
 * @brief Get field utc_minute from gnss_status message
 *
 * @return  UTC 分 [0,59]
 */
static inline uint8_t mavlink_msg_gnss_status_get_utc_minute(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  29);
}

/**
 * @brief Get field utc_second_frac from gnss_status message
 *
 * @return  UTC 秒的小数部分 [0,1]，LSB 1/(2^32-1)
 */
static inline uint32_t mavlink_msg_gnss_status_get_utc_second_frac(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  12);
}

/**
 * @brief Get field sats from gnss_status message
 *
 * @return  卫星数 [0,64]
 */
static inline uint8_t mavlink_msg_gnss_status_get_sats(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  30);
}

/**
 * @brief Get field pdop from gnss_status message
 *
 * @return  PDOP，LSB 0.1
 */
static inline uint8_t mavlink_msg_gnss_status_get_pdop(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  31);
}

/**
 * @brief Get field gnss_status from gnss_status message
 *
 * @return  状态字：bit0..3 fix_type，bit4 位置有效，bit5 速度有效
 */
static inline uint8_t mavlink_msg_gnss_status_get_gnss_status(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  32);
}

/**
 * @brief Decode a gnss_status message into a struct
 *
 * @param msg The message to decode
 * @param gnss_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_gnss_status_decode(const mavlink_message_t* msg, mavlink_gnss_status_t* gnss_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    gnss_status->time_boot_ms = mavlink_msg_gnss_status_get_time_boot_ms(msg);
    gnss_status->lon = mavlink_msg_gnss_status_get_lon(msg);
    gnss_status->lat = mavlink_msg_gnss_status_get_lat(msg);
    gnss_status->utc_second_frac = mavlink_msg_gnss_status_get_utc_second_frac(msg);
    gnss_status->altitude = mavlink_msg_gnss_status_get_altitude(msg);
    gnss_status->speed_N = mavlink_msg_gnss_status_get_speed_N(msg);
    gnss_status->speed_E = mavlink_msg_gnss_status_get_speed_E(msg);
    gnss_status->speed_G = mavlink_msg_gnss_status_get_speed_G(msg);
    gnss_status->utc_year = mavlink_msg_gnss_status_get_utc_year(msg);
    gnss_status->utc_month = mavlink_msg_gnss_status_get_utc_month(msg);
    gnss_status->utc_day = mavlink_msg_gnss_status_get_utc_day(msg);
    gnss_status->utc_hour = mavlink_msg_gnss_status_get_utc_hour(msg);
    gnss_status->utc_minute = mavlink_msg_gnss_status_get_utc_minute(msg);
    gnss_status->sats = mavlink_msg_gnss_status_get_sats(msg);
    gnss_status->pdop = mavlink_msg_gnss_status_get_pdop(msg);
    gnss_status->gnss_status = mavlink_msg_gnss_status_get_gnss_status(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_GNSS_STATUS_LEN? msg->len : MAVLINK_MSG_ID_GNSS_STATUS_LEN;
        memset(gnss_status, 0, MAVLINK_MSG_ID_GNSS_STATUS_LEN);
    memcpy(gnss_status, _MAV_PAYLOAD(msg), len);
#endif

}
