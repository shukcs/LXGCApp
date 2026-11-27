#ifndef SensorsMgr_H
#define SensorsMgr_H

#include <QObject>

class QAbstractItemModel;
class SensorCalModel;
class AcceleratMeterCal;
class SensorsMgr : public QObject
{
    Q_OBJECT
    Q_ENUMS(SensorType)
    Q_PROPERTY(QAbstractItemModel *sensorCals READ GetSensorCals CONSTANT)
    Q_PROPERTY(QAbstractItemModel *accCalSt READ GetAccCalStatModel CONSTANT)
    Q_PROPERTY(QString curCal READ GetCurSensorCal WRITE SetCurSensorCal NOTIFY curCalChanged)
    Q_PROPERTY(AcceleratMeterCal *accCal READ GetAcceleratMeterCal CONSTANT)
public:
    enum SensorType : uint8_t {
        Sensor_AcceleratMeter,
        Sensor_Compass,
        Sensor_Num
    };
public:
    SensorsMgr(QObject *p=nullptr);
    ~SensorsMgr();

    QAbstractItemModel *GetSensorCals()const;
    AcceleratMeterCal *GetAcceleratMeterCal()const;
    static const QMap<SensorType, QString> &allSensors();
protected:
    Q_INVOKABLE void startCalibration(uint8_t ss);
    Q_INVOKABLE void doNext();
    Q_INVOKABLE void stopCalibration();
    Q_INVOKABLE void cancelCalibration();
    QString GetCurSensorCal()const;
    void SetCurSensorCal(const QString &name);
    QAbstractItemModel *GetAccCalStatModel()const;
signals:
    void curCalChanged();
protected:
    SensorCalModel     *m_SensorCals;
    QString            m_curCalName;
};

#endif //

