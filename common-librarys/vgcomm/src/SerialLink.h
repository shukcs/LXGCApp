#ifndef SERIALLINK_H
#define SERIALLINK_H

#include <QMetaType>
#include <QLoggingCategory>
#include "LinkInterface.h"
#include "LinkCommand.h"
#include "qserialport.h"

Q_DECLARE_METATYPE(QSerialPort::SerialPortError)
Q_DECLARE_LOGGING_CATEGORY(SerialLinkLog)

class SerialLink;
class VGCOMMSHARED_EXPORT SerialCommand : public LinkCommand
{
    Q_OBJECT

    Q_PROPERTY(int      baud            READ baud               WRITE setBaud               NOTIFY baudChanged)
    Q_PROPERTY(int      dataBits        READ dataBits           WRITE setDataBits           NOTIFY dataBitsChanged)
    Q_PROPERTY(int      flowControl     READ flowControl        WRITE setFlowControl        NOTIFY flowControlChanged)
    Q_PROPERTY(int      stopBits        READ stopBits           WRITE setStopBits           NOTIFY stopBitsChanged)
    Q_PROPERTY(int      parity          READ parity             WRITE setParity             NOTIFY parityChanged)
    Q_PROPERTY(bool     usbDirect       READ usbDirect          WRITE setUsbDirect          NOTIFY usbDirectChanged)
public:
    SerialCommand(int boardType, QObject *p=nullptr);

    int  baud() const;
    int  dataBits() const;
    int  flowControl()const;
    int  stopBits()const;
    int  parity()const;
    bool usbDirect()const;

    void setBaud            (int baud);
    void setDataBits        (int databits);
    void setFlowControl     (int flowControl);
    void setStopBits        (int stopBits);
    void setParity          (int parity);
    void setUsbDirect       (bool usbDirect);

    void updateSettings();
    QString getName()const;
    void setName(const QString& portName);
    int BaordType()const;
public:
    static QStringList supportedBaudRates();
    static QString cleanPortDisplayname(const QString &name);
protected:
    LinkType type()const;
    LinkInterface *CreateLink();
signals:
    void baudChanged();
    void dataBitsChanged();
    void flowControlChanged();
    void stopBitsChanged();
    void parityChanged();
    void usbDirectChanged(bool usbDirect);
private:
    static void _initBaudRates();
private:
    int m_baud;
    int m_dataBits;
    int m_flowControl;
    int m_stopBits;
    int m_parity;
    bool m_usbDirect;
    int m_boardType;
    QString m_portName;
};

class SerialLink : public LinkInterface
{
    Q_OBJECT
public:
    // LinkInterface
    void    requestReset();
    bool    isConnected() const;
    qint64  getConnectionSpeed() const;
public slots:
    void writeBytes(const QByteArray &array);
    void linkError(QSerialPort::SerialPortError error);
protected:
    void setProtocol(ProtocolType t)override;
    void timerEvent(QTimerEvent *e)override;
private slots:
    void _readBytes(void);
private:
    // Links are only created/destroyed by LinkManager so constructor/destructor is not public
    SerialLink(SerialCommand *config);
    ~SerialLink();
    virtual bool _connect(void);
    virtual void _disconnect(void);
    void _emitLinkError(const QString& errorMsg);
    bool _hardwareConnect(QSerialPort::SerialPortError& error, QString& errorString);
    bool _isBootloader();
    void _resetConfiguration();
    bool pickOPTIC_INTEGRFD02Protocol();
signals:
    void aboutToCloseFlag();
    void oisFD02Protocol(LinkInterface *link, const QByteArray &arr);
private:
    friend class SerialCommand;
    QSerialPort     *_port;
    ProtocolType    m_protocol;
    int             m_timerId = -1;
    QByteArray      m_bufRcv;
};

#endif // SERIALLINK_H
