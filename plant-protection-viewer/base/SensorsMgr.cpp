#include "SensorsMgr.h"
#include <QAbstractListModel>
#include "AcceleratMeterCal.h"
#include "APMCompassCal.h"
#include "VGApplication.h"
#include "VGPlantManager.h"

class SensorCalModel : public QAbstractListModel
{
    struct SensorCalStruct {
        AbstactSonserCal *cal;
        SensorsMgr::SensorType type;
        SensorCalStruct(AbstactSonserCal *c=nullptr, SensorsMgr::SensorType t=SensorsMgr::Sensor_AcceleratMeter) :  cal(c), type(t) {}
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
            return QVariant::fromValue((QObject*)m_cals[index.row()].cal);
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
* AbstactSonserCal
*****************************************************************/
AbstactSonserCal::AbstactSonserCal(QObject *p /*= nullptr*/) : QObject(p)
{
}

bool AbstactSonserCal::IsCalibration() const
{
    return false;
}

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
    auto c = vh ? curCalibrate() : nullptr;
    if (!c)
        return;

    c->startCalibration(vh);
    emit snsCalChanged();
}

void SensorsMgr::doNext()
{
    auto vh = qvgApp->plantManager()->GetCurrentPlant();
    auto c = vh ? curCalibrate() : nullptr;
    if (!c)
        return;

    if (auto s = qobject_cast<AcceleratMeterCal*>(c))
        s->DoNext();
    else if (auto s = qobject_cast<APMCompassCal*>(c))
        s;
}

void SensorsMgr::stopCalibration()
{
    auto vh = qvgApp->plantManager()->GetCurrentPlant();
    auto c = vh ? curCalibrate() : nullptr;
    if (!c)
        return;

    if (auto s = qobject_cast<AcceleratMeterCal*>(c))
        s->stopCalibration();
    else if (auto s = qobject_cast<APMCompassCal*>(c))
        s;
    emit snsCalChanged();
}

void SensorsMgr::cancelCalibration()
{
    auto vh = qvgApp->plantManager()->GetCurrentPlant();
    auto c = vh ? curCalibrate() : nullptr;
    if (!c)
        return;

    if (auto s = qobject_cast<AcceleratMeterCal*>(c))
        s->cancelCalibration();
    else if (auto s = qobject_cast<APMCompassCal*>(c))
        s->cancelCalibration();
    emit snsCalChanged();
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

bool SensorsMgr::IsSnsCal() const
{
    if (auto c = curCalibrate())
        return !c->CanStart();

    return false;
}

AbstactSonserCal *SensorsMgr::curCalibrate() const
{
    auto curTpe = allSensors().key(m_curCalName, Sensor_Num);
    if (curTpe >= Sensor_Num)
        return nullptr;

    for (auto &itr : m_SensorCals->m_cals)
    {
        if (itr.type == curTpe)
            return itr.cal;
    }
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

void SensorsMgr::PrcsMavlink(const mavlink_message_t &message)
{
    if (auto p = curCalibrate())
        p->PrcsMavlink(message);
}
