/****************************************************************************
 *
 * (c) 2009-2020 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
 *
 * QGroundControl is licensed according to the terms in the file
 * COPYING.md in the root of the source code directory.
 *
 ****************************************************************************/
#ifndef AcceleratMeterCal_H
#define AcceleratMeterCal_H

#include <QObject>
#include <QVariant>

typedef struct __mavlink_message mavlink_message_t;
typedef enum MAV_CMD MAV_CMD;
class VGPlantInformation;
class CalWorkerThread;
class VGVehicle;
class SensorsMgr;
class QAbstractItemModel;
class QAccCalStatModel;
// Used to calibrate APM Stack compass by simulating PX4 Flight Stack firmware compass cal
// on the ground station side of things.
class AcceleratMeterCal : public QObject
{
    Q_OBJECT
    Q_ENUMS(CalStep)
    Q_PROPERTY(bool canStart READ CanStart NOTIFY canStartChanged)
    Q_PROPERTY(bool canFinish READ CanFinish NOTIFY canFinishChanged)
    Q_PROPERTY(bool canCancel READ CanCancel NOTIFY canCancelChanged)
public:
    enum CalStep {
        Step_Start,
        Step_WaitNext,
        Step_Next,
        Step_Finish,
        Step_Cancle,
    };
public:
    AcceleratMeterCal(SensorsMgr *p=nullptr);
    ~AcceleratMeterCal();

    void startCalibration(VGPlantInformation *v);
    void stopCalibration(void);
    void cancelCalibration(void);
    QAbstractItemModel *GetStatModel()const;
protected:
    void prcsMavlink(VGVehicle *v, const mavlink_message_t &message);
    bool CanStart()const;
    bool CanFinish()const;
    bool CanCancel()const;
signals:
    void canStartChanged();
    void canFinishChanged();
    void canCancelChanged();
private:
    void _handleMavlinkRawImu(const mavlink_message_t &message);
    void _handleCommandAck(MAV_CMD command, bool bSuc);
private:
    void _stopCalibration();
    void _setSensorTransmissionSpeed(bool fast);
private:
    VGPlantInformation  *m_vehicle;
    QAccCalStatModel    *m_statModel;
    QVariant            m_rgSavedAccMetParams[3][6];
    int64_t             m_stillDetectTime = 0;
    bool                m_bStart = false;
    bool                m_bDetect = false;
    int16_t             m_lastX = 0;
    int16_t             m_lastY = 0;
    int16_t             m_lastZ = 0;
};

#endif //

