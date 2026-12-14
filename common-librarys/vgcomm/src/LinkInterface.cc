#include "LinkInterface.h"
#include "LinkCommand.h"
#include <QDateTime>
#include <QDebug>

//----------------------------------------------------------------------
// FD02(EB 90)帧校验算法候选
//   目的: 一次性把常见 CRC16 全试一遍, 命中时打日志, 便于确认实际算法。
//   参数来自 CRC 目录(reveng): poly 为正常形式, refin=true 的算法 refout 也为
//   true, 所以这里不需要再做输出反射; xorout 直接异或到结果上。
//----------------------------------------------------------------------
struct Crc16Spec
{
    quint16     poly;
    quint16     init;
    bool        refin;
    quint16     xorout;
};

static const QVector<Crc16Spec> kCrc16Specs = {
    ///多项式   初值    反射  结果异或
    {  0x8005, 0xFFFF, true,  0x0000 },  // 原实现
    {  0x8005, 0x0000, true,  0x0000 },
    {  0x8005, 0xFFFF, true,  0xFFFF },
    {  0x8005, 0x0000, true,  0xFFFF },
    {  0x1021, 0xFFFF, false, 0x0000 },  // = qChecksum Iso3309
    {  0x1021, 0x0000, false, 0x0000 },  // = qChecksum ItuV41
    {  0x1021, 0x1D0F, false, 0x0000 },
    {  0x1021, 0xFFFF, false, 0xFFFF },
    {  0x1021, 0xFFFF, true,  0xFFFF },
    {  0x1021, 0x0000, true,  0x0000 },
    {  0x3D65, 0x0000, true,  0xFFFF },
    {  0x8BB7, 0x0000, false, 0x0000 },
};

static quint16 reflect16(quint16 v)
{
    quint16 r = 0;
    for (int i = 0; i < 16; ++i)
    {
        if (v & 1)
            r |= (quint16)(1 << (15 - i));
        v >>= 1;
    }
    return r;
}
/*////////////////////////////////////////////////////////////////////////////////
LinkInterface
*/////////////////////////////////////////////////////////////////////////////////
LinkInterface::LinkInterface(LinkCommand *cmd) :
QObject(cmd), m_bDecodedMavlink(false)
, m_bSetMavCh(false)
, m_active(false)
, m_nMavCh(0)
, m_protocol(Unknow)
{
	qRegisterMetaType<LinkInterface *>("LinkInterface*");
}

LinkInterface::~LinkInterface()
{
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
    m_protocol = t;
}

uint16_t LinkInterface::crc16Compute(const uint8_t *p, int size, LinkInterface::CRC16_Type type)
{
    if (type<0 && type>LinkInterface::CRC16_T10_DIF)
        return 0;
    auto &spec = kCrc16Specs[type];
    quint16 crc = spec.init;
    const quint16 rpoly = reflect16(spec.poly);

    for (int i = 0; i < size; ++i)
    {
        if (spec.refin)
        {
            crc ^= p[i];
            for (int b = 0; b < 8; ++b)
                crc = (crc & 1) ? (quint16)((crc >> 1) ^ rpoly) : (quint16)(crc >> 1);
        }
        else
        {
            crc ^= (quint16)(p[i] << 8);
            for (int b = 0; b < 8; ++b)
                crc = (crc & 0x8000) ? (quint16)((crc << 1) ^ spec.poly) : (quint16)(crc << 1);
        }
    }

    return (quint16)(crc ^ spec.xorout);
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

bool LinkInterface::IsDecodedMavlink() const
{
    return m_bDecodedMavlink;
}

void LinkInterface::SetDecodedMavlink(bool b)
{
    m_bDecodedMavlink = b;
}

/// Sets the mavlink channel to use for this link
void LinkInterface::_setMavlinkChannel(uint8_t channel)
{
    if (m_bSetMavCh)
        qWarning() << "Mavlink channel set multiple times";

    m_bSetMavCh = true;
    m_nMavCh = channel;
}
