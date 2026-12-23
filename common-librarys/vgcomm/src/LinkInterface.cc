#include "LinkInterface.h"
#include "LinkCommand.h"
#include <QDateTime>
#include <QDebug>

/*////////////////////////////////////////////////////////////////////////////////
* LinkInterface
*/////////////////////////////////////////////////////////////////////////////////
LinkInterface::LinkInterface(LinkCommand *cmd) : QObject(cmd), m_bSetMavCh(false)
, m_active(false), m_nMavCh(0), m_protocol(Unknow)
{
	qRegisterMetaType<LinkInterface *>("LinkInterface*");
}

LinkInterface::~LinkInterface()
{
    if (m_protocol == MavLink)
        emit mavChannelUnused(m_nMavCh);
}

bool LinkInterface::IsActive(void) const
{
    return m_active;
}

void LinkInterface::SetActive(bool active)
{
    m_active = active;
}

LinkCommand *LinkInterface::getLinkCommand() const
{
    return dynamic_cast<LinkCommand*>(parent());
}

QString LinkInterface::devName() const
{
    if (LinkCommand *cmd = dynamic_cast<LinkCommand*>(parent()))
        return cmd->getName();

    return QString();
}

void LinkInterface::setTarget(uint8_t sysId, uint8_t cmptId)
{
    m_tSysId = sysId;
    m_tCmptId = cmptId;
}

uint8_t LinkInterface::targetSystemId() const
{
    return  m_tSysId;
}

uint8_t LinkInterface::targetComponentId() const
{
    return m_tCmptId;
}

void LinkInterface::reset()
{
    _disconnect();
    _connect();
}

void LinkInterface::setProtocol(ProtocolType t)
{
    if (m_protocol != t)
    {
        if (t != MavLink)
            emit mavChannelUnused(m_nMavCh);
        m_protocol = t;
        if (auto c = m_protocol > 0 ? getLinkCommand() : nullptr)
            c->SetLinkStat(LinkCommand::St_Connected);
    }
}

LinkInterface::ProtocolType LinkInterface::getProtocol() const
{
    return m_protocol;
}

bool LinkInterface::isLogReplay(void) const
{
    return false;
}

uint8_t LinkInterface::getMavlinkChannel(void) const
{
    if (!m_bSetMavCh)
        qWarning() << "Call to LinkInterface::mavlinkChannel with _mavlinkChannelSet == false";

    return m_nMavCh;
}

int LinkInterface::linkType() const
{
	if (LinkCommand *lc = getLinkCommand())
		return lc->type();

	return LinkCommand::TypeLast;
}

/// Sets the mavlink channel to use for this link
void LinkInterface::_setMavlinkChannel(uint8_t channel)
{
    if (m_bSetMavCh)
        qWarning() << "Mavlink channel set multiple times";

    m_bSetMavCh = true;
    m_nMavCh = channel;
}
