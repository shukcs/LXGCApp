#include "SensorsMgr.h"
#include <QAbstractListModel>
#include "AcceleratMeterCal.h"
#include "APMCompassCal.h"
#include "VGApplication.h"
#include "VGPlantManager.h"

class SensorCalModel : public QAbstractListModel
{
    struct SensorCalStruct {
        QString calName;
        QObject *cal;
        SensorsMgr::SensorType type;
        SensorCalStruct(const QString &name=QString(), QObject *c=nullptr, SensorsMgr::SensorType t=SensorsMgr::Sensor_AcceleratMeter) : calName(name), cal(c), type(t) {}
    };
public:
    SensorCalModel(SensorsMgr *parent = nullptr) : QAbstractListModel(parent)
    {
        m_cals = {
            SensorCalStruct(tr("Accelerate meter"), new AcceleratMeterCal(parent), SensorsMgr::Sensor_AcceleratMeter)
          , SensorCalStruct(tr("Compass"), new APMCompassCal(parent), SensorsMgr::Sensor_Compass)
        };
    }
    QObject *SensorCal(const QString &name)const
    {
        for (auto &itr : m_cals)
        {
            if (name == itr.calName)
                return itr.cal;
        }
        return nullptr;
    }
protected:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override
    {
        return m_cals.size();
    }
    QVariant data(const QModelIndex &index, int role)const override
    {
        if (Qt::DisplayRole == role)
            return m_cals[index.row()].calName;
        else if (Qt::UserRole + 1 == role)
            return QVariant::fromValue(m_cals[index.row()].calName);
        else if (Qt::UserRole + 2 == role)
            return m_cals[index.row()].type;
        return QVariant();
    }
    QHash<int, QByteArray> roleNames(void) const override
    {
        static QHash<int, QByteArray> hash = { { Qt::DisplayRole ,"sensorName" }
         ,{ Qt::UserRole + 1, "sensor" } ,{ Qt::UserRole + 2, "sensorType" } };
        return hash;
    }
private:
    friend class SensorsMgr;
    QVector<SensorCalStruct> m_cals;
};
/*****************************************************************
* SensorsMgr
*****************************************************************/
SensorsMgr::SensorsMgr(QObject *p/*=nullptr*/) : QObject(p)
, m_SensorCals(new SensorCalModel(this))
{
}

SensorsMgr::~SensorsMgr()
{
}

QAbstractItemModel * SensorsMgr::GetSensorCals() const
{
    return m_SensorCals;
}

AcceleratMeterCal *SensorsMgr::GetAcceleratMeterCal()const
{
    for (auto &itr : m_SensorCals->m_cals)
    {
        if (itr.type == Sensor_AcceleratMeter)
            return (AcceleratMeterCal *)itr.cal;
    }
    return nullptr;
}

void SensorsMgr::startCalibration(uint8_t ss)
{
    auto vh = qvgApp->plantManager()->GetCurrentPlant();
    if (vh == nullptr)
        return;

    if (Sensor_AcceleratMeter == ss)
    {
        if (auto s = GetAcceleratMeterCal())
            s->startCalibration(vh);
    }
}

void SensorsMgr::doNext()
{
    if (m_curCalName.isEmpty())
        return;

    for (auto &itr : m_SensorCals->m_cals)
    {
        if (itr.calName == m_curCalName)
        {
            if (auto s = SensorsMgr::Sensor_Compass == itr.type ? (APMCompassCal*)itr.cal : nullptr)
                s;
        }
    }
}

void SensorsMgr::stopCalibration()
{
    if (m_curCalName.isEmpty())
        return;
    for (auto &itr : m_SensorCals->m_cals)
    {
        if (itr.calName == m_curCalName)
        {
            if (auto s = SensorsMgr::Sensor_AcceleratMeter == itr.type ? (AcceleratMeterCal*)itr.cal : nullptr)
                s->stopCalibration();
            else if (auto s = SensorsMgr::Sensor_Compass == itr.type ? (APMCompassCal*)itr.cal : nullptr)
                s;
        }
    }
}

void SensorsMgr::cancelCalibration()
{
    if (m_curCalName.isEmpty())
        return;
    for (auto &itr : m_SensorCals->m_cals)
    {
        if (itr.calName == m_curCalName)
        {
            if (auto s = SensorsMgr::Sensor_AcceleratMeter == itr.type ? (AcceleratMeterCal*)itr.cal : nullptr)
                s->cancelCalibration();
            else if (auto s = SensorsMgr::Sensor_Compass == itr.type ? (APMCompassCal*)itr.cal : nullptr)
                s;
        }
    }
}

QString SensorsMgr::GetCurSensorCal() const
{
    return m_curCalName;
}

void SensorsMgr::SetCurSensorCal(const QString &name)
{
    if (m_curCalName != name && ((m_SensorCals && m_SensorCals->SensorCal(name)) || name.isEmpty()))
    {
        m_curCalName = name;
        emit curCalChanged();
    }
}

QAbstractItemModel *SensorsMgr::GetAccCalStatModel() const
{
    if (auto sc = GetAcceleratMeterCal())
        return sc->GetStatModel();
    return nullptr;
}
