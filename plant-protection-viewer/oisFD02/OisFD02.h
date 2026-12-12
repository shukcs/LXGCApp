#ifndef __OSI_FD02_H__
#define __OSI_FD02_H__

#include <QObject>
class LinkManager;
class LinkInterface;
typedef struct __mavlink_optic_integrfd02_t mavlink_optic_integrfd02_t;
class OisFD02 : public QObject
{
public:
    explicit OisFD02(LinkManager* linkMgr);
protected:
    void receiveProtocal(LinkInterface *l, const QByteArray &b);
protected:
    LinkManager*            m_linkMgr;
};

#endif // __OSI_FD02_H__
