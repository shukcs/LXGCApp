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
#include "SensorsMgr.h"

class CalWorkerThread;
class VGVehicle;
class SensorsMgr;
class QAbstractItemModel;
class QAccCalStatModel;
// Used to calibrate APM Stack compass by simulating PX4 Flight Stack firmware compass cal
// on the ground station side of things.
class AcceleratMeterCal : public AbstactSonserCal
{
    Q_OBJECT
    Q_PROPERTY(bool detectAll READ IsDetectAll NOTIFY detectAllChanged)
public:
    AcceleratMeterCal(SensorsMgr *p=nullptr);
    ~AcceleratMeterCal();

    class VGPlantInformation *calibrationPlant()const;
    void startCalibration(class VGPlantInformation *v)override;
    void cancelCalibration()override;
    void stopCalibration(void);
    void DoNext();
    QAbstractItemModel *GetStatModel()const;
    bool IsCalibration()const override;
    void PrcsMavlink(const mavlink_message_t &message)override;
protected:
    bool CanStart()const override;
    bool CanFinish()const override;
    bool CanCancel()const override;
    bool CanNext()const override;
    bool IsDetectAll()const;
private:
    void _handleMavlinkRawImu(const mavlink_message_t &message);
    void _handleCommandAck(int cmd, bool bSuc);
    void _handleCommand(const mavlink_message_t &message);
private:
    void _stopCalibration();
    void _setSensorTransmissionSpeed(bool fast);
private:
    VGPlantInformation  *m_vehicle;
    QAccCalStatModel    *m_statModel;
    int64_t             m_stillDetectTime = 0;
    bool                m_bStart = false;
    bool                m_bDetect = false;
    bool                m_bNext = false;
    int16_t             m_lastX = 0;
    int16_t             m_lastY = 0;
    int16_t             m_lastZ = 0;
};

#endif //

