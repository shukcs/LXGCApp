#include "LinkManager.h"
#include <QList>
#include <QDebug>
#include <QDir>
#include <QSettings>
#include <QTimerEvent>
#include <MAVLinkProtocol.h>

#ifndef __ios__
#include "SerialPortInfo.h"
#endif

#include "UDPLink.h"
#include "LinkInterface.h"

#ifdef QGC_ENABLE_BLUETOOTH
#include "BluetoothLink.h"
#endif

#ifndef __ios__
#include "SerialLink.h"
#endif

Q_DECLARE_LOGGING_CATEGORY(LinkManagerLog)
Q_DECLARE_LOGGING_CATEGORY(LinkManagerVerboseLog)

#define ActiveLinkCheckTimeoutSecs 15 //< Amount of time to wait for a heatbeat. Keep in mind ArduPilot stack heartbeat is slow to come.
#define AutoconnectUpdateTimerMSecs 1000
#ifdef Q_OS_WIN
#define AutoconnectConnectDelayMSecs 6000
#else
#define AutoconnectConnectDelayMSecs 1000
#endif


LinkManager::LinkManager(QObject *parent) : QObject(parent), m_mavlinkChannelsUsedBitMask(0)
, m_tmLinkCheck(-1), m_mavlinkProtocol(NULL), m_bBleAutoLink(false)
, m_bCheckPx4(true), m_UAVRadioBaud(57600)
{
    m_mavlinkProtocol = new MAVLinkProtocol(this);
    m_tmLinkCheck = startTimer(AutoconnectUpdateTimerMSecs);
    connect(this, &LinkManager::_shutdown, this, &LinkManager::onShutdown);
    m_bOpenUdp = _readUdpLinkConfig();
    m_bOpenTcp = _readTcpLinkConfig();
    _readSerialConfig();
}

LinkManager::~LinkManager()
{
    while (m_linkCmds.count() > 0)
    {
        delete m_linkCmds.takeFirst();
    }
    delete m_mavlinkProtocol;
}

void LinkManager::_checkUdpLink()
{
    if (!m_bOpenUdp)
        return;

    for (LinkCommand *cmd : m_linkCmds)
    {
        if (cmd->type() == LinkCommand::TypeUdp && !cmd->isDisconnect())
            return;
    }

    auto udpConfig = LinkCommand::createSettings(LinkCommand::TypeUdp, this);
    udpConfig->connectLink();
    _addLink(udpConfig->link());
}

void LinkManager::_checkTcpLink()
{
    if (!m_bOpenTcp)
        return;

    for (LinkCommand *cmd : m_linkCmds)
    {
		if (cmd->type() == LinkCommand::TypeTcp)
		{
			static QSet<LinkCommand::Link_Stat> sRst = { LinkCommand::St_Connecting,  LinkCommand::St_Connected };
			if (sRst.contains(cmd->GetLinkStat()))
				return;
			cmd->deleteLater();
		}
    }

    if (auto config = LinkCommand::createSettings(LinkCommand::TypeTcp, this))
    {
        config->connectLink();
        _addLink(config->link());
    }
}

void LinkManager::_checkBleLink()
{
    if (!m_bBleAutoLink)
        return;

#ifdef QGC_ENABLE_BLUETOOTH
    for (auto cmd : _getLinkCmds(LinkCommand::TypeBluetooth))
    {
        if (!cmd->getName().isEmpty())
            cmd->connectLink();
    }
#endif
}

bool LinkManager::_readUdpLinkConfig() const
{
    if (QSettings *st = Application::Instance()->GetSettings())
    {
        st->beginGroup("udpLinkConfig");
        bool bOpen = st->value("open", Application::Instance()->IsPcApp()).toBool();
        st->endGroup();
        return bOpen;
    }
    return Application::Instance()->IsPcApp();
}

void LinkManager::_writeUdpLinkConfig()
{
    if (QSettings *st = Application::Instance()->GetSettings())
    {
        st->beginGroup("udpLinkConfig");
        st->setValue("open", m_bOpenUdp);
        st->endGroup();
    }
}

bool LinkManager::_readTcpLinkConfig() const
{
    if (QSettings *st = Application::Instance()->GetSettings())
    {
        st->beginGroup("TcpLinkConfig");
        bool bOpen = st->value("open", Application::Instance()->IsPcApp()).toBool();
        st->endGroup();
        return bOpen;
    }
    return Application::Instance()->IsPcApp();
}

void LinkManager::_writeTcpLinkConfig()
{
    if (QSettings *st = Application::Instance()->GetSettings())
    {
        st->beginGroup("tcpLinkConfig");
        st->setValue("open", m_bOpenTcp);
        st->endGroup();
    }
}

void LinkManager::_readSerialConfig()
{
    if (QSettings *st = Application::Instance()->GetSettings())
    {
        st->beginGroup("serialConfig");
        for (auto itr : st->allKeys())
        {
            m_serialsBaut[itr] = st->value(itr).toInt();
        }
        st->endGroup();
    }
}

void LinkManager::_updateSerialLinks(QStringList &currentPorts)
{
    for (const SerialPortInfo portInfo : SerialPortInfo::availablePorts())
    {
        currentPorts << portInfo.systemLocation();
        SerialPortInfo::BoardType_t boardType = portInfo.boardType();

        if (boardType != SerialPortInfo::BoardTypeUnknown)
        {
            if (portInfo.isBootloader())
                continue;
#ifndef __android__
            if (portInfo.boardTypeGPS())
                continue;
#endif
            if (auto c = _autoconnectCommandOfName(portInfo.systemLocation()))
            {
                if (c->isDisconnect())
                {
                    c->connectLink();
                    _addLink(c->link(), true);
                }
                continue;
            }

            if (!m_autoconnectWaitList.contains(portInfo.systemLocation()))
            {
                m_autoconnectWaitList[portInfo.systemLocation()] = 1;
                continue;
            }

            if (++m_autoconnectWaitList[portInfo.systemLocation()] * AutoconnectUpdateTimerMSecs > AutoconnectConnectDelayMSecs)
            {
                SerialCommand *pSerialCmd = NULL;
                m_autoconnectWaitList.remove(portInfo.systemLocation());
                switch (boardType)
                {
                case SerialPortInfo::BoardTypePX4FMUV1:
                case SerialPortInfo::BoardTypePX4FMUV2:
                case SerialPortInfo::BoardTypePX4FMUV4:
                case SerialPortInfo::BoardTypePixhawk:
                    pSerialCmd = new SerialCommand(this);
                    pSerialCmd->setUsbDirect(true);
                    break;
                case SerialPortInfo::BoardTypePX4Flow:
                    pSerialCmd = new SerialCommand();
                    break;
                case SerialPortInfo::BoardTypeSiKRadio:
                    pSerialCmd = new SerialCommand(this);
                    pSerialCmd->setStopBits(1);
                    pSerialCmd->setFlowControl(0);
                    pSerialCmd->setDataBits(8);
                    pSerialCmd->setParity(0);
                    break;
                default:
                    qWarning() << "Internal error";
                    continue;
                }

                if (pSerialCmd)
                {
                    auto itr = m_serialsBaut.find(SerialCommand::cleanPortDisplayname(portInfo.systemLocation()));
                    if (itr != m_serialsBaut.end())
                        pSerialCmd->setBaud(itr.value());
                    else if (boardType == SerialPortInfo::BoardTypeSiKRadio)
                        pSerialCmd->setBaud(m_UAVRadioBaud);
                    else
                        pSerialCmd->setBaud(115200);

                    pSerialCmd->setName(portInfo.systemLocation());
                    connect(pSerialCmd, &QObject::destroyed, this, &LinkManager::onLinkDistroied);
                    connect(pSerialCmd, &SerialCommand::baudChanged, this, [=] { _updateBaut(SerialCommand::cleanPortDisplayname(pSerialCmd->getName()), pSerialCmd->baud()); });
                    pSerialCmd->connectLink();
                    _addLink(pSerialCmd->link(), true);
                }
            }
        }
    }
}

void LinkManager::_addLink(LinkInterface *link, bool bAutoSerials)
{
    if (!link || !link->getLinkCommand())
        return;

    if (!containsLink(link))
    {
        _addCmd(link->getLinkCommand(), bAutoSerials);
        int i = 0;
        for (; i<32; i++)
        {
            if (!(m_mavlinkChannelsUsedBitMask & (1 << i)))
            {
                mavlink_reset_channel_status(i);
                link->_setMavlinkChannel(i);
                m_mavlinkChannelsUsedBitMask |= i << i;
                break;
            }
        }

        if (i >= 32)
            qWarning() << "Ran out of mavlink channels";
    }

    connect(link, &LinkInterface::bytesReceived, m_mavlinkProtocol, &MAVLinkProtocol::receiveBytes, Qt::UniqueConnection);
    connect(link, &LinkInterface::communicationError, this, &LinkManager::communicationError, Qt::UniqueConnection);
    if (link->linkType() == LinkCommand::TypeSerial)
        connect((SerialLink*)link, &SerialLink::oisFD02Protocol, this, &LinkManager::oisFD02Protocol, Qt::UniqueConnection);
    m_mavlinkProtocol->resetMetadataForLink(link);
}
 
void LinkManager::_addCmd(LinkCommand *cmd, bool bAutoSerials)
{
    if (!bAutoSerials && !m_linkCmds.contains(cmd))
    {
        m_linkCmds.append(cmd);
        connect(cmd, &QObject::destroyed, this, [=](QObject *obj) {
            m_linkCmds.removeAll((LinkCommand*)obj);
        });
    }
    else if (bAutoSerials && !m_serialCmds.contains((SerialCommand*)cmd))
    {
        m_serialCmds.append((SerialCommand*)cmd);
    }
}

void LinkManager::DeleteLink(LinkInterface *link)
{
    LinkCommand *cmd = link ? link->getLinkCommand() : NULL;
    static QSet<LinkCommand::LinkType> sDefualtCmd = { LinkCommand::TypeUdp, LinkCommand::TypeTcp };
    if (!cmd || sDefualtCmd.contains(cmd->type()))
        return;

    if (m_linkCmds.removeAll(cmd) + m_serialCmds.removeAll((SerialCommand*)cmd) < 1)
        return;

    m_mavlinkChannelsUsedBitMask &= ~(1 << link->getMavlinkChannel());
    cmd->deleteLater();
}

bool LinkManager::IsBleAutotLink() const
{
    return m_bBleAutoLink;
}

void LinkManager::SetBleAutotLink(bool b)
{
    if (m_bBleAutoLink == b)
        return;

    m_bBleAutoLink = b;
    emit bleAutotLinkChanged();
}

void LinkManager::_updateBaut(const QString &serialName, int baud)
{
    auto itr = m_serialsBaut.find(serialName);
    if (itr == m_serialsBaut.end() || itr.value() != baud)
    {
        m_serialsBaut[serialName] = baud;
        if (QSettings *st = Application::Instance()->GetSettings())
        {
            st->beginGroup("serialConfig");
            st->setValue(serialName, baud);
            st->endGroup();
        }
    }
}

void LinkManager::onShutdown(const QList<LinkCommand*> &cmds)
{
    for (LinkCommand *itr : cmds)
    {
        DeleteLink(itr->link());
    }
}

void LinkManager::onCommandDeleted(LinkInterface *link)
{
    LinkCommand *cmd = link->getLinkCommand();
    if (!link || !cmd || !m_linkCmds.contains(cmd) || !cmd->link())
        return;

    m_mavlinkChannelsUsedBitMask &= ~(1 << link->getMavlinkChannel());
    m_linkCmds.removeAll(cmd);
    if (m_serialCmds.contains((SerialCommand*)cmd))
        m_serialCmds.removeAll((SerialCommand*)cmd);
}

void LinkManager::onLinkDistroied()
{
    auto s = (SerialCommand*)sender();
    m_serialCmds.removeAll(s);
}

#ifndef __ios__
SerialCommand* LinkManager::_autoconnectCommandOfName(const QString& portName)
{
    QString searchPort = portName.trimmed();
    for (SerialCommand *cmd: m_serialCmds)
    {
        if (cmd && cmd->getName() == searchPort)
        {
            return cmd;
        }
    }
    return nullptr;
}
#endif

void LinkManager::_updateAutoConnectLinks(void)
{
    _checkUdpLink();
    _checkTcpLink();
#ifndef __ios__
    QStringList currentPorts;
    if (m_bCheckPx4)
        _updateSerialLinks(currentPorts);

    _checkBleLink();
    for (SerialCommand *linkCmd : m_serialCmds)
    {
        if (!linkCmd)
            continue;

        if (!currentPorts.contains(linkCmd->getName()))
        {
            if (linkCmd->isConnect() && linkCmd->link()->IsActive())
                continue;

            DeleteLink(linkCmd->link());
        }
    }
#endif // !__ios__
}

QStringList LinkManager::linkTypeStrings(void) const
{
    //-- Must follow same order as enum LinkType in LinkCommand.h
    static QStringList list;
    if(!list.size())
    {
#ifndef __ios__
        list += tr("Serial");
#endif
        list += tr("UDP");
        //list += "TCP";
#ifdef QGC_ENABLE_BLUETOOTH
        list += tr("BlueTooth");
#endif
    }
    return list;
}

void LinkManager::_updateSerialPorts()
{
    m_commPortDisplayList.clear();
#ifndef __ios__
    QList<QSerialPortInfo> portList = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : portList)
    {
        m_commPortDisplayList += SerialCommand::cleanPortDisplayname(info.systemLocation().trimmed());
    }
    emit commPortsChanged();
#endif
}

QStringList LinkManager::serialPorts(void)
{
    return m_commPortDisplayList;
}

bool LinkManager::containsLink(LinkInterface *link)const
{
    if (!link)
        return false;
    for (LinkCommand *itr : m_linkCmds)
    {
        if (itr->link() == link)
            return true;
    }
    for (LinkCommand *itr : m_serialCmds)
    {
        if (itr->link() == link)
            return true;
    }
    return false;
}

QStringList LinkManager::serialBaudRates(void)
{
#ifdef __ios__
    QStringList foo;
    return foo;
#else
    return SerialCommand::supportedBaudRates();
#endif
}

LinkCommand *LinkManager::createLinkCmd(int tp)
{
    if(tp == LinkCommand::TypeSerial)
        _updateSerialPorts();

    return LinkCommand::createSettings(tp, this);
}

void LinkManager::endCreateLinkCmd(LinkCommand *cmd, bool bLink)
{
    if (!cmd)
        return;

    if (!bLink || (isLinked(cmd->getName(), cmd->type()) && !m_linkCmds.contains(cmd)))
    {
        cmd->deleteLater();
        return;
    }

    cmd->connectLink();
    _addLink(cmd->link());
}

void LinkManager::setBautSerial(const QString &name, int baut)
{
    if (name.isEmpty() || baut < 1)
        return;
    for (auto itr : m_serialCmds)
    {
        if (itr && SerialCommand::cleanPortDisplayname(itr->getName())==name)
        {
            itr->setBaud(baut);
            return;
        }
    }
    _updateBaut(name, baut);
}

bool LinkManager::isLinked(const QString &name, int tp)
{
    for (LinkCommand *itr : m_linkCmds)
    {
        if (itr->type() == tp && itr->getName() == name)
            return itr->isConnect();
    }

    return false;
}

int LinkManager::serialBautIndex(const QString &name)
{
    auto itr = m_serialsBaut.find(name);
    auto baud = itr == m_serialsBaut.end() ? 57600 : itr.value();
    return serialBaudRates().indexOf(QString::number(baud));
}

void LinkManager::shutdown(int tp)
{
    emit _shutdown(_getLinkCmds((LinkCommand::LinkType)tp));
}

bool LinkManager::IsAutoLinkPX4() const
{
    return m_bCheckPx4;
}

void LinkManager::SetAutoLinkPX4(bool b)
{
    if (m_bCheckPx4 != b)
    {
        m_bCheckPx4 = b;
        emit autoLinkPX4Changed();
    }
}

QList<LinkCommand *> LinkManager::_getLinkCmds(LinkCommand::LinkType tp)
{
    if (tp == LinkCommand::TypeLast)
        return m_linkCmds;

    QList<LinkCommand *> ret;
    for (LinkCommand *itr : m_linkCmds)
    {
        if (itr->type() == tp)
            ret << itr;
    }
    return ret;
}

void LinkManager::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_tmLinkCheck)
    {
        _updateAutoConnectLinks();
        _updateSerialPorts();
        return;
    }
    QObject::timerEvent(e);
}

bool LinkManager::isAutoconnectLink(LinkCommand *cmd)const
{
    if (!cmd || cmd->type() != LinkCommand::TypeSerial)
        return false;

    return m_serialCmds.contains((SerialCommand*)cmd);
}

MAVLinkProtocol * LinkManager::getMavlinkProtocol() const
{
    return m_mavlinkProtocol;
}

void LinkManager::setUAVRadioBaud(long baud)
{
    m_UAVRadioBaud = baud;
}

bool LinkManager::IsOpenUdp() const
{
    return m_bOpenUdp;
}

void LinkManager::SetOpenUdp(bool b)
{
    if (m_bOpenUdp == b)
        return;

    m_bOpenUdp = b;
    emit openUdpChanged(b);
    _writeUdpLinkConfig();
}

bool LinkManager::IsOpenTcp() const
{
    return m_bOpenTcp;
}

void LinkManager::SetOpenTcp(bool b)
{
    if (m_bOpenTcp == b)
        return;

    m_bOpenTcp = b;
    emit openTcpChanged(b);
    _writeTcpLinkConfig();
}

QList<LinkCommand *> LinkManager::linkCmds() const
{
    return m_linkCmds;
}

bool LinkManager::IsBleAvailable(void)const
{
#ifdef QGC_ENABLE_BLUETOOTH
    return BluetoothCommand::IsBluetoothAvailable();
#else
    return false;
#endif
}
