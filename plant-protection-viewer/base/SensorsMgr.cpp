#include "SensorsMgr.h"
#include <QAbstractListModel>
#include "AcceleratMeterCal.h"
#include "APMCompassCal.h"
#include "VGApplication.h"
#include "VGPlantManager.h"

class SensorCalModel : public QAbstractListModel
{
    struct SensorCalStruct {
        QObject *cal;
        SensorsMgr::SensorType type;
        SensorCalStruct(QObject *c=nullptr, SensorsMgr::SensorType t=SensorsMgr::Sensor_AcceleratMeter) :  cal(c), type(t) {}
    };
public:
    SensorCalModel(SensorsMgr *parent = nullptr) : QAbstractListModel(parent)
    {
        m_cals = {
            SensorCalStruct(new AcceleratMeterCal(parent), SensorsMgr::Sensor_AcceleratMeter)
            , SensorCalStruct(new APMCompassCal(parent), SensorsMgr::Sensor_Compass)
        };
    }
protected:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override
    {
        return m_cals.size();
    }
    QVariant data(const QModelIndex &index, int role)const override
    {
        if (Qt::DisplayRole == role)
            return SensorsMgr::allSensors().value(m_cals[index.row()].type);
        else if (Qt::UserRole + 1 == role)
            return QVariant::fromValue(m_cals[index.row()].cal);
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
        if (itr.type == allSensors().key(m_curCalName, Sensor_Num))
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
        if (itr.type == allSensors().key(m_curCalName, Sensor_Num))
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
        if (itr.type == allSensors().key(m_curCalName, Sensor_Num))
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
    if (m_curCalName!=name && (name.isEmpty() || allSensors().key(name, Sensor_Num)!=Sensor_Num))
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

const QMap<SensorsMgr::SensorType, QString> & SensorsMgr::allSensors()
{
    static QMap<SensorType, QString> s_allSensors = {
        { Sensor_AcceleratMeter, tr("Accelerate meter") },
        { Sensor_Compass,  tr("Compass") }
    };
    return s_allSensors;
}
