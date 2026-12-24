#include "PlantStat.h"
#include <QVector>
#include <QSettings>
#include "VGPlantInformation.h"
#include "VGPlantManager.h"
#include "VGApplication.h"
#include "VGGlobalFun.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
//PlantStat
////////////////////////////////////////////////////////////////////////////////////////////////////
PlantStat::PlantStat(VGPlantInformation *p) : QObject(p), m_horSpeed(0), m_verSpeed(0)
, m_compassAngle(0), m_rollAngle(0), m_pitchAngle(0), m_precision(0), m_tpPos(0), m_voltage(0)
, m_bWlcLose(true), m_bRestrain(false), m_bCorrect(true), m_bXmt(false)
{
}

PlantStat::~PlantStat() 
{
}

void PlantStat::ChangeTip()
{
    emit posTipChanged();
}

bool PlantStat::IsSelected() const
{
    if (auto p = GetParent())
        return p->GetSelected();

    return false;
}

VGPlantInformation * PlantStat::GetParent() const
{
    return (VGPlantInformation *)parent();
}

float PlantStat::GetSpeedHor() const
{
    return m_horSpeed;
}

float PlantStat::GetSpeedVert() const
{
    return m_verSpeed;
}

void PlantStat::SetSpeedVert(float f)
{
    if (0 == int(1000 * (f - m_verSpeed)))
        return;

    m_verSpeed = f;
    emit vertSpeedChanged();
}

void PlantStat::SetSpeedHor(float f)
{
    if (IsSelected() && qvgApp->plantManager()->IsVoiceSpeed())
        qvgApp->speakNotice(tr("Speed:%1"), QStringList(VGGlobalFunc::getDecString(f)));//"速度:%1"
    
    if (f == m_horSpeed)
        return;
    m_horSpeed = f;
    emit horSpeedChanged();
}

bool PlantStat::IsXmt() const
{
    return m_bXmt;
}

float PlantStat::GetCompassAngle() const
{
    return m_compassAngle;
}

void PlantStat::SetCompassAngle(float f)
{
    if (!int(1000 * (f-m_compassAngle)))
        return;

    m_compassAngle = f;
    emit compassChanged();
}

float PlantStat::GetRollAngle() const
{
    return m_rollAngle;
}

void PlantStat::SetRollAngle(float f)
{
    if (!int(1000 * (f - m_rollAngle)) || f > 180 || f < -180)
        return;

    m_rollAngle = f;
    emit rollChanged();
}

float PlantStat::GetPitchAngle() const
{
    return m_pitchAngle;
}

void PlantStat::SetPitchAngle(float f)
{
    if (!int(1000 * (f - m_pitchAngle)) || f > 180 || f < -180)
        return;

    m_pitchAngle = f;
    emit pitchChanged();
}

float PlantStat::GetPrecision() const
{
    return m_precision;
}

void PlantStat::SetPrecision(float f)
{
    if (f == m_precision)
        return;
    m_precision = f;
    emit precisionChanged();
}

int PlantStat::GetSatlateNumb() const
{
    return m_satlaNum;
}

void PlantStat::SetSatlateNumb(int f)
{
    if (f > 255)
        f = 255;
    if (f == m_satlaNum)
        return;

    m_satlaNum = f;
    if (IsSelected() && qvgApp->plantManager()->IsVoiceSat())
        qvgApp->speakNotice(tr("satellites:%1"), QStringList(QString::number(f)));//"星数:%1"

    emit satlateNumbChanged();
}

float PlantStat::GetPowerPercent() const
{
    return m_carPercent;
}

void PlantStat::SetPowerPercent(float f, bool alarm)
{
    if (f > 100 || f < 0)
        f = 100;

    if (alarm)
        qvgApp->speakNotice(tr("electric charge too low, please return hurry"));//"可用电量过低，请及时返航"
    if (f == m_carPercent)
        return;

    m_carPercent = f;
    emit powPercentChanged();
}

void PlantStat::SetVoltage(uint16_t mv)
{
    if (m_voltage != mv)
    {
        m_voltage = mv;
        emit voltageChanged();
    }
}

float PlantStat::GetVoltage() const
{
    return m_voltage / 1000.0;
}

bool PlantStat::IsWlcLose() const
{
    return m_bWlcLose;
}

void PlantStat::SetWlcLose(bool b)
{
    if (m_bWlcLose != b)
    {
        m_bWlcLose = b;
        emit wlcLoseChanged();
    }
}

void PlantStat::SetXmtStatus(uint32_t st)
{
    if (!m_bXmt)
    {
        m_bXmt = true;
        emit xmtChanged();
    }
    if (m_xmtSysStat.data == st)
        return;
    XmtSys_stat t;
    t.data = st;
    static  QVector<void(PlantStat::*)()> sFuns = {
        &PlantStat::selfCheckChanged,
        &PlantStat::gpsLocChanged,
        &PlantStat::primINRcvChanged,
        &PlantStat::alignStatChanged,
        &PlantStat::alignModeChanged,
        &PlantStat::navModeChanged,
        &PlantStat::guidObsChanged,
        &PlantStat::guidLockChanged
    };
    QVector<bool> statChanges = { m_xmtSysStat.selfCheck != t.selfCheck,
        m_xmtSysStat.gps_loc != t.gps_loc,
        m_xmtSysStat.primIN_rcv != t.primIN_rcv,
        m_xmtSysStat.align_stat != t.align_stat,
        m_xmtSysStat.align_mode != t.align_mode,
        m_xmtSysStat.nav_mode != t.nav_mode,
        m_xmtSysStat.guid_obs != t.guid_obs,
        m_xmtSysStat.guid_lock != t.guid_lock,
    };
    m_xmtSysStat.data = st;
    for (int i = 0; i < statChanges.size(); ++i)
    {
        if (statChanges[i])
            (this->*sFuns[i])();
    }
}

void PlantStat::LostXmtStatus()
{
    if (m_bXmt)
    {
        m_bXmt = false;
        emit xmtChanged();
    }
}

bool PlantStat::IsCorrect() const
{
    return m_bCorrect;
}

void PlantStat::SetCorrect(bool b)
{
    if (m_bCorrect != b)
    {
        m_bCorrect = b;
        emit correctChanged();
    }
}

bool PlantStat::IsRestrain() const
{
    return m_bRestrain;
}

void PlantStat::SetRestrain(bool b)
{
    if (m_bRestrain != b)
    {
        m_bRestrain = b;
        emit restrainChanged();
    }
}

QString PlantStat::GetPosTip() const
{
    if (auto p = GetParent())
    {
        if (p->GetStatus() == VGPlantInformation::Connected && p->lastCoordinate().isValid())
            return VGGlobalFunc::GetPosTypeTip(m_tpPos);
    }

    return tr("N/A");
}

QString PlantStat::GetSelfCheckTip() const
{
    ///bit0~1 自检状态（0 N/A，1 自检中，2 自检好，3 自检故障）
    switch (m_xmtSysStat.selfCheck)
    {
    case 1:
        return tr("Self checking");
    case 2:
        return tr("Self checked");
    case 3:
        return tr("Self check fault");
    }
    return "N/A";
}

QString PlantStat::GetgpsLocaTip() const
{
    ///bit2 GPS定位状态（0 未定位，1 已定位）
    return m_xmtSysStat.gps_loc ? tr("Located") : tr("Unlocated");
}

QString PlantStat::GetPrimINRcvTip() const
{
    ///bit3 主惯导数据接收状态（0 未接收，1 已接收）
    return m_xmtSysStat.primIN_rcv ? tr("Received") : tr("Unreceived");
}

QString PlantStat::GetAlignStatTip() const
{
    ///bit4~5 对准状态（0 准备，1 对准中，2 对准/装订完成，3 对准失败）
    switch (m_xmtSysStat.align_stat)
    {
    case 0:
        return tr("Preparing");
    case 1:
        return tr("Aligning");
    case 2:
        return tr("Aligned/Binded");
    }
    return tr("Aligned fault");
}

QString PlantStat::GetAlignModeTip() const
{
    ///bit6 对准模式（0 A传递对准，1 B仿真装订）
    return m_xmtSysStat.align_mode ? tr("A Simulation binding") : tr("B Transfer alignment");
}

QString PlantStat::GetNavModeTip() const
{
    ///bit7 导航模式（0 纯惯性，1 组合导航）
    return m_xmtSysStat.nav_mode ? tr("Integrated navigation") : tr("Pure inertia");
}

QString PlantStat::GetGuidObsTip() const
{
    ///bit8 导引头观测情况（0 观测无效，1 观测有效）
    return m_xmtSysStat.guid_obs ? tr("Observation effective") : tr("Observation invalid");
}

QString PlantStat::GetGuidLockTip() const
{
    ///bit9 导引头锁定情况（0 搜索状态，1 锁定）
    return m_xmtSysStat.guid_lock ? tr("Lock") : tr("Search");
}

void PlantStat::SetGnsStat(int32_t lon, int32_t lat, uint16_t altitude, int16_t speed_N, int16_t speed_E, int16_t speed_G, uint8_t pdop, uint8_t gnss_status)
{
    auto ms = QDateTime::currentMSecsSinceEpoch();
    if (ms - m_tmGnns < 80)
        return;
    m_tmGnns = ms;
    if (m_lon != lon)
    {
        m_lon = lon;
        emit lonChanged();
    }
    if (m_lat != lat)
    {
        m_lat = lat;
        emit latChanged();
    }
    if (m_altitude != altitude)
    {
        m_altitude = altitude;
        emit altitudeChanged();
    }
    if (m_speed_N != speed_N)
    {
        m_speed_N = speed_N;
        emit speedNChanged();
    }
    if (m_speed_E != speed_E)
    {
        m_speed_E = speed_E;
        emit speedEChanged();
    }
    if (m_speed_G != speed_G)
    {
        m_speed_G = speed_G;
        emit speedGChanged();
    }
    if (m_pdop != pdop)
    {
        m_pdop = pdop;
        emit pdopChanged();
    }
    SetFixType(gnss_status & 0xf);
    bool bLoc = (0x10 & gnss_status) == (m_gnss_status & 0x10);
    bool bVel = (0x20 & gnss_status) == (m_gnss_status & 0x20);
    m_gnss_status = gnss_status;
    if (bLoc)
        emit locValidChanged();
    if (bVel)
        emit velValidChanged();
}

double PlantStat::GetGnssLat() const
{
    return m_lat * 90.0 / 0x7fffffff;
}

double PlantStat::GetGnssLon() const
{
    return m_lon * 180.0 / 0x7fffffff;
}

double PlantStat::GetGnssAlt() const
{
    return m_altitude*0.1 - 500;
}

double PlantStat::GetGnssSpeedN() const
{
    return m_speed_N * 100.0 / 0x7fff;
}

double PlantStat::GetGnssSpeedE() const
{
    return m_speed_E*100.0 / 0x7fff;
}

double PlantStat::GetGnssSpeedG() const
{
    return m_speed_G*100.0 / 0x7fff;
}

float PlantStat::GetGnssPdop() const
{
    return m_pdop *.1;
}

bool PlantStat::IslocValid() const
{
    return m_gnss_status & 0x10;
}

bool PlantStat::IsVelValid() const
{
    return m_gnss_status & 0x20;
}

void PlantStat::_updateConfig()
{
    auto plant = GetParent();
    QString id = plant ? plant->planeId() : QString();
    if (auto st = qvgApp->GetSettings())
    {
        st->beginGroup("Sys_status");
        int sz = st->beginReadArray("plants");
        for (int i = 0; i < sz; ++i)
        {
            st->setArrayIndex(i);
            if (id == st->value("name").toString())
            {
                SetCorrect(st->value("correct").toBool());
                break;
            }
        }
        st->endArray();
        st->endGroup();
    }
}

void PlantStat::SetFixType(uint8_t fixType)
{
    if (m_tpPos == fixType)
        return;
    if (m_tpPos > 2 && fixType == 3)
        return;

    m_tpPos = fixType;
    emit posTipChanged();
}