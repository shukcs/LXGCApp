#ifndef UDPLINK_H
#define UDPLINK_H

#include <QString>
#include <QHostAddress>
#include <QList>

#if defined(QGC_ZEROCONF_ENABLED)
#include <dns_sd.h>
#endif

#include "LinkCommand.h"
#include "LinkInterface.h"
#include "vgcomm_global.h"

class  QUdpSocket;
class  QThread;
class  LinkManager;
class UDPLink;
class VGCOMMSHARED_EXPORT UDPCommand : public LinkCommand
{
    Q_OBJECT

    Q_PROPERTY(QString   host   READ GetHost  NOTIFY hostChanged)
    Q_PROPERTY(quint16   localPort   READ localPort  NOTIFY localPortChanged)
public:
    UDPCommand(QObject *p);
    ~UDPCommand();

    quint16 localPort()const;
    void setLocalPort   (quint16 port);
    QString GetHost()const;
    bool IsValid()const;

    Q_INVOKABLE void setHost(const QString &host, uint16_t port);

    void        loadSettings    (const QString& root);
    void        saveSettings    (const QString& root);
    void        updateSettings();
    LinkType    type()const;
    QString getName()const;
    void setName(const QString &s);

    void sendDatagram(const QHostAddress&a, uint16_t p, const void *buff, int len);
    void connectLink()override;
protected:
    LinkInterface *CreateLink();
signals:
    void localPortChanged(quint16 port);
    void hostChanged(const QString &host);
    void udpLinkAdd(LinkInterface *);
private:
    void readBytes();
    void _registerZeroconf(uint16_t port, const std::string& regType);
    void _deregisterZeroconf();
    UDPLink *linkOf(const QHostAddress &addr, quint16 port);
private:
#if defined(QGC_ZEROCONF_ENABLED)
    DNSServiceRef  _dnssServiceRef;
#endif
    QUdpSocket          *m_socket;
    QThread             *m_thread;
    QString             m_hostName;         ///< Exposed to QML
    quint16             m_localPort;
    QList<UDPLink*>     m_links;
};

class VGCOMMSHARED_EXPORT UDPLink : public LinkInterface
{
    Q_OBJECT
public:
    ~UDPLink();
    void requestReset() { }
    bool isConnected() const;

    // Extensive statistics for scientific purposes
    qint64 getConnectionSpeed() const override;
    void reset()override;
    void writeBytes(const void *buff, int len) override;
    void rcvd(const QByteArray &arr);
protected:
    void timerEvent(QTimerEvent *event)override;
signals:
    void newSender(LinkInterface *link);
private:
    // Links are only created/destroyed by LinkManager so constructor/destructor is not public
    UDPLink(UDPCommand* config, const QHostAddress &a, uint16_t p);

    virtual bool _connect(void);
    virtual void _disconnect(void);

    bool _hardwareConnect();
    void _restartConnection();

    UDPCommand * udpCommand()const;
private:
    friend class UDPCommand;
    int                 m_timerId;
    QHostAddress        m_rcvHost;
    quint16             m_rcvPort;         ///< ("host", port)
    int64_t             m_tmLastRcv;
};

#endif // UDPLINK_H
