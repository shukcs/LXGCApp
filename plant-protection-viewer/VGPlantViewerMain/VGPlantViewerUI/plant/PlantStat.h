#ifndef __PLANESTAT_H__
#define __PLANESTAT_H__

#include <QObject>
class VGPlantInformation;
class PlantStat : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool xmt             READ IsXmt              NOTIFY xmtChanged)
    Q_PROPERTY(bool correct         READ IsCorrect          WRITE  SetCorrect        NOTIFY correctChanged)
    Q_PROPERTY(float compass        READ GetCompassAngle    NOTIFY compassChanged)
    Q_PROPERTY(float roll           READ GetRollAngle       NOTIFY rollChanged)
    Q_PROPERTY(float pitch          READ GetPitchAngle      NOTIFY pitchChanged)
    Q_PROPERTY(float horSpeed       READ GetSpeedHor        NOTIFY horSpeedChanged)
    Q_PROPERTY(float vertSpeed      READ GetSpeedVert       NOTIFY vertSpeedChanged)
    Q_PROPERTY(double precision     READ GetPrecision       NOTIFY precisionChanged)
    Q_PROPERTY(int satlateNumb      READ GetSatlateNumb     NOTIFY satlateNumbChanged)
    Q_PROPERTY(float powPercent     READ GetPowerPercent    NOTIFY powPercentChanged)
    Q_PROPERTY(float valt           READ GetVoltage         NOTIFY voltageChanged)
    Q_PROPERTY(bool wlcLose         READ IsWlcLose          NOTIFY wlcLoseChanged)
    Q_PROPERTY(bool restrain        READ IsRestrain         NOTIFY restrainChanged)
    Q_PROPERTY(QString posTip       READ GetPosTip          NOTIFY posTipChanged)
    Q_PROPERTY(QString selfCheck    READ GetSelfCheckTip    NOTIFY selfCheckChanged)
    Q_PROPERTY(QString gpsLoc       READ GetgpsLocaTip      NOTIFY gpsLocChanged)
    Q_PROPERTY(QString primINRcv    READ GetPrimINRcvTip    NOTIFY primINRcvChanged)
    Q_PROPERTY(QString alignStat    READ GetAlignStatTip    NOTIFY alignStatChanged)
    Q_PROPERTY(QString alignMode    READ GetAlignModeTip    NOTIFY alignModeChanged)
    Q_PROPERTY(QString navMode      READ GetNavModeTip      NOTIFY navModeChanged)
    Q_PROPERTY(QString guidObs      READ GetGuidObsTip      NOTIFY guidObsChanged)
    Q_PROPERTY(QString guidLock     READ GetGuidLockTip     NOTIFY guidLockChanged)

public:
    explicit PlantStat(VGPlantInformation *p);
    ~PlantStat();

    void ChangeTip();
    bool IsSelected()const;
    VGPlantInformation *GetParent()const;
    void SetCompassAngle(float f);
    void SetRollAngle(float f);
    void SetPitchAngle(float f);
    void SetPowerPercent(float f, bool alarm = false);
    void SetSpeedHor(float f);
    void SetSpeedVert(float f);
    void SetPrecision(float f);
    void SetVoltage(uint16_t mv);
    void SetSatlateNumb(int f);
    void SetFixType(uint8_t tp);
    void SetWlcLose(bool b);
    void SetXmtStatus(uint32_t st);
    void LostXmtStatus();
protected:
    bool IsXmt()const;
    float GetCompassAngle()const;
    float GetRollAngle()const;
    float GetPitchAngle()const;
    float GetSpeedHor()const;
    float GetSpeedVert()const;
    float GetPrecision() const;

    int GetSatlateNumb() const;
    float GetPowerPercent() const;
    float GetVoltage() const;
    bool IsWlcLose()const;
    bool IsCorrect()const;
    void SetCorrect(bool b);

    bool IsRestrain()const;
    void SetRestrain(bool b);

    QString GetPosTip()const;
    QString GetSelfCheckTip()const;
    QString GetgpsLocaTip()const;
    QString GetPrimINRcvTip()const;
    QString GetAlignStatTip()const;
    QString GetAlignModeTip()const;
    QString GetNavModeTip()const;
    QString GetGuidObsTip()const;
    QString GetGuidLockTip()const;
signals:
    void xmtChanged();
    void correctChanged();
    void compassChanged();
    void rollChanged();
    void pitchChanged();
    void horSpeedChanged();
    void vertSpeedChanged();
    void powPercentChanged();
    void voltageChanged();
    void precisionChanged();
    void satlateNumbChanged();
    void wlcLoseChanged();
    void restrainChanged();
    void posTipChanged();
    void selfCheckChanged();
    void gpsLocChanged();
    void primINRcvChanged();
    void alignStatChanged();
    void alignModeChanged();
    void navModeChanged();
    void guidObsChanged();
    void guidLockChanged();
private:
    friend class    VGPlantInformation;
    float           m_horSpeed;
    float           m_verSpeed;
    float           m_compassAngle;
    float           m_rollAngle;
    float           m_pitchAngle;
    float           m_precision; //航向精度
    struct
    {
        uint16_t        m_voltage;  //mv
        uint8_t         m_satlaNum;
        uint8_t         m_tpPos;
        uint8_t         m_gps;
        bool            m_bRestrain : 1;
        bool            m_bWlcLose : 1;
        bool            m_bCorrect : 1;
        bool            m_bXmt : 1;
    };
    float           m_carPercent;
    typedef union XmtSys_stat {
        uint32_t    data;
        struct {
            uint8_t selfCheck : 2;      ///bit0~1 自检状态（0 N/A，1 自检中，2 自检好，3 自检故障）
            bool gps_loc : 1;           ///bit2 GPS定位状态（0 未定位，1 已定位）
            bool primIN_rcv : 1;        ///bit3 主惯导数据接收状态（0 未接收，1 已接收）
            uint8_t align_stat : 2;     ///bit4~5 对准状态（0 准备，1 对准中，2 对准/装订完成，3 对准失败）
            bool align_mode : 1;        ///bit6 对准模式（0 A传递对准，1 B仿真装订）
            bool nav_mode : 1;          ///bit7 导航模式（0 纯惯性，1 组合导航）
            bool guid_obs : 1;          ///bit8 导引头观测情况（0 观测无效，1 观测有效）
            bool guid_lock : 1;         ///bit9 导引头锁定情况（0 搜索状态，1 锁定）
            uint8_t  reserve1 : 6;      ///bit10~31 保留（填 0）
            uint16_t  reserve2 : 16;
        };
    } XmtSys_stat;
    XmtSys_stat m_xmtSysStat = {0};
};

#endif // __PLANESTAT_H__
