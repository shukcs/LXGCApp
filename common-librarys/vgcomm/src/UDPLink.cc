#include <QtGlobal>
#if QT_VERSION > 0x050401
#define UDP_BROKEN_SIGNAL 1
#else
#define UDP_BROKEN_SIGNAL 0
#endif

#define QGC_UDP_LOCAL_PORT 14550

#include <QTimer>
#include <QList>
#include <QDebug>
#include <QNetworkProxy>
#include <QNetworkInterface>
#include <iostream>
#include <QUdpSocket>

#include "UDPLink.h"
#include "base.h"
#include <QHostInfo>
#include <QSettings>
#include <QThread>
#include <QDateTime>
#include <QTimerEvent>

#define REMOVE_GONE_HOSTS 0

static const char* kZeroconfRegistration = "_qgroundcontrol._udp";

static bool is_ip(const QString& address)
{
    int a,b,c,d;
    if (sscanf(address.toStdString().c_str(), "%d.%d.%d.%d", &a, &b, &c, &d) != 4
            && strcmp("::1", address.toStdString().c_str())) {
        return false;
    } else {
        return true;
    }
}

static QString get_ip_address(const QString& address)
{
    if(is_ip(address))
        return address;
    // Need to look it up
    QHostInfo info = QHostInfo::fromName(address);
    if (info.error() == QHostInfo::NoError)
    {
        QList<QHostAddress> hostAddresses = info.addresses();
        QHostAddress address;
        for (int i = 0; i < hostAddresses.size(); i++)
        {
            // Exclude all IPv6 addresses
            if (!hostAddresses.at(i).toString().contains(":"))
            {
                return hostAddresses.at(i).toString();
            }
        }
    }
    return QString("");
}

UDPLink::UDPLink(UDPCommand* cmd, const QHostAddress &a, uint16_t p) :LinkInterface(cmd)
, m_timerId(-1), m_rcvHost(a), m_rcvPort(p)
{
}

UDPLink::~UDPLink()
{
    _disconnect();
}

void UDPLink::_restartConnection()
{
    if(this->isConnected())
    {
        _disconnect();
        _connect();
    }
}

void UDPLink::writeBytes(const void *buff, int len)
{
    if (!buff && len > 0)
    {
        if (auto udp = udpCommand())
            udp->sendDatagram(m_rcvHost, m_rcvPort, buff, len);
    }
}

void UDPLink::rcvd(const QByteArray &arr)
{
    m_tmLastRcv = QDateTime::currentMSecsSinceEpoch();
    emit bytesReceived(this, arr);
}

UDPCommand *UDPLink::udpCommand() const
{
    return qobject_cast<UDPCommand *>(getLinkCommand());
}

void UDPLink::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_timerId)
        writeBytes("$QGC\r\n", 6);
    else
        LinkInterface::timerEvent(e);
}

void UDPLink::_disconnect(void)
{
}

bool UDPLink::_connect(void)
{
    return true;
}

bool UDPLink::_hardwareConnect()
{
    return false;
}

/**
 * @brief Check if connection is active.
 *
 * @return True if link is connected, false otherwise.
 **/
bool UDPLink::isConnected() const
{
    return QDateTime::currentMSecsSinceEpoch()-m_tmLastRcv < 2000;
}

qint64 UDPLink::getConnectionSpeed() const
{
    return 54000000; // 54 Mbit
}

void UDPLink::reset()
{
}
//--------------------------------------------------------------------------
//-- UDPCommand
//--------------------------------------------------------------------------
UDPCommand::UDPCommand(QObject *p) : LinkCommand(p)
, m_socket(NULL), m_thread(new QThread)
#if defined(QGC_ZEROCONF_ENABLED)
, _dnssServiceRef(NULL)
#endif
{
    loadSettings("udpLinkConfig");
    moveToThread(m_thread);
    m_thread->start(QThread::NormalPriority);
}

UDPCommand::~UDPCommand()
{
    disconnectLink();
    qDeleteAll(m_links);
}

LinkCommand::LinkType UDPCommand::type()const
{
    return LinkCommand::TypeUdp;
}

QString UDPCommand::getName() const
{
    return QString("%1:%2").arg(m_hostName).arg(m_localPort);
}

void UDPCommand::setName(const QString &)
{
}

void UDPCommand::sendDatagram(const QHostAddress&a, uint16_t p, const void *buff, int len)
{
    if (m_socket)
        m_socket->writeDatagram((const char*)buff, len, a, p);
}

LinkInterface * UDPCommand::CreateLink()
{
    return nullptr;
}

void UDPCommand::connectLink()
{
    if (!IsValid())
        return;

    if (m_socket)
    {
        m_socket->deleteLater();
        m_socket = nullptr;
    }
    m_socket = new QUdpSocket();
    m_socket->setProxy(QNetworkProxy::NoProxy);
    if (m_socket->bind(QHostAddress(m_hostName), m_localPort, QAbstractSocket::ReuseAddressHint | QUdpSocket::ShareAddress))
    {
        //-- Make sure we have a large enough IO buffers
#ifdef __mobile
        m_socket->setSocketOption(QAbstractSocket::SendBufferSizeSocketOption, 64 * 1024);
        m_socket->setSocketOption(QAbstractSocket::ReceiveBufferSizeSocketOption, 128 * 1024);
#else
        m_socket->setSocketOption(QAbstractSocket::SendBufferSizeSocketOption, 256 * 1024);
        m_socket->setSocketOption(QAbstractSocket::ReceiveBufferSizeSocketOption, 512 * 1024);
#endif
        _registerZeroconf(m_localPort, kZeroconfRegistration);
        //-- Connect signal if this version of Qt is not broken

        connect(m_socket, &QUdpSocket::readyRead, this, &UDPCommand::readBytes);
        SetLinkStat(LinkCommand::St_Connected);
    }
}

void UDPCommand::setHost(const QString &host, uint16_t port)
{
    if (host == m_hostName && port == m_localPort)
        return;

    m_hostName = host;
    m_localPort = port;
    saveSettings("udpLinkConfig");
    emit hostChanged(host);
    emit localPortChanged(port);
    emit nameChanged(getName());
    if (m_link)
        m_link->reset();
}

quint16 UDPCommand::localPort() const
{
    return m_localPort;
}

void UDPCommand::setLocalPort(quint16 port)
{
    m_localPort = port;
}

QString UDPCommand::GetHost() const
{
    return m_hostName;
}

bool UDPCommand::IsValid() const
{
    return m_localPort > 0 && !m_hostName.isEmpty();
}

void UDPCommand::saveSettings(const QString& root)
{
    if (QSettings *settings = Application::Instance()->GetSettings())
    {
        settings->beginGroup(root);
        settings->setValue("localPort", m_localPort);
        settings->setValue("ip", m_hostName);
        settings->endGroup();
    }
}

void UDPCommand::loadSettings(const QString& root)
{
    if (QSettings *settings = Application::Instance()->GetSettings())
    {
        settings->beginGroup(root);
        m_localPort = (quint16)settings->value("localPort", QGC_UDP_LOCAL_PORT).toUInt();
        m_hostName = settings->value("ip", "0.0.0.0").toString();
        settings->endGroup();
    }
}

void UDPCommand::updateSettings()
{
    if (UDPLink* ulink = dynamic_cast<UDPLink*>(m_link))
        ulink->_restartConnection();
}

void UDPCommand::readBytes()
{ 
    while (m_socket->hasPendingDatagrams())
    {
        QByteArray datagram;
        datagram.resize(m_socket->pendingDatagramSize());
        QHostAddress sender;
        quint16 senderPort;
        auto len = m_socket->readDatagram(datagram.data(), datagram.size(), &sender, &senderPort);
        if (auto link = linkOf(sender, senderPort))
        {
            link->rcvd(datagram);
            return;
        }

        if (auto link = new UDPLink(this, sender, senderPort))
        {
            emit udpLinkAdd(link);
            m_links << link;
            link->rcvd(datagram);
        }
    }
}

void UDPCommand::_registerZeroconf(uint16_t port, const std::string &regType)
{
#if defined(QGC_ZEROCONF_ENABLED)
    DNSServiceErrorType result = DNSServiceRegister(&_dnssServiceRef, 0, 0, 0,
        regType.c_str(),
        NULL,
        NULL,
        htons(port),
        0,
        NULL,
        NULL,
        NULL);
    if (result != kDNSServiceErr_NoError)
        _dnssServiceRef = nullptr;
#else
    Q_UNUSED(port);
    Q_UNUSED(regType);
#endif
}

void UDPCommand::_deregisterZeroconf()
{
#if defined(QGC_ZEROCONF_ENABLED)
    if (_dnssServiceRef)
    {
        DNSServiceRefDeallocate(_dnssServiceRef);
        _dnssServiceRef = nullptr;
    }
#endif
}

UDPLink* UDPCommand::linkOf(const QHostAddress &addr, quint16 port)
{
    for (auto itr : m_links)
    {
        if (itr->m_rcvHost == addr && itr->m_rcvPort == port)
            return itr;
    }
    return nullptr;
}
