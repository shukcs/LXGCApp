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
    auto bC = IsConnect();
    m_nNoDataCont = 0;
    if (auto gps = qvgApp->landManager()->GetGps())
        gps->PositionUpdate(msg.latitude/1e7, msg.longitude / 1e7, msg.atitude, true);
    if (!bC)
    {
        if (m_idTimer <= 0)
            m_idTimer = startTimer(200);
        emit connectChanged(true);
    }
}
