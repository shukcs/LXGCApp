/****************************************************************************
 *
 *   (c) 2009-2016 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
 *
 * QGroundControl is licensed according to the terms in the file
 * COPYING.md in the root of the source code directory.
 *
 ****************************************************************************/
#include "base.h"
#include <qmath.h>
#include <QDateTime>
 //----------------------------------------------------------------------
 // FD02(EB 90)帧校验算法候选
 //   目的: 一次性把常见 CRC16 全试一遍, 命中时打日志, 便于确认实际算法。
 //   参数来自 CRC 目录(reveng): poly 为正常形式, refin=true 的算法 refout 也为
 //   true, 所以这里不需要再做输出反射; xorout 直接异或到结果上。
 //----------------------------------------------------------------------
struct Crc16Spec
{
    uint16_t     poly;
    uint16_t     init;
    uint16_t     xorout;
    bool         refin:1;
};

static const Crc16Spec kCrc16Specs[] = {
    ///多项式  初值  结果异或 反射  
    { 0x8005, 0xFFFF, 0x0000, true },  // 原实现
    { 0x8005, 0x0000, 0x0000, true },
    { 0x8005, 0xFFFF, 0xFFFF, true },
    { 0x8005, 0x0000, 0xFFFF, true },
    { 0x1021, 0xFFFF, 0x0000, false },  // = qChecksum Iso3309
    { 0x1021, 0x0000, 0x0000, false },  // = qChecksum ItuV41
    { 0x1021, 0x1D0F, 0x0000, false },
    { 0x1021, 0xFFFF, 0xFFFF, false },
    { 0x1021, 0xFFFF, 0xFFFF, true },
    { 0x1021, 0x0000, 0x0000, true },
    { 0x3D65, 0x0000, 0xFFFF, true },
    { 0x8BB7, 0x0000, 0x0000, false },
};

static uint16_t reflect16(uint16_t v)
{
    uint16_t r = 0;
    for (int i = 0; i < 16; ++i)
    {
        if (v & 1)
            r |= (uint16_t)(1 << (15 - i));
        v >>= 1;
    }
    return r;
}
/************************************************
* namespace BASE
************************************************/
quint64 BASE::groundTimeUsecs()
{
    return groundTimeMilliseconds() * 1000;
}

quint64 BASE::groundTimeMilliseconds()
{
    return static_cast<quint64>(QDateTime::currentMSecsSinceEpoch());
}

qreal BASE::groundTimeSeconds()
{
    return static_cast<qreal>(groundTimeMilliseconds()) / 1000.0f;
}

double BASE::toMirrorAngle(double angle)
{
    if (angle > -20 * M_PI && angle < 20 * M_PI)
    {
        int n = angle * 2 / M_PI;
        if (n % 2)
            return angle - (n / 2)*M_PI;

        return angle > 0 ? angle - ((n + 1) / 2)*M_PI : angle - ((n - 1) / 2)*M_PI;
    }

    return angle;
}

uint16_t BASE::crc16Compute(const uint8_t *data, int size, CRC16_Type tp)
{
    if (tp<CRC16_MODBUS && CRC16_T10_DIF<tp)
        return 0;
    auto &spec = kCrc16Specs[tp];
    uint16_t crc = spec.init;
    const uint16_t rpoly = reflect16(spec.poly);

    for (int i = 0; i < size; ++i)
    {
        if (spec.refin)
        {
            crc ^= data[i];
            for (int b = 0; b < 8; ++b)
                crc = (crc & 1) ? (uint16_t)((crc >> 1) ^ rpoly) : (uint16_t)(crc >> 1);
        }
        else
        {
            crc ^= (uint16_t)(data[i] << 8);
            for (int b = 0; b < 8; ++b)
                crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ spec.poly) : (uint16_t)(crc << 1);
        }
    }

    return (uint16_t)(crc ^ spec.xorout);
}
///////////////////////////////////////////////////////////////////////////
//Application
///////////////////////////////////////////////////////////////////////////
Application * Application::s_instance = NULL;
Application::Application()
{
    s_instance = this;
}


Application::~Application()
{
}

void Application::ProcessLinkRecv(LinkInterface *link, const QByteArray &arr)
{
    ProcessLinkRecv(link, arr.data(), arr.size());
}

Application * Application::Instance()
{
    return s_instance;
}
