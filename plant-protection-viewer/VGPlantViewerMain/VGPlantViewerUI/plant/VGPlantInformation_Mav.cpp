#include "VGPlantInformation.h"
#include <QtCore/private/qnumeric_p.h>

#include "VGApplication.h"
#include "VGPlantManager.h"
#include "VGNetManager.h"
#include "VGMissionPlan.h"
#include "VGVehicleMission.h"
#include "VGGlobalFun.h"
#include "VGCoordinate.h"
#include "VGLandPolyline.h"
#include "VGMavLinkCode.h"
#include "VGLandPolygon.h"
#include "ParametersMgr.h"
#include "VGSupportPolyline.h"
#include "ParamtersModel.h"
#include "px4_custom_mode.h"
#include "PlantStat.h"
#include "MissionItem.h"
#include "mavlink.h"
void VGPlantInformation::prcsMavlink(const mavlink_message_t &msg, bool bFinish)
{
    switch (msg.msgid)
    {
    case MAVLINK_MSG_ID_HEARTBEAT:
        _prcsHeatbeat(msg); return;
    case MAVLINK_MSG_ID_ATTITUDE:
        _prcsAttitude(msg); break;
    case MAVLINK_MSG_ID_MISSION_COUNT:
        if (_prcsMissionCount(msg))return; break;
    case MAVLINK_MSG_ID_MISSION_ITEM_INT:
    case MAVLINK_MSG_ID_MISSION_ITEM:
        if (_prcsMissionItem(msg, bFinish))return; break;
    case MAVLINK_MSG_ID_HOME_POSITION:
        _prcsHome(msg); return;
    case MAVLINK_MSG_ID_SYS_STATUS:
        _prcsSysStatus(msg); return;
    case MAVLINK_MSG_ID_BATTERY_STATUS:
        _prcsBattaryStatus(msg); return;
    case MAVLINK_MSG_ID_FPV_STATUS:
        _prcsFPV_STATUS(msg); return;
    case MAVLINK_MSG_ID_XMT_STATUS:
        _prcsXMT_STATUS(msg); return;
    case MAVLINK_MSG_ID_PARAM_ERROR:
        _prcsParamError(msg); break;
    case MAVLINK_MSG_ID_GNSS_STATUS:
        _prcsGnssStat(msg); return;
    default:
        break;
    }
    if (m_directLink)
        m_directLink->_mavlinkMessageReceived(msg);
}

void VGPlantInformation::_prcsHeatbeat(const mavlink_message_t &msg)
{
    mavlink_heartbeat_t heartbeat;
    mavlink_msg_heartbeat_decode(&msg, &heartbeat);
    if (heartbeat.base_mode != m_baseMode || heartbeat.custom_mode != m_custMode)
    {
        m_baseMode = heartbeat.base_mode;
        if (m_custMode != heartbeat.custom_mode)
        {
            m_custMode = heartbeat.custom_mode;
            ChangeFlightMode(VGMavLinkCode::GetFlightModeName(m_custMode));
        }
        if (m_directLink)
            m_directLink->m_bArm = MAV_STATE_ACTIVE == (MAV_STATE_ACTIVE & heartbeat.system_status);
    }
    SetSysStatus(heartbeat.system_status);
}

void VGPlantInformation::_prcsSysStatus(const mavlink_message_t &msg)
{
    mavlink_sys_status_t sysStatus;
    mavlink_msg_sys_status_decode(&msg, &sysStatus);

    if (m_moreStat)
    {
        m_moreStat->SetPowerPercent(sysStatus.battery_remaining);
        m_moreStat->SetVoltage(sysStatus.voltage_battery);
    }
    if (sysStatus.errors_count1 <= 16)
        SetVoltErr(sysStatus.errors_count1);
}

void VGPlantInformation::_prcsBattaryStatus(const mavlink_message_t &msg)
{
    mavlink_battery_status_t bat_status;
    mavlink_msg_battery_status_decode(&msg, &bat_status);
    if (m_moreStat)
        m_moreStat->SetPowerPercent(bat_status.battery_remaining);
}

void VGPlantInformation::_prcsParamError(const mavlink_message_t &msg)
{
    mavlink_param_error_t errs;
    mavlink_msg_param_error_decode(&msg, &errs);
    auto id = QString::fromUtf8(QByteArray(errs.param_id, MAVLINK_MSG_PARAM_VALUE_FIELD_PARAM_ID_LEN));
    if (m_directLink)
        m_directLink->removeParamQue(id);
    _removeParamOp(id);
}

void VGPlantInformation::_prcsAttitude(const mavlink_message_t &msg)
{
    mavlink_attitude_t attitude;
    mavlink_msg_attitude_decode(&msg, &attitude);
    double activeCompass = attitude.yaw;
    double activeRoll;
    double activePitch;

    if (qt_is_inf(attitude.roll))
        activeRoll = 0;
    else
        activeRoll = attitude.roll * (180.0 / M_PI);

    if (qt_is_inf(attitude.pitch))
        activePitch = 0;
    else
        activePitch = attitude.pitch * (180.0 / M_PI);

    if (qt_is_inf(attitude.yaw))
    {
        activeCompass = 0;
    }
    else
    {
        activeCompass = attitude.yaw * (180.0 / M_PI);
        if (activeCompass > 180)
            activeCompass -= 360;
    }
    if (m_moreStat)
    {
        m_moreStat->SetCompassAngle(activeCompass);
        m_moreStat->SetRollAngle(activeRoll);
        m_moreStat->SetPitchAngle(activePitch);
    }
}

void VGPlantInformation::_prcsXMT_STATUS(const mavlink_message_t &msg)
{
    mavlink_xmt_status_t st;
    mavlink_msg_xmt_status_decode(&msg, &st);
    auto lat = st.lat *  90.0 / 0x7fffffff;
    auto lon = st.lon *  180.0 / 0x7fffffff;
    auto spN = st.speed_N * 100.0 / (0xffff);
    auto spE = st.speed_E * 100.0 / (0xffff);
    auto ms = QDateTime::currentMSecsSinceEpoch();
    if (ms - m_tmPrcsXmt > 80)
    {
        m_tmPrcsXmt = ms;
        _setCoordinate(QGeoCoordinate(lat, lon));
        SetAltitude(st.altitude*.1 - 500.0);
        if (m_moreStat)
        {
            m_moreStat->SetSpeedHor(sqrt(spN*spN + spE*spE));
            m_moreStat->SetSpeedVert(st.speed_G * 100.0 / (0x7fff));
            m_moreStat->SetCompassAngle(st.yaw *  180.0 / 0x7fff);
            m_moreStat->SetPitchAngle(st.pitch *  90.0 / 0x7fff);
            m_moreStat->SetRollAngle(st.roll *  180.0 / 0x7fff);
            m_moreStat->SetXmtStatus(st.sys_stat);
        }
    }
}

void VGPlantInformation::_prcsFPV_STATUS(const mavlink_message_t &msg)
{
    mavlink_fpv_status_t st;
    mavlink_msg_fpv_status_decode(&msg, &st);
    auto lat = st.lat *  90.0 / 0x7fffffff;
    auto lon = st.lon *  180.0 / 0x7fffffff;
    auto spN = st.speed_N * 100.0 / (0x7fff);
    auto spE = st.speed_E * 100.0 / (0x7fff);
    auto ms = QDateTime::currentMSecsSinceEpoch();
    if (ms - m_tmPrcsXmt > 80)
    {
        m_tmPrcsXmt = ms;
        _setCoordinate(QGeoCoordinate(lat, lon));
        SetAltitude(st.altitude*.1 - 500.0);
        if (m_moreStat)
        {
           m_moreStat->SetSpeedHor(sqrt(spN*spN + spE*spE));
           m_moreStat->SetSpeedVert(st.speed_G * 100.0 / (0x7fff));
           m_moreStat->SetCompassAngle(st.yaw *  180.0 / 0x7fff);
           m_moreStat->SetPitchAngle(st.pitch *  180.0 / 0x7fff);
           m_moreStat->SetRollAngle(st.roll *  180.0 / 0x7fff);
           m_moreStat->SetXmtStatus(st.sys_stat);
        }
    }
}

void VGPlantInformation::_prcsGnssStat(const mavlink_message_t &msg)
{
    if (m_moreStat)
    {
        mavlink_gnss_status_t gst;
        mavlink_msg_gnss_status_decode(&msg, &gst);
        m_moreStat->SetGnsStat(gst.lon, gst.lat, gst.altitude, gst.speed_N, gst.speed_E, gst.speed_G, gst.pdop, gst.gnss_status);
        m_moreStat->SetSatlateNumb(gst.sats);
    }
}

void VGPlantInformation::_prcsHome(const mavlink_message_t &msg)
{
    QGeoCoordinate c;
    if (VGMavLinkCode::DecodeHomePos(msg, c))
        _setHome(c, true);
}

bool VGPlantInformation::_prcsMissionCount(const mavlink_message_t &msg)
{
    mavlink_mission_count_t msCount;
    mavlink_msg_mission_count_decode(&msg, &msCount);
    m_missionCount = msCount.count;
    if (MAV_MISSION_TYPE_RALLY == msCount.mission_type)
    {
        if (!m_rtl)
        {
            m_rtl = new VGSupportPolyline(this);
            m_rtl->SetBorderColor(Qt::green);
        }
        m_rtl->Show(false);
        m_rtl->Clear();
        reqMissionFromNet(0);
        return true;
    }
    return false;
}

bool VGPlantInformation::_prcsMissionItem(const mavlink_message_t &msg, bool bFinish)
{
    MissionItem item;
    if (VGMavLinkCode::DecodeMissionItem(msg, item) && item.missionType()==MAV_MISSION_TYPE_RALLY)
    {
        QGeoCoordinate coor = item.coordinate();
        if (m_rtl->CountPoint() == item.sequenceNumber() && m_missionCount > 0)
        {
            m_rtl->AddPoint(coor);
            if (bFinish)
                reqMissionFromNet(m_rtl->CountPoint());
        }

        if (item.sequenceNumber() + 1 == m_missionCount)
            m_rtl->Show(GetSelected());
        return true;
    }
    return false;
}
