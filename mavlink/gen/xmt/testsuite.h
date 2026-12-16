/** @file
 *    @brief MAVLink comm protocol testsuite generated from xmt.xml
 *    @see https://mavlink.io/en/
 */
#pragma once
#ifndef XMT_TESTSUITE_H
#define XMT_TESTSUITE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MAVLINK_TEST_ALL
#define MAVLINK_TEST_ALL
static void mavlink_test_common(uint8_t, uint8_t, mavlink_message_t *last_msg);
static void mavlink_test_xmt(uint8_t, uint8_t, mavlink_message_t *last_msg);

static void mavlink_test_all(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
    mavlink_test_common(system_id, component_id, last_msg);
    mavlink_test_xmt(system_id, component_id, last_msg);
}
#endif

#include "../common/testsuite.h"


static void mavlink_test_fpv_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_FPV_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_fpv_status_t packet_in = {
        963497464,963497672,963497880,963498088,963498296,963498504,963498712,963498920,963499128,963499336,19315,19419,19523,19627,19731,19835,19939,20043,20147,20251,20355,20459,20563,20667,20771,20875,20979,21083,21187,21291,21395,21499,21603,21707
    };
    mavlink_fpv_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_boot_ms = packet_in.time_boot_ms;
        packet1.lon = packet_in.lon;
        packet1.lat = packet_in.lat;
        packet1.q1 = packet_in.q1;
        packet1.q2 = packet_in.q2;
        packet1.q3 = packet_in.q3;
        packet1.q4 = packet_in.q4;
        packet1.target_dis = packet_in.target_dis;
        packet1.sys_stat = packet_in.sys_stat;
        packet1.sys_data = packet_in.sys_data;
        packet1.altitude = packet_in.altitude;
        packet1.speed_N = packet_in.speed_N;
        packet1.speed_E = packet_in.speed_E;
        packet1.speed_G = packet_in.speed_G;
        packet1.roll = packet_in.roll;
        packet1.pitch = packet_in.pitch;
        packet1.yaw = packet_in.yaw;
        packet1.acc_X = packet_in.acc_X;
        packet1.acc_Y = packet_in.acc_Y;
        packet1.acc_Z = packet_in.acc_Z;
        packet1.angu_vel_X = packet_in.angu_vel_X;
        packet1.angu_vel_Y = packet_in.angu_vel_Y;
        packet1.angu_vel_Z = packet_in.angu_vel_Z;
        packet1.ctrl_rudder_1 = packet_in.ctrl_rudder_1;
        packet1.ctrl_rudder_2 = packet_in.ctrl_rudder_2;
        packet1.ctrl_rudder_3 = packet_in.ctrl_rudder_3;
        packet1.ctrl_rudder_4 = packet_in.ctrl_rudder_4;
        packet1.fdbk_rudder_1 = packet_in.fdbk_rudder_1;
        packet1.fdbk_rudder_2 = packet_in.fdbk_rudder_2;
        packet1.fdbk_rudder_3 = packet_in.fdbk_rudder_3;
        packet1.fdbk_rudder_4 = packet_in.fdbk_rudder_4;
        packet1.attack_angu = packet_in.attack_angu;
        packet1.side_slip_angu = packet_in.side_slip_angu;
        packet1.throttle = packet_in.throttle;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_FPV_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_FPV_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_fpv_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_fpv_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_fpv_status_pack(system_id, component_id, &msg , packet1.time_boot_ms , packet1.lon , packet1.lat , packet1.altitude , packet1.speed_N , packet1.speed_E , packet1.speed_G , packet1.roll , packet1.pitch , packet1.yaw , packet1.q1 , packet1.q2 , packet1.q3 , packet1.q4 , packet1.acc_X , packet1.acc_Y , packet1.acc_Z , packet1.angu_vel_X , packet1.angu_vel_Y , packet1.angu_vel_Z , packet1.ctrl_rudder_1 , packet1.ctrl_rudder_2 , packet1.ctrl_rudder_3 , packet1.ctrl_rudder_4 , packet1.fdbk_rudder_1 , packet1.fdbk_rudder_2 , packet1.fdbk_rudder_3 , packet1.fdbk_rudder_4 , packet1.attack_angu , packet1.side_slip_angu , packet1.throttle , packet1.target_dis , packet1.sys_stat , packet1.sys_data );
    mavlink_msg_fpv_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_fpv_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_boot_ms , packet1.lon , packet1.lat , packet1.altitude , packet1.speed_N , packet1.speed_E , packet1.speed_G , packet1.roll , packet1.pitch , packet1.yaw , packet1.q1 , packet1.q2 , packet1.q3 , packet1.q4 , packet1.acc_X , packet1.acc_Y , packet1.acc_Z , packet1.angu_vel_X , packet1.angu_vel_Y , packet1.angu_vel_Z , packet1.ctrl_rudder_1 , packet1.ctrl_rudder_2 , packet1.ctrl_rudder_3 , packet1.ctrl_rudder_4 , packet1.fdbk_rudder_1 , packet1.fdbk_rudder_2 , packet1.fdbk_rudder_3 , packet1.fdbk_rudder_4 , packet1.attack_angu , packet1.side_slip_angu , packet1.throttle , packet1.target_dis , packet1.sys_stat , packet1.sys_data );
    mavlink_msg_fpv_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_fpv_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_fpv_status_send(MAVLINK_COMM_1 , packet1.time_boot_ms , packet1.lon , packet1.lat , packet1.altitude , packet1.speed_N , packet1.speed_E , packet1.speed_G , packet1.roll , packet1.pitch , packet1.yaw , packet1.q1 , packet1.q2 , packet1.q3 , packet1.q4 , packet1.acc_X , packet1.acc_Y , packet1.acc_Z , packet1.angu_vel_X , packet1.angu_vel_Y , packet1.angu_vel_Z , packet1.ctrl_rudder_1 , packet1.ctrl_rudder_2 , packet1.ctrl_rudder_3 , packet1.ctrl_rudder_4 , packet1.fdbk_rudder_1 , packet1.fdbk_rudder_2 , packet1.fdbk_rudder_3 , packet1.fdbk_rudder_4 , packet1.attack_angu , packet1.side_slip_angu , packet1.throttle , packet1.target_dis , packet1.sys_stat , packet1.sys_data );
    mavlink_msg_fpv_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("FPV_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_FPV_STATUS) != NULL);
#endif
}

static void mavlink_test_task_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_TASK_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_task_status_t packet_in = {
        963497464,963497672,963497880,17859,175,242
    };
    mavlink_task_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_boot_ms = packet_in.time_boot_ms;
        packet1.lat = packet_in.lat;
        packet1.lon = packet_in.lon;
        packet1.atitude = packet_in.atitude;
        packet1.sin_Y_mode = packet_in.sin_Y_mode;
        packet1.trigger_c = packet_in.trigger_c;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_TASK_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_TASK_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_task_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_task_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_task_status_pack(system_id, component_id, &msg , packet1.time_boot_ms , packet1.lat , packet1.lon , packet1.atitude , packet1.sin_Y_mode , packet1.trigger_c );
    mavlink_msg_task_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_task_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_boot_ms , packet1.lat , packet1.lon , packet1.atitude , packet1.sin_Y_mode , packet1.trigger_c );
    mavlink_msg_task_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_task_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_task_status_send(MAVLINK_COMM_1 , packet1.time_boot_ms , packet1.lat , packet1.lon , packet1.atitude , packet1.sin_Y_mode , packet1.trigger_c );
    mavlink_msg_task_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("TASK_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_TASK_STATUS) != NULL);
#endif
}

static void mavlink_test_task_status_ack(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_TASK_STATUS_ACK >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_task_status_ack_t packet_in = {
        963497464,963497672,963497880,17859,175,242,53
    };
    mavlink_task_status_ack_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_boot_ms = packet_in.time_boot_ms;
        packet1.lat = packet_in.lat;
        packet1.lon = packet_in.lon;
        packet1.atitude = packet_in.atitude;
        packet1.sin_Y_mode = packet_in.sin_Y_mode;
        packet1.trigger_c = packet_in.trigger_c;
        packet1.result = packet_in.result;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_TASK_STATUS_ACK_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_TASK_STATUS_ACK_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_task_status_ack_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_task_status_ack_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_task_status_ack_pack(system_id, component_id, &msg , packet1.time_boot_ms , packet1.lat , packet1.lon , packet1.atitude , packet1.sin_Y_mode , packet1.trigger_c , packet1.result );
    mavlink_msg_task_status_ack_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_task_status_ack_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_boot_ms , packet1.lat , packet1.lon , packet1.atitude , packet1.sin_Y_mode , packet1.trigger_c , packet1.result );
    mavlink_msg_task_status_ack_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_task_status_ack_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_task_status_ack_send(MAVLINK_COMM_1 , packet1.time_boot_ms , packet1.lat , packet1.lon , packet1.atitude , packet1.sin_Y_mode , packet1.trigger_c , packet1.result );
    mavlink_msg_task_status_ack_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("TASK_STATUS_ACK") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_TASK_STATUS_ACK) != NULL);
#endif
}

static void mavlink_test_xmt_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_XMT_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_xmt_status_t packet_in = {
        963497464,963497672,963497880,963498088,963498296,963498504,963498712,963498920,963499128,963499336,19315,19419,19523,19627,19731,19835,19939,20043,20147,20251,20355,20459,20563,20667,20771,20875,20979,21083,21187,21291,21395,21499,21603,21707
    };
    mavlink_xmt_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_boot_ms = packet_in.time_boot_ms;
        packet1.lon = packet_in.lon;
        packet1.lat = packet_in.lat;
        packet1.q1 = packet_in.q1;
        packet1.q2 = packet_in.q2;
        packet1.q3 = packet_in.q3;
        packet1.q4 = packet_in.q4;
        packet1.target_dis = packet_in.target_dis;
        packet1.sys_stat = packet_in.sys_stat;
        packet1.sys_data = packet_in.sys_data;
        packet1.altitude = packet_in.altitude;
        packet1.speed_N = packet_in.speed_N;
        packet1.speed_E = packet_in.speed_E;
        packet1.speed_G = packet_in.speed_G;
        packet1.roll = packet_in.roll;
        packet1.pitch = packet_in.pitch;
        packet1.yaw = packet_in.yaw;
        packet1.acc_X = packet_in.acc_X;
        packet1.acc_Y = packet_in.acc_Y;
        packet1.acc_Z = packet_in.acc_Z;
        packet1.angu_vel_X = packet_in.angu_vel_X;
        packet1.angu_vel_Y = packet_in.angu_vel_Y;
        packet1.angu_vel_Z = packet_in.angu_vel_Z;
        packet1.ctrl_rudder_1 = packet_in.ctrl_rudder_1;
        packet1.ctrl_rudder_2 = packet_in.ctrl_rudder_2;
        packet1.ctrl_rudder_3 = packet_in.ctrl_rudder_3;
        packet1.ctrl_rudder_4 = packet_in.ctrl_rudder_4;
        packet1.fdbk_rudder_1 = packet_in.fdbk_rudder_1;
        packet1.fdbk_rudder_2 = packet_in.fdbk_rudder_2;
        packet1.fdbk_rudder_3 = packet_in.fdbk_rudder_3;
        packet1.fdbk_rudder_4 = packet_in.fdbk_rudder_4;
        packet1.attack_angu = packet_in.attack_angu;
        packet1.side_slip_angu = packet_in.side_slip_angu;
        packet1.throttle = packet_in.throttle;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_XMT_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_XMT_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_xmt_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_xmt_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_xmt_status_pack(system_id, component_id, &msg , packet1.time_boot_ms , packet1.lon , packet1.lat , packet1.altitude , packet1.speed_N , packet1.speed_E , packet1.speed_G , packet1.roll , packet1.pitch , packet1.yaw , packet1.q1 , packet1.q2 , packet1.q3 , packet1.q4 , packet1.acc_X , packet1.acc_Y , packet1.acc_Z , packet1.angu_vel_X , packet1.angu_vel_Y , packet1.angu_vel_Z , packet1.ctrl_rudder_1 , packet1.ctrl_rudder_2 , packet1.ctrl_rudder_3 , packet1.ctrl_rudder_4 , packet1.fdbk_rudder_1 , packet1.fdbk_rudder_2 , packet1.fdbk_rudder_3 , packet1.fdbk_rudder_4 , packet1.attack_angu , packet1.side_slip_angu , packet1.throttle , packet1.target_dis , packet1.sys_stat , packet1.sys_data );
    mavlink_msg_xmt_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_xmt_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_boot_ms , packet1.lon , packet1.lat , packet1.altitude , packet1.speed_N , packet1.speed_E , packet1.speed_G , packet1.roll , packet1.pitch , packet1.yaw , packet1.q1 , packet1.q2 , packet1.q3 , packet1.q4 , packet1.acc_X , packet1.acc_Y , packet1.acc_Z , packet1.angu_vel_X , packet1.angu_vel_Y , packet1.angu_vel_Z , packet1.ctrl_rudder_1 , packet1.ctrl_rudder_2 , packet1.ctrl_rudder_3 , packet1.ctrl_rudder_4 , packet1.fdbk_rudder_1 , packet1.fdbk_rudder_2 , packet1.fdbk_rudder_3 , packet1.fdbk_rudder_4 , packet1.attack_angu , packet1.side_slip_angu , packet1.throttle , packet1.target_dis , packet1.sys_stat , packet1.sys_data );
    mavlink_msg_xmt_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_xmt_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_xmt_status_send(MAVLINK_COMM_1 , packet1.time_boot_ms , packet1.lon , packet1.lat , packet1.altitude , packet1.speed_N , packet1.speed_E , packet1.speed_G , packet1.roll , packet1.pitch , packet1.yaw , packet1.q1 , packet1.q2 , packet1.q3 , packet1.q4 , packet1.acc_X , packet1.acc_Y , packet1.acc_Z , packet1.angu_vel_X , packet1.angu_vel_Y , packet1.angu_vel_Z , packet1.ctrl_rudder_1 , packet1.ctrl_rudder_2 , packet1.ctrl_rudder_3 , packet1.ctrl_rudder_4 , packet1.fdbk_rudder_1 , packet1.fdbk_rudder_2 , packet1.fdbk_rudder_3 , packet1.fdbk_rudder_4 , packet1.attack_angu , packet1.side_slip_angu , packet1.throttle , packet1.target_dis , packet1.sys_stat , packet1.sys_data );
    mavlink_msg_xmt_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("XMT_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_XMT_STATUS) != NULL);
#endif
}

static void mavlink_test_optic_integrfd02(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_OPTIC_INTEGRFD02 >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_optic_integrfd02_t packet_in = {
        93372036854775807LL,73.0,101.0,129.0,157.0,185.0,213.0,963499128,963499336,297.0,19523,19627,19731,19835,19939,20043,20147,20251,20355,20459,20563,20667,209,20,87,154,221
    };
    mavlink_optic_integrfd02_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.utc_us = packet_in.utc_us;
        packet1.ang_vel_x = packet_in.ang_vel_x;
        packet1.ang_vel_y = packet_in.ang_vel_y;
        packet1.ang_vel_z = packet_in.ang_vel_z;
        packet1.ang_acc_x = packet_in.ang_acc_x;
        packet1.ang_acc_y = packet_in.ang_acc_y;
        packet1.ang_acc_z = packet_in.ang_acc_z;
        packet1.latitude = packet_in.latitude;
        packet1.longitude = packet_in.longitude;
        packet1.atitude = packet_in.atitude;
        packet1.speed_N = packet_in.speed_N;
        packet1.speed_E = packet_in.speed_E;
        packet1.speed_G = packet_in.speed_G;
        packet1.roll = packet_in.roll;
        packet1.pitch = packet_in.pitch;
        packet1.yaw = packet_in.yaw;
        packet1.roll_iner = packet_in.roll_iner;
        packet1.pitch_iner = packet_in.pitch_iner;
        packet1.yaw_iner = packet_in.yaw_iner;
        packet1.roll_attitude = packet_in.roll_attitude;
        packet1.pitch_attitude = packet_in.pitch_attitude;
        packet1.yaw_attitude = packet_in.yaw_attitude;
        packet1.work_status = packet_in.work_status;
        packet1.nav_deceived_f = packet_in.nav_deceived_f;
        packet1.sensor_flag = packet_in.sensor_flag;
        packet1.seq = packet_in.seq;
        packet1.correct_flag = packet_in.correct_flag;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_OPTIC_INTEGRFD02_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_OPTIC_INTEGRFD02_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_optic_integrfd02_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_optic_integrfd02_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_optic_integrfd02_pack(system_id, component_id, &msg , packet1.work_status , packet1.ang_vel_x , packet1.ang_vel_y , packet1.ang_vel_z , packet1.ang_acc_x , packet1.ang_acc_y , packet1.ang_acc_z , packet1.latitude , packet1.longitude , packet1.atitude , packet1.speed_N , packet1.speed_E , packet1.speed_G , packet1.roll , packet1.pitch , packet1.yaw , packet1.roll_iner , packet1.pitch_iner , packet1.yaw_iner , packet1.roll_attitude , packet1.pitch_attitude , packet1.yaw_attitude , packet1.nav_deceived_f , packet1.sensor_flag , packet1.seq , packet1.correct_flag , packet1.utc_us );
    mavlink_msg_optic_integrfd02_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_optic_integrfd02_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.work_status , packet1.ang_vel_x , packet1.ang_vel_y , packet1.ang_vel_z , packet1.ang_acc_x , packet1.ang_acc_y , packet1.ang_acc_z , packet1.latitude , packet1.longitude , packet1.atitude , packet1.speed_N , packet1.speed_E , packet1.speed_G , packet1.roll , packet1.pitch , packet1.yaw , packet1.roll_iner , packet1.pitch_iner , packet1.yaw_iner , packet1.roll_attitude , packet1.pitch_attitude , packet1.yaw_attitude , packet1.nav_deceived_f , packet1.sensor_flag , packet1.seq , packet1.correct_flag , packet1.utc_us );
    mavlink_msg_optic_integrfd02_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_optic_integrfd02_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_optic_integrfd02_send(MAVLINK_COMM_1 , packet1.work_status , packet1.ang_vel_x , packet1.ang_vel_y , packet1.ang_vel_z , packet1.ang_acc_x , packet1.ang_acc_y , packet1.ang_acc_z , packet1.latitude , packet1.longitude , packet1.atitude , packet1.speed_N , packet1.speed_E , packet1.speed_G , packet1.roll , packet1.pitch , packet1.yaw , packet1.roll_iner , packet1.pitch_iner , packet1.yaw_iner , packet1.roll_attitude , packet1.pitch_attitude , packet1.yaw_attitude , packet1.nav_deceived_f , packet1.sensor_flag , packet1.seq , packet1.correct_flag , packet1.utc_us );
    mavlink_msg_optic_integrfd02_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("OPTIC_INTEGRFD02") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_OPTIC_INTEGRFD02) != NULL);
#endif
}

static void mavlink_test_gnss_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_GNSS_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_gnss_status_t packet_in = {
        963497464,963497672,963497880,963498088,18067,18171,18275,18379,18483,211,22,89,156,223,34,101
    };
    mavlink_gnss_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_boot_ms = packet_in.time_boot_ms;
        packet1.lon = packet_in.lon;
        packet1.lat = packet_in.lat;
        packet1.utc_second_frac = packet_in.utc_second_frac;
        packet1.altitude = packet_in.altitude;
        packet1.speed_N = packet_in.speed_N;
        packet1.speed_E = packet_in.speed_E;
        packet1.speed_G = packet_in.speed_G;
        packet1.utc_year = packet_in.utc_year;
        packet1.utc_month = packet_in.utc_month;
        packet1.utc_day = packet_in.utc_day;
        packet1.utc_hour = packet_in.utc_hour;
        packet1.utc_minute = packet_in.utc_minute;
        packet1.sats = packet_in.sats;
        packet1.pdop = packet_in.pdop;
        packet1.gnss_status = packet_in.gnss_status;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_GNSS_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_GNSS_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_gnss_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_gnss_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_gnss_status_pack(system_id, component_id, &msg , packet1.time_boot_ms , packet1.lon , packet1.lat , packet1.altitude , packet1.speed_N , packet1.speed_E , packet1.speed_G , packet1.utc_year , packet1.utc_month , packet1.utc_day , packet1.utc_hour , packet1.utc_minute , packet1.utc_second_frac , packet1.sats , packet1.pdop , packet1.gnss_status );
    mavlink_msg_gnss_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_gnss_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_boot_ms , packet1.lon , packet1.lat , packet1.altitude , packet1.speed_N , packet1.speed_E , packet1.speed_G , packet1.utc_year , packet1.utc_month , packet1.utc_day , packet1.utc_hour , packet1.utc_minute , packet1.utc_second_frac , packet1.sats , packet1.pdop , packet1.gnss_status );
    mavlink_msg_gnss_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_gnss_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_gnss_status_send(MAVLINK_COMM_1 , packet1.time_boot_ms , packet1.lon , packet1.lat , packet1.altitude , packet1.speed_N , packet1.speed_E , packet1.speed_G , packet1.utc_year , packet1.utc_month , packet1.utc_day , packet1.utc_hour , packet1.utc_minute , packet1.utc_second_frac , packet1.sats , packet1.pdop , packet1.gnss_status );
    mavlink_msg_gnss_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("GNSS_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_GNSS_STATUS) != NULL);
#endif
}

static void mavlink_test_xmt(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
    mavlink_test_fpv_status(system_id, component_id, last_msg);
    mavlink_test_task_status(system_id, component_id, last_msg);
    mavlink_test_task_status_ack(system_id, component_id, last_msg);
    mavlink_test_xmt_status(system_id, component_id, last_msg);
    mavlink_test_optic_integrfd02(system_id, component_id, last_msg);
    mavlink_test_gnss_status(system_id, component_id, last_msg);
}

#ifdef __cplusplus
}
#endif // __cplusplus
#endif // XMT_TESTSUITE_H
