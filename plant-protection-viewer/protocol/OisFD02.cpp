#include "OisFD02.h"
#include <QDateTime>
#include <QEvent>
#include <QSettings>
#include <QVector>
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

OisFD02::OisFD02(QObject *p):QObject(p)
, m_idTimer(-1), m_nNoDataCont(5)
{
    if (auto sts = qvgApp->GetSettings())
    {
        sts->beginGroup("OisFD02");
        m_bDetail = sts->value("detail", true).toBool();
        sts->endGroup();
    }
}

bool OisFD02::IsConnect() const
{
    return m_nNoDataCont < 5;
}

bool OisFD02::receiveBytes(LinkInterface *l, const void* rcv, int len)
{
    if (!l || !rcv || len < 1)
        return false;
    auto &buff = m_buffs[l];
    buff.append((const char *)rcv, len);
    return _pickOPTIC_INTEGRFD02Protocol(buff);
}

void OisFD02::clearBuff(LinkInterface *l)
{
    m_buffs.remove(l);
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

void OisFD02::setWorkStat(uint8_t ws)
{
    if (ws == m_workStat) return;
    static  QVector<void(OisFD02::*)()> sFuns = { &OisFD02::stat1Changed, &OisFD02::stat2Changed
        , &OisFD02::stat3Changed,&OisFD02::stat4Changed,&OisFD02::stat5Changed };

    QVector<bool> sendStats = { (ws & 1) != (m_workStat & 1),
        (ws & 6) != (m_workStat & 6),       
        (ws & 0x18) != (m_workStat & 0x18),
        (ws & 0x20) != (m_workStat & 1),
        (ws & 0xc0) != (m_workStat & 0xc0) };
    m_workStat = ws;
    for (int i = 0; i < sendStats.size(); ++i)
    {
        if (sendStats[i])
            (this->*sFuns[i])();
    }
}

QString OisFD02::GetStat1Tip() const
{
    return (m_workStat & 1) ? tr("Navigation") : tr("Align");/// Bit0, 0：对准 1：导航;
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
    QString ret = tr("Precision: ");
    switch ((m_workStat >> 6) & 3) /// Bit6 - 7, 1: 对准精度等级I(精度最高) 02 : 对准精度等级II 03 : 对准精度等级III(精度最差，退出流程)
    {
    case 1:
        return ret + tr("high");
    case 2:
        return ret + tr("mid");
    case 3:
        return ret + tr("low");
    }
    return ret + QString("N/A");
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
        if (auto sts = qvgApp->GetSettings())
        {
            sts->beginGroup("OisFD02");
            sts->setValue("detail", m_bDetail);
            sts->endGroup();
        }
    }
}

double OisFD02::GeLatitude() const
{
    return m_lat /1e7;
}

double OisFD02::GetLongitude() const
{
    return m_lon / 1e7;
}

double OisFD02::GetAltitude() const
{
    return m_alt;
}

float OisFD02::GetVelocityNorth() const
{
    return m_velN * 0.01;
}

float OisFD02::GetVelocityEast() const
{
    return m_velE * 0.01;
}

float OisFD02::GetVelocityGround() const
{
    return m_velG * 0.01;
}

float OisFD02::GetRoll() const
{
    return m_roll * 0.01;
}

float OisFD02::GetPitch() const
{
    return m_pitch * 0.01;
}

float OisFD02::GetYaw() const
{
    return m_yaw * 0.01;
}

void OisFD02::SetLatitude(int32_t f)
{
    if (m_lat != f)
    {
        m_lat = f;
        emit latitudeChanged();
    }
}

void OisFD02::SetLongitude(int32_t f)
{
    if (m_lon != f)
    {
        m_lon = f;
        emit longitudeChanged();
    }
}

void OisFD02::SetAltitude(float f)
{
    if (int((m_alt - f) * 1e4))
    {
        m_alt = f;
        emit altitudeChanged();
    }
}

void OisFD02::setVelocityNorth(int16_t f)
{
    if (m_velN != f)
    {
        m_velN = f;
        emit velNChanged();
    }
}

void OisFD02::setVelocityEast(int16_t f)
{
    if (m_velE != f)
    {
        m_velE = f;
        emit velEChanged();
    }
}

void OisFD02::setVelocityGround(int16_t f)
{
    if (m_velG != f)
    {
        m_velG = f;
        emit velGChanged();
    }
}

void OisFD02::setRoll(int16_t f)
{
    if (m_roll != f)
    {
        m_roll = f;
        emit rollChanged();
    }
}

void OisFD02::setPitch(int16_t f)
{
    if (m_pitch != f)
    {
        m_pitch = f;
        emit pitchChanged();
    }
}

void OisFD02::setYaw(int16_t f)
{
    if (m_yaw != f)
    {
        m_yaw = f;
        emit yawChanged();
    }
}

bool OisFD02::_pickOPTIC_INTEGRFD02Protocol(QByteArray &rcv)
{
    auto ret = false;
    auto data = (uint8_t*)rcv.data();
    auto pos = rcv.indexOf("\xeb\x90");
    while (pos >= 0)
    {
        if (rcv.size() - pos < 3)
            break;

        auto len = data[pos + 2] + 4;
        if (pos + len > rcv.size())
            break;
        uint16_t crc = (data[pos + len - 2]) | data[pos + len - 1] << 8;
        auto crcCheck = BASE::crc16Compute(data + pos, len - 2);
        if (crc == crcCheck)
        {
            ret = true;
            _processProtocal(rcv.mid(pos, len + 2));
            pos += len - 1;
            
        }
        pos = rcv.indexOf("\xeb\x90", pos + 1);
    }
    if (pos < 0 && !rcv.isEmpty())
        rcv = (uint8_t)rcv.back() == 0xeb ? "\xeb" : QByteArray();
    else if (pos > 0)
        rcv = rcv.mid(pos);

    return ret;
}

void OisFD02::_processProtocal(const QByteArray &b)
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
    msg.utc_us = timeStamp(b[66], b[67], b[68], b[69], b[70], b[71], 10 * b[72]) * 1000;
    msg.seq = b[73];
    qvgApp->plantManager()->procssOisFD02(msg);
    auto ms = QDateTime::currentMSecsSinceEpoch();
    if (ms - m_tmLst < 100)
        return;

    m_tmLst = ms;
    auto bC = IsConnect();
    m_nNoDataCont = 0;
    SetLatitude(msg.latitude);
    SetLongitude(msg.longitude);
    SetAltitude(msg.atitude);
    setVelocityNorth(msg.speed_N);
    setVelocityEast(msg.speed_E);
    setVelocityGround(msg.speed_G);
    setRoll(msg.roll);
    setPitch(msg.pitch);
    setYaw(msg.yaw);
    if (auto gps = qvgApp->landManager()->GetGps())
        gps->PositionUpdate(m_lat / 1e7, m_lon / 1e7, m_alt, true);
    if (!bC)
    {
        if (m_idTimer <= 0)
            m_idTimer = startTimer(200);
        emit connectChanged(true);
    }
}