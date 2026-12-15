#ifndef __OSI_FD02_H__
#define __OSI_FD02_H__

#include <QObject>
class LinkManager;
class LinkInterface;
typedef struct __mavlink_optic_integrfd02_t mavlink_optic_integrfd02_t;
class OisFD02 : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool detail READ IsShowDetail WRITE SetShowDetail NOTIFY connectChanged)
    Q_PROPERTY(bool connect READ IsConnect NOTIFY connectChanged)
    Q_PROPERTY(QString stat1 READ GetStat1Tip NOTIFY stat1hanged)
    Q_PROPERTY(QString stat2 READ GetStat2Tip NOTIFY stat2hanged)
    Q_PROPERTY(QString stat3 READ GetStat3Tip NOTIFY stat3hanged)
    Q_PROPERTY(QString stat4 READ GetStat4Tip NOTIFY stat4hanged)
    Q_PROPERTY(QString stat5 READ GetStat5Tip NOTIFY stat5hanged)
    Q_PROPERTY(double latitude READ  GeLatitude   NOTIFY latitudeChanged)
    Q_PROPERTY(double longitude READ GetLongitude NOTIFY longitudeChanged)
    Q_PROPERTY(double altitude READ  GetAltitude  NOTIFY altitudeChanged)
public:
    explicit OisFD02(LinkManager* linkMgr);
    bool IsConnect()const;
protected:
    void timerEvent(QTimerEvent *e)override;
    void receiveProtocal(LinkInterface *l, const QByteArray &b);
    void setWorkStat(uint8_t ws);
    QString GetStat1Tip()const;
    QString GetStat2Tip()const;
    QString GetStat3Tip()const;
    QString GetStat4Tip()const;
    QString GetStat5Tip()const;
    bool IsShowDetail()const;
    void SetShowDetail(bool);
    double GeLatitude()  const;
    void SetLatitude(double f);
    double GetLongitude()const;
    void SetLongitude(double f);
    double GetAltitude() const;
    void SetAltitude(double f);
signals:
    void detailChanged(bool b);
    void connectChanged(bool b);
    void stat1hanged();
    void stat2hanged();
    void stat3hanged();
    void stat4hanged();
    void stat5hanged();
    void latitudeChanged();
    void longitudeChanged();
    void altitudeChanged();
protected:
    LinkManager*            m_linkMgr;
    int                     m_idTimer;
    int                     m_nNoDataCont;
    int                     m_tmLst = 0;
    double                  m_lat;
    double                  m_lon;
    double                  m_alt;
    uint8_t                 m_workStat=0;
    bool                    m_bDetail = true;
};

#endif // __OSI_FD02_H__
