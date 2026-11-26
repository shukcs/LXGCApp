#include "AcceleratMeterCal.h"
#include <QVector3D>
#include <QDateTime>
#include <QThread>
#include "VGApplication.h"
#include "VGMainPage.h"
#include "VGPlantInformation.h"
#include "VGVehicle.h"
#include "ParamtersModel.h"
#include "SensorsMgr.h"
#include "mavlink.h"
#include "APMCompassCal.h"
#include "VGMavLinkCode.h"

static const char *rgCompassParams[3][6] = {
    { "INS_ACCOFFS_X", "INS_ACCOFFS_Y", "INS_ACCOFFS_Z", "INS_ACCSCAL_X", "INS_ACCSCAL_Y", "INS_ACCSCAL_Z" },
    { "INS_ACC2OFFS_X", "INS_ACC2OFFS_Y", "INS_ACC2OFFS_Z", "INS_ACC2SCAL_X", "INS_ACC2SCAL_Y", "INS_ACC2SCAL_Z" },
    { "INS_ACC3OFFS_X", "INS_ACC3OFFS_Y", "INS_ACC3OFFS_Z", "INS_ACC3SCAL_X", "INS_ACC3SCAL_Y", "INS_ACC2SCAL_Z" },
};


class QAccCalStatModel : public QAbstractListModel
{
    struct CalStruct {
        QString     icName;
        QColor      boardCol;
        short       oriente;
        uint16_t    stat; ///0:初始状态; 1:加标校验过; 2:完成
        CalStruct(const QString &ic = QString(), detect_orientation_return o = DETECT_ORIENTATION_TAIL_DOWN, QColor c=Qt::transparent)
            : icName(ic), boardCol(c), oriente(o), stat(0) {}
    };
public:
    QAccCalStatModel(AcceleratMeterCal *p = nullptr) : QAbstractListModel(p)
    {
        m_cals = {
                CalStruct("VehicleDown", DETECT_ORIENTATION_RIGHTSIDE_UP)
              , CalStruct("VehicleNoseDown", DETECT_ORIENTATION_TAIL_DOWN)
              , CalStruct("VehicleTailDown", DETECT_ORIENTATION_NOSE_DOWN)
              , CalStruct("VehicleLeft", DETECT_ORIENTATION_LEFT)
              , CalStruct("VehicleRight", DETECT_ORIENTATION_RIGHT)
              , CalStruct("VehicleUpsideDown", DETECT_ORIENTATION_UPSIDE_DOWN)
        };
    }
    void Reset(bool bFinish = false)
    {
        for (auto &itr : m_cals)
        {
            itr.boardCol = bFinish ? QColor("#01ff0f") : Qt::transparent;
            itr.stat = bFinish ? 2 : 0;
        }
        emit dataChanged(index(0), index(5));
    }
    void SetStat(AcceleratMeterCal::CalStep st, detect_orientation_return o=DETECT_ORIENTATION_RIGHTSIDE_UP)
    {
        if (!CanDo(st))
            return;

        auto itr = orientStruct(o);
        switch (st)
        {
        case AcceleratMeterCal::Step_Start:
            Reset();
            break;
        case AcceleratMeterCal::Step_WaitNext:
            if (itr != m_cals.end() && itr->stat < 1)
            {
                itr->stat = 1;
                itr->boardCol = QColor("#ffef00");
                auto idx = itr - m_cals.begin();
                emit dataChanged(index(idx), index(idx));
                ((AcceleratMeterCal*)parent())->canStartChanged();
                ((AcceleratMeterCal*)parent())->canCancelChanged();
            }
            break;
        case AcceleratMeterCal::Step_Next:
            break;
        case AcceleratMeterCal::Step_Finish:
            Reset(true); break;
        case AcceleratMeterCal::Step_Cancle:
            Reset(); break;
        default:
            break;
        }
    }
    bool CanDo(AcceleratMeterCal::CalStep st)const
    {
        switch (st)
        {
        case AcceleratMeterCal::Step_Start:
            for (auto &itr : m_cals)
            {
                if (itr.stat == 1)return false;
            }
            return true;
        case AcceleratMeterCal::Step_Finish:
            for (auto &itr : m_cals)
            {
                if (itr.stat != 1) return false;
            }
            return true;
        case AcceleratMeterCal::Step_Cancle:
            for (auto &itr : m_cals)
            {
                if (itr.stat == 1) return true;
            }
            return false;
        case AcceleratMeterCal::Step_WaitNext:
            return true;
        }
        return false;
    }
protected:
    QVector<CalStruct>::iterator orientStruct(detect_orientation_return oi)
    {
        for (auto itr = m_cals.begin(); itr != m_cals.end(); ++itr)
        {
            if (itr->oriente == oi)
                return itr;
        }
        return m_cals.end();
    }
    int rowCount(const QModelIndex &parent = QModelIndex()) const override
    {
        return m_cals.size();
    }
    QVariant data(const QModelIndex &index, int role)const override
    {
        if (Qt::DecorationRole == role)
            return qvgApp->mainPage()->getImageProviderUrl(m_cals[index.row()].icName);
        else if (Qt::CheckStateRole == role)
            return m_cals[index.row()].stat==2;
        else if (Qt::UserRole + 1 == role)
            return m_cals[index.row()].oriente;
        else if (Qt::UserRole + 2 == role)
            return m_cals[index.row()].boardCol;
        return QVariant();
    }
    QHash<int, QByteArray> roleNames(void) const override
    {
        static QHash<int, QByteArray> hash = { { Qt::DecorationRole ,"icName" },{ Qt::CheckStateRole, "finished" }
                ,{ Qt::UserRole + 1, "orient" }, { Qt::UserRole + 2, "boardCol" } };
        return hash;
    }
private:
    friend class SensorsMgr;
    QVector<CalStruct> m_cals;
};
/*****************************************************************************************
*AcceleratMeterCal
*****************************************************************************************/
AcceleratMeterCal::AcceleratMeterCal(SensorsMgr *p) : QObject(p)
, m_vehicle(nullptr), m_statModel(new QAccCalStatModel(this))
{
}

AcceleratMeterCal::~AcceleratMeterCal()
{
}

void AcceleratMeterCal::startCalibration(VGPlantInformation *v)
{
    if (auto veh = m_vehicle ? m_vehicle->DirectLink() : nullptr)
    {
        disconnect(veh, &VGVehicle::recvMavlink, this, &AcceleratMeterCal::prcsMavlink);
        disconnect(veh, &VGVehicle::mavCommandResult, this, &AcceleratMeterCal::_handleCommandAck);
    }
    m_vehicle = v;
    auto veh = v ? v->DirectLink() : nullptr;
    if (!veh)
        return;
    m_bStart = true;
    connect(veh, &VGVehicle::recvMavlink, this, &AcceleratMeterCal::prcsMavlink, Qt::UniqueConnection);
    connect(veh, &VGVehicle::mavCommandResult, this, &AcceleratMeterCal::_handleCommandAck, Qt::UniqueConnection);
    _setSensorTransmissionSpeed(true);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 6; j++) {
            const char* offsetParam = rgCompassParams[i][j];
            if (m_vehicle->paramModel()->Contains(offsetParam)) {
                m_rgSavedAccMetParams[i][j] = m_vehicle->paramModel()->Value(offsetParam);
            }
        }
    }
    if (m_vehicle)
        m_vehicle->sendCommand(MAV_CMD_PREFLIGHT_CALIBRATION, 0, 0, 0, 0, 1);

    m_statModel->SetStat(Step_Start);
    emit canStartChanged();
    emit canCancelChanged();
}

void AcceleratMeterCal::stopCalibration(void)
{
    _stopCalibration();
    m_statModel->SetStat(Step_Finish);
    emit canStartChanged();
    emit canFinishChanged();
    emit canCancelChanged();
}

void AcceleratMeterCal::cancelCalibration(void)
{
    _stopCalibration();
    // Put the original back
    for (int i=0; i<3; i++) {
        for (int j=0; j<6; j++) {
            const char* offsetParam = rgCompassParams[i][j];
            auto &val = m_rgSavedAccMetParams[i][j];
            if (val.isValid())
                m_vehicle->SetPlantParammeter(offsetParam, val);
        }
    }
    m_statModel->SetStat(Step_Cancle);
    emit canStartChanged();
    emit canFinishChanged();
    emit canCancelChanged();
}

QAbstractItemModel *AcceleratMeterCal::GetStatModel() const
{
    return m_statModel;
}

void AcceleratMeterCal::prcsMavlink(VGVehicle *v, const mavlink_message_t &message)
{
    switch (message.msgid)
    {
    case MAVLINK_MSG_ID_RAW_IMU:
        _handleMavlinkRawImu(message); break;
    default:
        break;
    }
}

bool AcceleratMeterCal::CanStart() const
{
    return m_bStart == false;
}

bool AcceleratMeterCal::CanFinish() const
{
    return m_bStart && m_statModel->CanDo(Step_Finish);
}

bool AcceleratMeterCal::CanCancel() const
{
    return m_bStart && m_statModel->CanDo(Step_Cancle);
}

void AcceleratMeterCal::_handleMavlinkRawImu(const mavlink_message_t &message)
{
    if (!m_bDetect) return;

    mavlink_raw_imu_t copyLastRawImu;
    mavlink_msg_raw_imu_decode(&message, &copyLastRawImu);
    int16_t xDelta = abs(m_lastX - copyLastRawImu.xacc);
    int16_t yDelta = abs(m_lastY - copyLastRawImu.yacc);
    int16_t zDelta = abs(m_lastZ - copyLastRawImu.zacc);

    m_lastX = copyLastRawImu.xacc;
    m_lastY = copyLastRawImu.yacc;
    m_lastZ = copyLastRawImu.zacc;
    bool bCheckOrient = false;
    auto ms = QDateTime::currentMSecsSinceEpoch();
    if (xDelta < 100 && yDelta < 100 && zDelta < 100)
    {
        if (ms - m_stillDetectTime > 1000)
            bCheckOrient = true;
    }
    else
    {
        m_stillDetectTime = ms;
    }

    if (!bCheckOrient) return;

#define rawImuOneG  800
#define rawImuNoGThreshold  200
    bool bCanFinish = m_statModel->CanDo(Step_Finish);
    if (m_lastX > rawImuOneG && abs(m_lastY) < rawImuNoGThreshold && abs(m_lastZ) < rawImuNoGThreshold)
        m_statModel->SetStat(Step_WaitNext, DETECT_ORIENTATION_TAIL_DOWN);        // [ g, 0, 0 ]
    else if (m_lastX < -rawImuOneG && abs(m_lastY) < rawImuNoGThreshold && abs(m_lastZ) < rawImuNoGThreshold)
        m_statModel->SetStat(Step_WaitNext, DETECT_ORIENTATION_NOSE_DOWN);        // [ -g, 0, 0 ]
    else if (m_lastY > rawImuOneG && abs(m_lastX) < rawImuNoGThreshold && abs(m_lastZ) < rawImuNoGThreshold) 
        m_statModel->SetStat(Step_WaitNext, DETECT_ORIENTATION_LEFT);        // [ 0, g, 0 ]
    else if (m_lastY < -rawImuOneG && abs(m_lastX) < rawImuNoGThreshold && abs(m_lastZ) < rawImuNoGThreshold)
        m_statModel->SetStat(Step_WaitNext, DETECT_ORIENTATION_RIGHT);        // [ 0, -g, 0 ]
    else if (m_lastZ > rawImuOneG && abs(m_lastX) < rawImuNoGThreshold && abs(m_lastY) < rawImuNoGThreshold)
        m_statModel->SetStat(Step_WaitNext, DETECT_ORIENTATION_UPSIDE_DOWN);        // [ 0, 0, g ]
    else if (m_lastZ < -rawImuOneG && abs(m_lastX) < rawImuNoGThreshold && abs(m_lastY) < rawImuNoGThreshold)
        m_statModel->SetStat(Step_WaitNext, DETECT_ORIENTATION_RIGHTSIDE_UP) ;        // [ 0, 0, -g ]

    if (bCanFinish != m_statModel->CanDo(Step_Finish))
        emit canFinishChanged();
}

void AcceleratMeterCal::_handleCommandAck(MAV_CMD cmd, bool bSuc)
{
    if (MAV_CMD_PREFLIGHT_CALIBRATION == cmd)
    {
        if (bSuc && m_bStart)
        {
            m_bDetect = true;
        }
        else if (bSuc && !m_bStart)
        {
            m_bDetect = false;
            if (auto v = m_vehicle ? m_vehicle->DirectLink() : nullptr)
            {
                disconnect(v, &VGVehicle::recvMavlink, this, &AcceleratMeterCal::prcsMavlink);
                disconnect(v, &VGVehicle::mavCommandResult, this, &AcceleratMeterCal::_handleCommandAck);
                m_vehicle = nullptr;
            }
        }
    }
}

void AcceleratMeterCal::_stopCalibration()
{
    if (m_vehicle)
        m_vehicle->sendCommand(MAV_CMD_PREFLIGHT_CALIBRATION);

    _setSensorTransmissionSpeed(false /* fast */);
    m_bStart = false;
}

void AcceleratMeterCal::_setSensorTransmissionSpeed(bool fast)
{
    m_vehicle->requestDataStream(MAV_DATA_STREAM_RAW_SENSORS, fast ? 10 : 2);
}