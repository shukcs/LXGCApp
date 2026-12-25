#include "LinkCommand.h"
#ifndef __ios__
#include "SerialLink.h"
#endif
#include "UDPLink.h"
#include "TCPLink.h"
#ifdef QGC_ENABLE_BLUETOOTH
#include "BluetoothLink.h"
#endif

#define LINK_SETTING_ROOT "LinkCommand"

LinkCommand::LinkCommand(QObject *p):QObject(p), m_link(NULL)
, m_autoConnect(false), m_stLink(St_Disconnected)
{
    delete m_link;
}

void LinkCommand::onLinkConnected(bool b)
{
    SetLinkStat(b ? St_Connected : St_Disconnected);
}

LinkCommand::~LinkCommand()
{
    delete m_link;
}

LinkInterface* LinkCommand::link(void)
{
    return m_link;
}


LinkCommand::Link_Stat LinkCommand::GetLinkStat() const
{
    return m_stLink;
}


void LinkCommand::SetLinkStat(Link_Stat st)
{
    if (st != m_stLink)
    {
        m_stLink = st;
        emit connectedChanged();
    }
}

void LinkCommand::connectLink()
{
    if (!m_link)
    {
        if (m_link = CreateLink())
        {
            connect(m_link, &LinkInterface::linkConnected, this, &LinkCommand::onLinkConnected);
            connect(m_link, &LinkInterface::destroyed, this, [=]{
                m_link = nullptr;
                SetLinkStat(St_Disconnected);
            });
        }
    }
    else
    {
        m_link->_disconnect();
    }

    if (m_link)
    {
        SetLinkStat(St_Connecting);
        m_link->_connect();
    }
}

void LinkCommand::disconnectLink()
{
    if (m_link)
    {
        SetAutoConnect(false);
        m_link->_disconnect();
    }
}

LinkCommand *LinkCommand::createSettings(int type, QObject *p)
{
    switch(type)
    {
    case LinkCommand::TypeTcp:
        return new TCPCommand(p);
#ifdef QGC_ENABLE_BLUETOOTH
    case LinkCommand::TypeBluetooth:
        return new BluetoothCommand(p);
#endif
    case LinkCommand::TypeUdp:
        static UDPCommand *ret = new UDPCommand(p);
        return ret;
    }
    return nullptr;
}

bool LinkCommand::IsAutoConnect() const
{
    return m_autoConnect;
}

void LinkCommand::SetAutoConnect(bool autoc /*= true*/)
{
    m_autoConnect = autoc;
    emit autoConnectChanged();
}

bool LinkCommand::isConnect() const
{
    return m_stLink == St_Connected;
}

bool LinkCommand::isDisconnect() const
{
    return m_stLink == St_Disconnected;
}

bool LinkCommand::containsLink(LinkInterface *l)const
{
    return m_link == l;
}