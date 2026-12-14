#ifndef __OSI_FD02_H__
#define __OSI_FD02_H__

#include <QObject>
class LinkManager;
class LinkInterface;
typedef struct __mavlink_optic_integrfd02_t mavlink_optic_integrfd02_t;
class OisFD02 : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool connect READ IsConnect NOTIFY connectChanged)
public:
    explicit OisFD02(LinkManager* linkMgr);
    bool IsConnect()const;
protected:
    void timerEvent(QTimerEvent *e)override;
    void receiveProtocal(LinkInterface *l, const QByteArray &b);
signals:
    void connectChanged(bool b);
protected:
    LinkManager*            m_linkMgr;
    int                     m_idTimer;
    int                     m_nNoDataCont;
};

#endif // __OSI_FD02_H__
