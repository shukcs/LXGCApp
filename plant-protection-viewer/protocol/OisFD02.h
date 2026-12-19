#ifndef __OSI_FD02_H__
#define __OSI_FD02_H__

#include <QObject>
#include <QMap>
class LinkInterface;
typedef struct __mavlink_optic_integrfd02_t mavlink_optic_integrfd02_t;
class OisFD02 : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool detail READ IsShowDetail WRITE SetShowDetail NOTIFY connectChanged)
    Q_PROPERTY(bool connect READ IsConnect NOTIFY connectChanged)
    Q_PROPERTY(QString stat1 READ GetStat1Tip NOTIFY stat1Changed)
    Q_PROPERTY(QString stat2 READ GetStat2Tip NOTIFY stat2Changed)
    Q_PROPERTY(QString stat3 READ GetStat3Tip NOTIFY stat3Changed)
    Q_PROPERTY(QString stat4 READ GetStat4Tip NOTIFY stat4Changed)
    Q_PROPERTY(QString stat5 READ GetStat5Tip NOTIFY stat5Changed)
    Q_PROPERTY(double latitude READ  GeLatitude   NOTIFY latitudeChanged)
    Q_PROPERTY(double longitude READ GetLongitude NOTIFY longitudeChanged)
    Q_PROPERTY(double altitude READ  GetAltitude  NOTIFY altitudeChanged)
    Q_PROPERTY(float velN   READ GetVelocityNorth   NOTIFY velNChanged)
    Q_PROPERTY(float velE   READ GetVelocityEast    NOTIFY velEChanged)
    Q_PROPERTY(float velG   READ GetVelocityGround  NOTIFY velGChanged)
    Q_PROPERTY(float roll   READ GetRoll    NOTIFY rollChanged)
    Q_PROPERTY(float pitch  READ GetPitch   NOTIFY pitchChanged)
    Q_PROPERTY(float yaw    READ GetYaw     NOTIFY yawChanged)
    //Q_PROPERTY(float accX   READ GetAccelerateX    NOTIFY accXChanged)
    //Q_PROPERTY(float accY   READ GetAccelerateY    NOTIFY accYChanged)
    //Q_PROPERTY(float accZ   READ GetAccelerateZ    NOTIFY accZChanged)
public:
    explicit OisFD02(QObject *p=nullptr);
    bool IsConnect()const;
    bool receiveBytes(LinkInterface *l, const void* rcv, int len);
    void clearBuff(LinkInterface *l);
protected:
    void timerEvent(QTimerEvent *e)override;
    void setWorkStat(uint8_t ws);
    QString GetStat1Tip()const;
    QString GetStat2Tip()const;
    QString GetStat3Tip()const;
    QString GetStat4Tip()const;
    QString GetStat5Tip()const;
    bool IsShowDetail()const;
    void SetShowDetail(bool);
    double GeLatitude()  const;
    double GetLongitude()const;
    double GetAltitude() const;
    float GetVelocityNorth()const;
    float GetVelocityEast()const;
    float GetVelocityGround()const;
    float GetRoll()const;
    float GetPitch()const;
    float GetYaw()const;
    //float GetAccelerateX()const;
    //float GetAccelerateY()const;
    //float GetAccelerateZ()const;

    void SetLatitude(int32_t v);
    void SetLongitude(int32_t v);
    void SetAltitude(float v);
    void setVelocityNorth(int16_t f);
    void setVelocityEast(int16_t f);
    void setVelocityGround(int16_t f);
    void setRoll(int16_t f);
    void setPitch(int16_t f);
    void setYaw(int16_t f);
signals:
    void detailChanged(bool b);
    void connectChanged(bool b);
    void stat1Changed();
    void stat2Changed();
    void stat3Changed();
    void stat4Changed();
    void stat5Changed();
    void latitudeChanged();
    void longitudeChanged();
    void altitudeChanged();
    void velNChanged();
    void velEChanged();
    void velGChanged();
    void rollChanged();
    void pitchChanged();
    void yawChanged();
    //void accXChanged();
    //void accYChanged();
    //void accZChanged();
private:
    bool _pickOPTIC_INTEGRFD02Protocol(QByteArray &rcv);
    void _processProtocal(const QByteArray &b);
private:
    int                     m_idTimer;
    int                     m_nNoDataCont;
    int64_t                 m_tmLst = 0;
    int32_t                 m_lat;
    int32_t                 m_lon;
    float                   m_alt;
    int16_t                 m_velN;
    int16_t                 m_velE;
    int16_t                 m_velG;
    int16_t                 m_roll;
    int16_t                 m_pitch;
    int16_t                 m_yaw;
    float                   m_accX;
    float                   m_accY;
    float                   m_accZ;
    uint8_t                 m_workStat=0;
    bool                    m_bDetail = true;
    QMap<LinkInterface*, QByteArray> m_buffs;
};

#endif // __OSI_FD02_H__
