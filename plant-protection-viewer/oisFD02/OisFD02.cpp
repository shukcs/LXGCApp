#include "OisFD02.h"
#include <QDateTime>
#include <QEvent>
#include <time.h>
#include "LinkManager.h"
#include "LinkInterface.h"
#include "mavlink.h"
#include "VGApplication.h"
#include "VGPlantManager.h"
#include "VGLandManager.h"
#include "VGGetGpsLocation.h"

static int64_t timeStamp(int y, int m, int d, int h, int nM, int s, int ms)
{
    tm tmLac = { 0 };
    tmLac.tm_year = y+2000-1900;
    tmLac.tm_mon = m - 1;
    tmLac.tm_mday = d;
    tmLac.tm_hour = h;
    tmLac.tm_min = nM;
    tmLac.tm_sec = s;
    int64_t ret = mktime(&tmLac);
    return ret * 1000 + ms;
}

OisFD02::OisFD02(LinkManager* linkMgr):QObject(), m_linkMgr(linkMgr)
, m_idTimer(-1), m_nNoDataCont(5)
{
    if (linkMgr)
        connect(linkMgr, &LinkManager::oisFD02Protocol, this, &OisFD02::receiveProtocal);
}

bool OisFD02::IsConnect() const
{
    return m_nNoDataCont < 5;
}

void OisFD02::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_idTimer)
    {
        if (m_nNoDataCont < 5)
        {
            ++m_nNoDataCont;
            if (m_nNoDataCont > 4)
                emit connectChanged(false);
        }
    }
    else
    {
        QObject::timerEvent(e);
    }
}

void OisFD02::receiveProtocal(LinkInterface* link, const QByteArray &b)
{
    mavlink_optic_integrfd02_t msg = { 0 };
    msg.work_status = b[3];
    setWorkStat(msg.work_status);
    memcpy(&msg.ang_vel_x, b.data() + 4, sizeof(msg.ang_vel_x));
    memcpy(&msg.ang_vel_y, b.data() + 8, sizeof(msg.ang_vel_y));
    memcpy(&msg.ang_vel_z, b.data() + 12, sizeof(msg.ang_vel_z));
    memcpy(&msg.ang_acc_x, b.data() + 16, sizeof(msg.ang_acc_x));
    memcpy(&msg.ang_acc_y, b.data() + 20, sizeof(msg.ang_acc_y));
    memcpy(&msg.ang_acc_z, b.data() + 24, sizeof(msg.ang_acc_z));
    memcpy(&msg.longitude, b.data() + 28, sizeof(msg.longitude));
    memcpy(&msg.latitude, b.data() + 32, sizeof(msg.latitude));
    memcpy(&msg.atitude, b.data() + 36, sizeof(msg.atitude));

    memcpy(&msg.speed_N, b.data() + 40, sizeof(msg.speed_N));
    memcpy(&msg.speed_E, b.data() + 42, sizeof(msg.speed_E));
    memcpy(&msg.speed_G, b.data() + 44, sizeof(msg.speed_G));

    memcpy(&msg.roll, b.data() + 46, sizeof(msg.roll));
    memcpy(&msg.pitch, b.data() + 48, sizeof(msg.pitch));
    memcpy(&msg.yaw, b.data() + 50, sizeof(msg.yaw));
    memcpy(&msg.roll_iner, b.data() + 52, sizeof(msg.roll));
    memcpy(&msg.pitch_iner, b.data() + 54, sizeof(msg.pitch));
    memcpy(&msg.yaw_iner, b.data() + 56, sizeof(msg.yaw));
    memcpy(&msg.roll_attitude, b.data() + 58, sizeof(msg.roll));
    memcpy(&msg.pitch_attitude, b.data() + 60, sizeof(msg.pitch));
    memcpy(&msg.yaw_attitude, b.data() + 62, sizeof(msg.yaw));
    msg.nav_deceived_f = b[64];
    msg.work_status = b[65];
    msg.utc_us = timeStamp(b[66], b[67], b[68], b[69], b[70], b[71], 10*b[72])*1000;
    msg.seq = b[73];
    qvgApp->plantManager()->procssOisFD02(msg);
    if (msg.utc_us - m_tmLst < 100 * 1000)
        return;

    auto bC = IsConnect();
    m_nNoDataCont = 0;
    SetLatitude(msg.latitude / 1e7);
    SetLongitude(msg.latitude / 1e7);
    SetAltitude(msg.atitude);
    m_lon = msg.longitude / 1e7;
    m_alt = msg.atitude;
    if (auto gps = qvgApp->landManager()->GetGps())
        gps->PositionUpdate(m_lat, m_lon, m_alt, true);
    if (!bC)
    {
        if (m_idTimer <= 0)
            m_idTimer = startTimer(200);
        emit connectChanged(true);
    }
}

void OisFD02::setWorkStat(uint8_t ws)
{
    if (ws == m_workStat) return;
    if ((ws & 1) != (m_workStat & 1))
        emit stat1hanged();
    if ((ws & 6) != (m_workStat & 6))
        emit stat2hanged();
    if ((ws & 0x18) != (m_workStat & 0x18))
        emit stat3hanged();
    if ((ws & 0x20) != (m_workStat & 1))
        emit stat4hanged();
    if ((ws & 0xc0) != (m_workStat & 0xc0))
        emit stat5hanged();
}

QString OisFD02::GetStat1Tip() const
{
    return (m_workStat & 1) ? tr("Align") : tr("Navigation");/// Bit0, 0：对准 1：导航;
}

QString OisFD02::GetStat2Tip() const
{
    QString ret = tr("Alignment: ");  ///对准:  
    switch ((m_workStat >> 1) & 3) /// Bit1~2, 00：wait 01：粗对准 10：精对准 11：对准故障
    {
    case 0:
        return ret + tr("Wait");
    case 1:
        return ret + tr("Coarse alignment");
    case 2:
        return ret + tr("Precision alignment");
    case 3:
        return ret + tr("Alignment fault");
    }
    return QString();
}

QString OisFD02::GetStat3Tip() const
{
    QString ret = tr("Inertial navigation information: ");  ///惯导信息: 
    switch ((m_workStat >> 3) & 3) /// Bit3~4, 00: 纯惯性导航信息 01 : M_BD / 惯性组合导航信息 10 : S_BD / 惯性组合导航信息 11 : 预留;
    {
    case 0:
        return ret + tr("Pure inertial");
    case 1:
        return ret + tr("M_BD/integrated navigation");
    case 2:
        return ret + tr("S_BD/integrated navigation");
    case 3:
        return ret + tr("Reserve");
    }
    return QString();
}

QString OisFD02::GetStat4Tip() const
{
    return (m_workStat & 0x20) ? tr("1") : tr("0");/// Bit5 滤波状态字预留;
}

QString OisFD02::GetStat5Tip() const
{
    switch ((m_workStat >> 6) & 3) /// Bit6 - 7, 1: 对准精度等级I(精度最高) 02 : 对准精度等级II 03 : 对准精度等级III(精度最差，退出流程)
    {
    case 1:
        return tr("Precision: high");
    case 2:
        return tr("Precision: mid");
    case 3:
        return tr("Precision: low");
    }
    return QString("N/A");
}

bool OisFD02::IsShowDetail() const
{
    return m_bDetail;
}

void OisFD02::SetShowDetail(bool b)
{
    if (m_bDetail != b)
    {
        m_bDetail = b;
        emit detailChanged(b);
    }
}

double OisFD02::GeLatitude() const
{
    return m_lat;
}

void OisFD02::SetLatitude(double f)
{
    if (int((m_lat - f) * 1e7))
    {
        m_lat = f;
        emit latitudeChanged();
    }
}

double OisFD02::GetLongitude() const
{
    return m_lon;
}

void OisFD02::SetLongitude(double f)
{
    if (int((m_lon - f) * 1e7))
    {
        m_lon = f;
        emit longitudeChanged();
    }
}

double OisFD02::GetAltitude() const
{
    return m_alt;
}

void OisFD02::SetAltitude(double f)
{
    if (int((m_alt - f) * 1e4))
    {
        m_alt = f;
        emit altitudeChanged();
    }
}
