#include <QTimer>
#include <QDebug>
#include <QSettings>
#include <QMutexLocker>

#ifdef __android__
#include "qserialport.h"
#else
#include <QSerialPort>
#endif
#include <QThread>
#include <QDateTime>
#include <QEvent>

#include "SerialLink.h"
#include "base.h"

#include "SerialPortInfo.h"

static QStringList kSupportedBaudRates;
SerialLink::SerialLink(SerialCommand* cmd) :LinkInterface(cmd)
, _port(NULL), m_protocol(Unknow)
{
    qDebug() << "Create SerialLink " << cmd->getName() << cmd->baud() << cmd->flowControl()
             << cmd->parity() << cmd->dataBits() << cmd->stopBits();
}

void SerialLink::requestReset()
{
}

SerialLink::~SerialLink()
{
    _disconnect();
    if(_port)
        delete _port;
    _port = NULL;
}

bool SerialLink::_isBootloader()
{
    QList<QSerialPortInfo> portList = QSerialPortInfo::availablePorts();
    if( portList.count() == 0){
        return false;
    }
    QString name = devName();
    for (auto &info : portList)
    {
        QString description = info.description().toLower();
        if ( info.portName().trimmed() == name &&
             (     description.contains("bootloader")
                || description.contains("px4 bl")
                || description.contains("px4 fmu v1.6")) )
            return true;
    }
    // Not found
    return false;
}

void SerialLink::writeBytes(const QByteArray &array)
{
    if(_port && _port->isOpen())
        _port->write(array.data(), array.size());
    else
        _emitLinkError(tr("Could not send data - link %1 is disconnected!").arg(devName()));
}

/**
 * @brief Disconnect the connection.
 *
 * @return True if connection has been disconnected, false if connection couldn't be disconnected.
 **/
void SerialLink::_disconnect(void)
{
    if (_port)
    {
        _port->close();
        delete _port;
        _port = nullptr;
        emit linkConnected(false);
    }
#ifdef __android__
    //qgcApp()->toolbox()->linkManager()->suspendConfigurationUpdates(false);
#endif
}

/**
 * @brief Connect the connection.
 *
 * @return True if connection has been established, false if connection couldn't be established.
 **/
bool SerialLink::_connect(void)
{
    _disconnect();
#ifdef __android__
    //qgcApp()->toolbox()->linkManager()->suspendConfigurationUpdates(true);
#endif
    QSerialPort::SerialPortError    error;
    QString                         errorString;
    // Initialize the connection
    if (!_hardwareConnect(error, errorString))
    {
        _emitLinkError(QString("Error connecting: Could not create port. %1").arg(errorString));
        return false;
    }
    return true;
}

/// Performs the actual hardware port connection.
///     @param[out] error if failed
///     @param[out] error string if failed
/// @return success/fail
bool SerialLink::_hardwareConnect(QSerialPort::SerialPortError& error, QString& errorString)
{
    if (_port)
    {
        _port->close();
        QThread::sleep(50000);
        delete _port;
        _port = nullptr;
    }

    if (_isBootloader())
    {
        const unsigned retry_limit = 12;
        unsigned retries;
        for (retries = 0; retries < retry_limit; retries++)
        {
            if (!_isBootloader())
            {
                QThread::msleep(500);
                break;
            }
            QThread::msleep(500);
        }
        // Check limit
        if (retries == retry_limit)
        {
            // bail out
            qDebug() << "Timeout waiting for something other than booloader";
            return false;
        }
    }

    _port = new QSerialPort(devName());
    if (!_port)
        return false; // couldn't create serial port.

    connect(_port, static_cast<void (QSerialPort::*)(QSerialPort::SerialPortError)>(&QSerialPort::error),
        this, &SerialLink::linkError);
    if (m_timerId < 1) ///-hsj2026-12-14修改10ms自主读取别相应QIODevice::readyRead更及时
        m_timerId = startTimer(10);
#ifdef __android__
    _port->open(QIODevice::ReadWrite);
#else
    for (int openRetries = 0; openRetries < 4; openRetries++)
    {
        if (!_port->open(QIODevice::ReadWrite))
            QThread::msleep(500);
        else 
            break;
    }
#endif
    if (!_port->isOpen())
    {
        qDebug() << "open failed" << _port->errorString() << _port->error();
        error = _port->error();
        errorString = _port->errorString();
        _port->close();
        delete _port;
        _port = nullptr;
        return false; // couldn't open serial port
    }

	_port->setDataTerminalReady(true);
    qDebug() << "Configuring port";
    if (SerialCommand *cmd = dynamic_cast<SerialCommand*>(getLinkCommand()))
    {
        _port->setBaudRate(cmd->baud());
        _port->setDataBits(static_cast<QSerialPort::DataBits>(cmd->dataBits()));
        _port->setFlowControl(static_cast<QSerialPort::FlowControl>(cmd->flowControl()));
        _port->setStopBits(static_cast<QSerialPort::StopBits>(cmd->stopBits()));
        _port->setParity(static_cast<QSerialPort::Parity>(cmd->parity()));
        emit linkConnected(true);
        qDebug() << "Connection SeriaLink: " << "with settings" << cmd->getName()
            << cmd->baud() << cmd->dataBits() << cmd->parity() << cmd->stopBits();

        return true; // successful connection
    }
    return false;
}

void SerialLink::_readBytes(void)
{
    qint64 byteCount = _port->bytesAvailable();
    if (byteCount > 0)
    {
        if (getProtocol() == MavLink)
        {
            emit bytesReceived(this, _port->readAll());
        }
        else
        {
            auto arr = _port->readAll();
            m_bufRcv += arr;
            if (getProtocol() == LinkInterface::Unknow)
                emit bytesReceived(this, arr);
            pickOPTIC_INTEGRFD02Protocol();
        }
    }
}

void SerialLink::linkError(QSerialPort::SerialPortError error)
{
    if (error != QSerialPort::NoError)
    {
        qDebug() << "SerialLink::linkError" << error;
        deleteLater();
    }
}

void SerialLink::setProtocol(ProtocolType t)
{
    if (getProtocol() != t && MavLink == t)
        m_bufRcv.clear();
    LinkInterface::setProtocol(t);
}

void SerialLink::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_timerId)
    {
        _readBytes();
        return;
    }
    LinkInterface::timerEvent(e);
}

bool SerialLink::isConnected() const
{
    bool bConnected = false;
    if (_port)
        bConnected = _port->isOpen();

    return bConnected;
}

qint64 SerialLink::getConnectionSpeed() const
{
    int baudRate = 0;
    if (_port)
        baudRate = _port->baudRate();
    else if (SerialCommand *cmd = dynamic_cast<SerialCommand*>(getLinkCommand()))
        baudRate = cmd->baud();
 
    qint64 dataRate;
    switch (baudRate)
    {
        case QSerialPort::Baud1200:
            dataRate = 1200;
            break;
        case QSerialPort::Baud2400:
            dataRate = 2400;
            break;
        case QSerialPort::Baud4800:
            dataRate = 4800;
            break;
        case QSerialPort::Baud9600:
            dataRate = 9600;
            break;
        case QSerialPort::Baud19200:
            dataRate = 19200;
            break;
        case QSerialPort::Baud38400:
            dataRate = 38400;
            break;
        case QSerialPort::Baud57600:
            dataRate = 57600;
            break;
        case QSerialPort::Baud115200:
            dataRate = 115200;
            break;
        default:
            dataRate = -1;
            break;
    }
    return dataRate;
}

void SerialLink::_resetConfiguration()
{
    SerialCommand *cmd = dynamic_cast<SerialCommand*>(getLinkCommand());
    if (_port && cmd)
    {
        _port->setBaudRate      (cmd->baud());
        _port->setDataBits      (static_cast<QSerialPort::DataBits> (cmd->dataBits()));
        _port->setFlowControl   (static_cast<QSerialPort::FlowControl>(cmd->flowControl()));
        _port->setStopBits      (static_cast<QSerialPort::StopBits>(cmd->stopBits()));
        _port->setParity        (static_cast<QSerialPort::Parity>(cmd->parity()));
    }
}

bool SerialLink::pickOPTIC_INTEGRFD02Protocol()
{
    auto data = (uint8_t*)m_bufRcv.data();
    auto pos = m_bufRcv.indexOf("\xeb\x90");
    while (pos >= 0)
    {
        if (m_bufRcv.size() - pos < 3)
            break;

        auto len = data[pos + 2] + 4;
        if (pos + len > m_bufRcv.size())
            break;
        uint16_t crc = (data[pos+len-2]) | data[pos+len-1] << 8;
        auto crcCheck = BASE::crc16Compute(data + pos, len - 2);
        if (crc == crcCheck)
        {
            LinkInterface::setProtocol(OPTIC_INTEGRFD02);
            emit oisFD02Protocol(this, m_bufRcv.mid(pos, len + 2));
            pos += len-1;
        }
        pos = m_bufRcv.indexOf("\xeb\x90", pos+1);
    }
    if (pos < 0 && !m_bufRcv.isEmpty())
        m_bufRcv = (uint8_t)m_bufRcv.back()==0xeb ? "\xeb" : QByteArray();
    else if (pos > 0)
        m_bufRcv = m_bufRcv.mid(pos);

    return false;
}

void SerialLink::_emitLinkError(const QString& errorMsg)
{
    QString msg(tr("Error on link %1. %2"));
    emit communicationError(tr("Serial link error"), msg.arg(devName()).arg(errorMsg));//"串口通信错误"
}
//--------------------------------------------------------------------------
//-- SerialCommand

SerialCommand::SerialCommand(int boardType, QObject *p) : LinkCommand(p), m_baud(57600)
, m_dataBits(8), m_flowControl(QSerialPort::NoFlowControl), m_stopBits(1)
, m_parity(QSerialPort::NoParity), m_usbDirect(false), m_boardType(boardType)
{
}

int SerialCommand::baud() const
{
    return m_baud;
}

int SerialCommand::dataBits() const
{
    return m_dataBits;
}

int SerialCommand::flowControl() const
{
    return m_flowControl;
}

int SerialCommand::stopBits() const
{
    return m_stopBits;
}

int SerialCommand::parity() const
{
    return m_parity;
}

bool SerialCommand::usbDirect() const
{
    return m_usbDirect;
}

void SerialCommand::updateSettings()
{
    if(m_link) {
        SerialLink* serialLink = dynamic_cast<SerialLink*>(m_link);
        if(serialLink)
            serialLink->_resetConfiguration();
    }
}

QString SerialCommand::getName() const
{
    return m_portName;
}

void SerialCommand::setName(const QString& portName)
{
    if (!portName.isEmpty() && portName != m_portName)
    {
        m_portName = portName;
        emit nameChanged(portName);
    }
}

int SerialCommand::BaordType() const
{
    return m_boardType;
}

void SerialCommand::setBaud(int baud)
{
    if (m_baud == baud)
        return;

    m_baud = baud;
    emit baudChanged();
    if (m_link && m_link->isConnected())
        m_link->reset();
}

void SerialCommand::setDataBits(int databits)
{
    m_dataBits = databits;
}

void SerialCommand::setFlowControl(int flowControl)
{
    m_flowControl = flowControl;
}

void SerialCommand::setStopBits(int stopBits)
{
    m_stopBits = stopBits;
}

void SerialCommand::setParity(int parity)
{
    m_parity = parity;
}

QString SerialCommand::cleanPortDisplayname(const QString &name)
{
    QString pname = name.trimmed();
#ifdef Q_OS_WIN
    pname.replace("\\\\.\\", "");
#else
    pname.replace("/dev/cu.", "");
    pname.replace("/dev/", "");
#endif
    return pname;
}

LinkCommand::LinkType SerialCommand::type() const
{
    return TypeSerial;
}

LinkInterface *SerialCommand::CreateLink()
{
    return new SerialLink(this);
}

QStringList SerialCommand::supportedBaudRates()
{
    if(!kSupportedBaudRates.size())
        _initBaudRates();
    return kSupportedBaudRates;
}

void SerialCommand::_initBaudRates()
{
    kSupportedBaudRates.clear();
#if USE_ANCIENT_RATES
#if defined(Q_OS_UNIX) || defined(Q_OS_LINUX) || defined(Q_OS_DARWIN)
    kSupportedBaudRates << "50";
    kSupportedBaudRates << "75";
#endif
    kSupportedBaudRates << "110";
#if defined(Q_OS_UNIX) || defined(Q_OS_LINUX) || defined(Q_OS_DARWIN)
    kSupportedBaudRates << "134";
    kSupportedBaudRates << "150";
    kSupportedBaudRates << "200";
#endif
    kSupportedBaudRates << "300";
    kSupportedBaudRates << "600";
    kSupportedBaudRates << "1200";
#if defined(Q_OS_UNIX) || defined(Q_OS_LINUX) || defined(Q_OS_DARWIN)
    kSupportedBaudRates << "1800";
#endif
#endif
    kSupportedBaudRates << "2400";
    kSupportedBaudRates << "4800";
    kSupportedBaudRates << "9600";
#if defined(Q_OS_WIN)
    kSupportedBaudRates << "14400";
#endif
    kSupportedBaudRates << "19200";
    kSupportedBaudRates << "38400";
#if defined(Q_OS_WIN)
    kSupportedBaudRates << "56000";
#endif
    kSupportedBaudRates << "57600";
    kSupportedBaudRates << "115200";
#if defined(Q_OS_WIN)
    kSupportedBaudRates << "128000";
#endif
    kSupportedBaudRates << "230400";
#if defined(Q_OS_WIN)
    kSupportedBaudRates << "256000";
#endif
    kSupportedBaudRates << "460800";
#if defined(Q_OS_LINUX)
    kSupportedBaudRates << "500000";
    kSupportedBaudRates << "576000";
#endif
    kSupportedBaudRates << "921600";
}

void SerialCommand::setUsbDirect(bool usbDirect)
{
    if (m_usbDirect != usbDirect)
    {
        m_usbDirect = usbDirect;
        emit usbDirectChanged(usbDirect);
    }
}
