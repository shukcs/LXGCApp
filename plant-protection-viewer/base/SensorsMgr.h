#ifndef SensorsMgr_H
#define SensorsMgr_H

#include <QObject>


typedef struct __mavlink_message mavlink_message_t;
class QAbstractItemModel;
class VGPlantInformation;
class SensorCalModel;
class AcceleratMeterCal;
class AbstactSonserCal : public QObject
{
    Q_OBJECT
    Q_ENUMS(CalStep)
    Q_PROPERTY(bool canStart READ CanStart NOTIFY canStartChanged)
    Q_PROPERTY(bool canFinish READ CanFinish NOTIFY canFinishChanged)
    Q_PROPERTY(bool canCancel READ CanCancel NOTIFY canCancelChanged)
    Q_PROPERTY(bool canNext READ CanNext NOTIFY canNextChanged)
public:
    enum CalStep {
        Step_Start,
        Step_WaitNext,
        Step_Next,
        Step_Finish,
        Step_Cancle,
    };
public:
    AbstactSonserCal(QObject *p = nullptr);

    virtual void startCalibration(VGPlantInformation *v) = 0;
    virtual void cancelCalibration() = 0;
    virtual bool CanStart()const = 0;
    virtual bool CanFinish()const = 0;
    virtual bool CanCancel()const = 0;
    virtual bool CanNext()const = 0;
    virtual bool IsCalibration()const;
    virtual void PrcsMavlink(const mavlink_message_t &message) = 0;
protected:
signals:
    void canStartChanged();
    void canFinishChanged();
    void canCancelChanged();
    void canNextChanged();
    void detectAllChanged();
};

class SensorsMgr : public QObject
{
    Q_OBJECT
    Q_ENUMS(SensorType)
    Q_PROPERTY(QAbstractItemModel *sensorCals READ GetSensorCals CONSTANT)
    Q_PROPERTY(QAbstractItemModel *accCalSt READ GetAccCalStatModel CONSTANT)
    Q_PROPERTY(QString curCal READ GetCurSensorCal WRITE SetCurSensorCal NOTIFY curCalChanged)
    Q_PROPERTY(AcceleratMeterCal *accCal READ GetAcceleratMeterCal CONSTANT)
    Q_PROPERTY(bool snsCal READ IsSnsCal NOTIFY snsCalChanged)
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
    void PrcsMavlink(const mavlink_message_t &message);
protected:
    Q_INVOKABLE void startCalibration(uint8_t ss);
    Q_INVOKABLE void doNext();
    Q_INVOKABLE void stopCalibration();
    Q_INVOKABLE void cancelCalibration();
    QString GetCurSensorCal()const;
    void SetCurSensorCal(const QString &name);
    QAbstractItemModel *GetAccCalStatModel()const;
    bool IsSnsCal()const;
private:
    AbstactSonserCal *curCalibrate()const;
signals:
    void curCalChanged();
    void snsCalChanged();
protected:
    SensorCalModel     *m_SensorCals;
    QString            m_curCalName;
};

#endif //

