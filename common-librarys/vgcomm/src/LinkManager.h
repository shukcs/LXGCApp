#ifndef _LINKMANAGER_H_
#define _LINKMANAGER_H_

#include <QList>
#include <QMap>
#include <QTimer>
#include "vgcomm_global.h"
#include "LinkCommand.h"

class MAVLinkProtocol;
class SerialCommand;
class QAbstractItemModel;

class VGCOMMSHARED_EXPORT LinkManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool                 bleAvailable      READ IsBleAvailable    CONSTANT)
    Q_PROPERTY(bool                 bleAutotLink      READ IsBleAutotLink    WRITE SetBleAutotLink NOTIFY bleAutotLinkChanged)
    Q_PROPERTY(bool                 openUdp           READ IsOpenUdp         WRITE SetOpenUdp      NOTIFY openUdpChanged)
    Q_PROPERTY(bool                 openTcp           READ IsOpenTcp         WRITE SetOpenTcp      NOTIFY openTcpChanged)
    Q_PROPERTY(QStringList          serialBaudRates   READ serialBaudRates   CONSTANT)
    Q_PROPERTY(bool                 autoLinkPX4       READ IsAutoLinkPX4     WRITE SetAutoLinkPX4  NOTIFY autoLinkPX4Changed)
    Q_PROPERTY(/*QAbstractItemModel*/QStringList  serialPorts       READ serialPorts       CONSTANT)
    /// Unit Test has access to private constructor/destructor
public:
    explicit LinkManager(QObject *parent = 0);
    ~LinkManager();
    bool IsBleAvailable(void)const;
    QStringList linkTypeStrings(void) const;
    QStringList serialBaudRates(void);
    QStringList/*QAbstractItemModel **/serialPorts(void);

    bool containsLink(LinkInterface *link)const;
    /// @return true: specified link is an autoconnect link
    bool isAutoconnectLink(LinkCommand *cmd)const;
    // Override from QGCTool
    //virtual void setToolbox(QGCToolbox *toolbox);
    MAVLinkProtocol *getMavlinkProtocol()const;
    void setUAVRadioBaud(long baud); //set baud rate for UAV radio station
    bool IsOpenUdp()const;
    void SetOpenUdp(bool b);

    bool IsOpenTcp()const;
    void SetOpenTcp(bool b);

    QList<LinkCommand *> linkCmds()const;
    void DeleteLink(LinkInterface *cmd);
    bool IsBleAutotLink()const;
    void SetBleAutotLink(bool b);
protected:
    Q_INVOKABLE LinkCommand *createLinkCmd(int tp);
    Q_INVOKABLE void endCreateLinkCmd(LinkCommand* cmd, bool bLink = true);
    Q_INVOKABLE void setBautSerial(const QString &name, int baut);
    Q_INVOKABLE bool isLinked(const QString &name, int tp);
    Q_INVOKABLE int serialBautIndex(const QString &name);
    Q_INVOKABLE void shutdown(int tp);
    bool IsAutoLinkPX4()const;
    void SetAutoLinkPX4(bool b);

    QList<LinkCommand *> _getLinkCmds(LinkCommand::LinkType tp);
    void timerEvent(QTimerEvent *);
signals:
    void autoconnectPixhawkChanged(bool autoconnect);
    void autoconnect3DRRadioChanged(bool autoconnect);
    void autoconnectPX4FlowChanged(bool autoconnect);
    void autoconnectRTKGPSChanged(bool autoconnect);
    void autoconnectLibrePilotChanged(bool autoconnect);
    void openUdpChanged(bool);
    void openTcpChanged(bool);
    void connectLink(LinkInterface* link);
    void commPortStringsChanged();
    void commPortsChanged();
    void communicationError(const QString& title, const QString& error);
    void _shutdown(const QList<LinkCommand*> &cmds);
    void bleAutotLinkChanged();
    void autoLinkPX4Changed();
    void oisFD02Protocol(LinkInterface *link, const QByteArray &arr);
private slots:
    void onShutdown(const QList<LinkCommand*> &cmds);
    void onCommandDeleted(LinkInterface *link);
    void onLinkDistroied();
private:
#ifndef __ios__
    void _activeLinkCheck(void);
#endif
    bool _connectionsSuspendedMsg(void);
    void _updateAutoConnectLinks(void);
    void _updateSerialPorts();
    void _addLink(LinkInterface *link, bool bAutoSerials=false);
	void _addCmd(LinkCommand *cmd, bool bAutoSerials=false);
    void _checkUdpLink();
    void _checkTcpLink();
    void _checkBleLink();
    bool _readUdpLinkConfig()const;
    void _writeUdpLinkConfig();

    bool _readTcpLinkConfig()const;
    void _writeTcpLinkConfig();
    void _readSerialConfig();
    void _updateSerialLinks(QStringList &currentPorts);
#ifndef __ios__
    SerialCommand* _autoconnectCommandOfName(const QString& portName);
#endif
    void _updateBaut(const QString &serialName, int baud);
private:                 ///< true: Link configurations have been loaded
    uint32_t m_mavlinkChannelsUsedBitMask;
    MAVLinkProtocol *m_mavlinkProtocol;
    int             m_tmLinkCheck;
    bool            m_bOpenUdp;
    bool            m_bOpenTcp;
    bool            m_bBleAutoLink;
    bool            m_bCheckPx4;
    long            m_UAVRadioBaud;         //波特率

    QList<LinkCommand *>    m_linkCmds;
    QList<SerialCommand *>  m_serialCmds;
    QMap<QString, int>  m_autoconnectWaitList;   ///< key: SerialPortInfo.systemLocation, value: wait count
    QMap<QString, int>  m_serialsBaut;   ///记录串口默认baut率
    QStringList         m_commPortDisplayList;
    class SerialStatModel *m_serialCmdModel;
};

#endif
