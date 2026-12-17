#include "PlantStat.h"
#include "VGPlantInformation.h"
#include "VGPlantManager.h"
#include "VGApplication.h"
#include "VGGlobalFun.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
//PlantStat
////////////////////////////////////////////////////////////////////////////////////////////////////
PlantStat::PlantStat(VGPlantInformation *p) : QObject(p), m_horSpeed(0), m_verSpeed(0)
, m_compassAngle(0), m_rollAngle(0), m_pitchAngle(0), m_precision(0), m_tpPos(0), m_voltage(0)
, m_bWlcLose(true), m_bRestrain(false), m_bCorrect(false), m_bXmt(false)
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
    if (0 == int(1000 * (f-m_compassAngle)))
        return;

    m_compassAngle = f;
    if (0 == int(1000 * (f - m_compassAngle)))
        return;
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

    SetFixType(3);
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
    union UnionXmtSsyStat
    {
        uint32_t data;
        XmtSys_stat st;
    };
    UnionXmtSsyStat t;
    t.data = st;
    if (m_xmtSysStat.selfCheck != t.st.selfCheck)
        emit selfCheckChanged();
    if (m_xmtSysStat.gps_loc != t.st.gps_loc)
        emit gpsLocChanged();
    if (m_xmtSysStat.primIN_rcv != t.st.primIN_rcv)
        emit primINRcvChanged();
    if (m_xmtSysStat.align_stat != t.st.align_stat)
        emit alignStatChanged();
    if (m_xmtSysStat.align_mode != t.st.align_mode)
        emit alignModeChanged();
    if (m_xmtSysStat.nav_mode != t.st.nav_mode)
        emit navModeChanged();
    if (m_xmtSysStat.guid_obs != t.st.guid_obs)
        emit guidObsChanged();
    if (m_xmtSysStat.guid_lock != t.st.guid_lock)
        emit guidLockChanged();

    m_xmtSysStat = t.st;
    if (!m_bXmt)
    {
        m_bXmt = true;
        emit xmtChanged();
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

void PlantStat::SetFixType(uint8_t fixType)
{
    if (m_tpPos == fixType)
        return;
    if (m_tpPos > 2 && fixType == 3)
        return;

    m_tpPos = fixType;
    emit posTipChanged();
}