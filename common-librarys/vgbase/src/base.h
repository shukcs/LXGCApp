#ifndef BASE_H
#define BASE_H

#include "vgbase_global.h"
namespace BASE
{
    enum MyEnum
    {
        defaultComponentId = 0,
        defaultSystemId = 255,
    };
    enum CRC16_Type {
        CRC16_MODBUS = 0,
        CRC16_IBM_ARC,
        CRC16_USB,
        CRC16_MAXIM,
        CRC16_CCITT_FALSE,
        CRC16_XMODEM,
        CRC16_AUG_CCITT,
        CRC16_GENIBUS,
        CRC16_X25_SDLC,
        CRC16_KERMIT,
        CRC16_DNP,
        CRC16_T10_DIF,
        CRC16_Count,
    };
    /*** @brief Get the current ground time in microseconds.*/
    quint64 VGBASESHARED_EXPORT groundTimeUsecs();
    /** @brief Get the current ground time in milliseconds */
    quint64 VGBASESHARED_EXPORT groundTimeMilliseconds();
    /** @brief Get the current ground time in fractional seconds */
    qreal VGBASESHARED_EXPORT groundTimeSeconds();
    /** @brief Returns the angle limited to -pi - pi */
    double VGBASESHARED_EXPORT toMirrorAngle(double angle);
    uint16_t VGBASESHARED_EXPORT crc16Compute(const uint8_t *p, int size, CRC16_Type tp=CRC16_XMODEM);
}

class QSettings;
class LinkInterface;
class VGBASESHARED_EXPORT Application
{
public:
    virtual QSettings *GetSettings()const = 0;
    virtual QString GetDefualtPath() = 0;
    virtual bool IsPcApp()const = 0;
    virtual void ProcessLinkRecv(LinkInterface *link, const void* rcv, int len) = 0;//Application
    void ProcessLinkRecv(LinkInterface *link, const QByteArray &arr);///·½±ã
public:
    static Application *Instance();
protected:
    Application();
    virtual ~Application();
private:
    static Application *s_instance;
};

#define QGC_EVENTLOOP_DEBUG 0

#endif // QGC_H
