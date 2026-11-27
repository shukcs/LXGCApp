#ifndef __VGVEHICLE_MISSION_H__
#define __VGVEHICLE_MISSION_H__

#include "MapAbstractItem.h"
#include <QGeoCoordinate>
#include <QVariant>

class MissionItem;
class VGMissionPlan;
class VGWayPointPlan;
class VGLandBoundary;
class VGCoordinate;
class VGLandPolyline;
class VGLandInformation;
class VGSupportPolyline;
class VGPlanningWorker;

class VGMissionItem :public MapAbstractItem
{
    Q_OBJECT

    Q_PROPERTY(bool valid READ IsValid NOTIFY validChanged)
    Q_PROPERTY(quint16 command READ GetCommand WRITE SetCommand NOTIFY commandChanged)
    Q_PROPERTY(QString cmdName READ GetCommandName WRITE SetCommandName NOTIFY commandChanged)
    Q_PROPERTY(quint16 frame READ GetFrame WRITE SetFrame NOTIFY frameChanged)
    Q_PROPERTY(QString frameName READ GetFrameName WRITE SetFrameName NOTIFY frameChanged)
    Q_PROPERTY(int sequence READ GetSequence  NOTIFY sequenceChanged)
    Q_PROPERTY(QVariant param1 READ GetParam1 WRITE SetParam1 NOTIFY param1Changed)
    Q_PROPERTY(QVariant param2 READ GetParam2 WRITE SetParam2 NOTIFY param2Changed)
    Q_PROPERTY(QVariant param3 READ GetParam3 WRITE SetParam3 NOTIFY param3Changed)
    Q_PROPERTY(QVariant param4 READ GetParam4 WRITE SetParam4 NOTIFY param4Changed)
    Q_PROPERTY(QGeoCoordinate coordinate READ GetCoordinate WRITE SetCoordinate NOTIFY coordinateChanged)
    Q_PROPERTY(double latitude READ GetLatitude WRITE SetLatitude NOTIFY latitudeChanged)
    Q_PROPERTY(double longitude READ GetLongitude WRITE SetLongitude NOTIFY longitudeChanged)
    Q_PROPERTY(double rlAlt READ RelativeAtitude WRITE SetRelativeAtitude NOTIFY rlAltChanged)
public:
    VGMissionItem(const MissionItem &item, QObject *parent=nullptr);
    VGMissionItem(MissionItem *ref=nullptr, QObject *parent=nullptr, int id=0);
    ~VGMissionItem();

    QColor GetColor()const;
    void SetColor(const QColor &col);
    MapItemType ItemType()const;

    quint16 GetCommand()const;
    void SetCommand(quint16 cmd);
    QString GetCommandName()const;
    void SetCommandName(const QString &str);
    quint16 GetFrame()const;
    void SetFrame(quint16 fr);
    QString GetFrameName()const;
    void SetFrameName(const QString &fr);
    int GetSequence()const;
    void SetSequence(int seq);
    QVariant GetParam1()const;
    void SetParam1(const QVariant &p);
    QVariant GetParam2()const;
    void SetParam2(const QVariant &p);
    QVariant GetParam3()const;
    void SetParam3(const QVariant &p);
    QVariant GetParam4()const;
    void SetParam4(const QVariant &p);
    QGeoCoordinate GetCoordinate()const;
    void SetCoordinate(const QGeoCoordinate &c);
    Q_INVOKABLE void setMapCoor(const QGeoCoordinate &c);
    double GetLatitude()const;
    void SetLatitude(double la);
    double GetLongitude()const;
    void SetLongitude(double lon);
    double RelativeAtitude()const;
    void SetRelativeAtitude(double h);
    bool operator==(const MapAbstractItem &item)const;
    MissionItem *GetMissionItem()const;
    bool IsValid()const;
    bool GetVisible()const override;
private:
signals :
    void commandChanged();
    void frameChanged();
    void coordinateChanged();
    void latitudeChanged();
    void longitudeChanged();
    void param1Changed(const QVariant &param);
    void param2Changed(const QVariant &param);
    void param3Changed(const QVariant &param);
    void param4Changed(const QVariant &param);
    void rlAltChanged();
    void validChanged();
    void sequenceChanged();
private:
    MissionItem *m_item;
    QColor      m_color;
};

class VGVehicleMission : public MapAbstractItem
{
    Q_OBJECT

    Q_PROPERTY(QVariantList path READ GetPath NOTIFY pathChanged)
    Q_PROPERTY(int countItem READ CountItems NOTIFY countItemChanged)
    Q_PROPERTY(int begin READ GetBegin WRITE SetBegin NOTIFY beginChanged)
    Q_PROPERTY(int end READ GetEnd WRITE SetEnd NOTIFY endChanged)
    Q_PROPERTY(double opHeight READ GetOpHeight WRITE SetOpHeight NOTIFY opHeightChanged)
    Q_PROPERTY(float medPerAcre READ GetMedPerAcre WRITE SetMedPerAcre NOTIFY medPerAChanged)
    Q_PROPERTY(int count READ GetCountOperationLine CONSTANT)
    Q_PROPERTY(bool hasEnterSup READ HasEnterSup NOTIFY hasEnterSupChanged)
    Q_PROPERTY(bool hasReturnSup READ HasReturnSup NOTIFY hasReturnSupChanged)
    Q_PROPERTY(bool hasSuspend READ HasSuspend NOTIFY hasSuspendChanged)
    Q_PROPERTY(bool msSuspend READ IsMissionSuspend WRITE SetMissionSuspend NOTIFY msSuspendChanged)
    Q_PROPERTY(double enterHeight READ GetEnterHeight WRITE SetEnterHeight NOTIFY enterHeightChanged)
    Q_PROPERTY(double returnHeight READ GetReturnHeight WRITE SetReturnHeight NOTIFY returnHeightChanged)
    Q_PROPERTY(double speed READ GetSpeed WRITE SetSpeed NOTIFY speedChanged)
    Q_PROPERTY(double length READ GetLength NOTIFY lengthChanged)
    Q_PROPERTY(VGLandInformation* curland READ GetLandInformation CONSTANT)
    Q_PROPERTY(QmlObjectListModel* waypoints READ GetWayPoints CONSTANT)
public:
    VGVehicleMission(const VGVehicleMission &oth);
    explicit VGVehicleMission(VGWayPointPlan *wpp);
    explicit VGVehicleMission(VGMissionPlan *fr);
    ~VGVehicleMission();

    void SetMissionItems(const QList<MissionItem*> &items, bool bRef=false);
    int CountMissionItems()const;
    QList<MissionItem*> MissionItems()const;
    QList<MissionItem*> BoundaryItems()const;
    void showContent(bool b);
    QVariantList GetPath()const;
    void Show(bool b);
	void SetExecutable(bool b);
	bool GetExecutable()const;

    void Monitor();
    bool operator==(const MapAbstractItem &item)const;
    MapItemType ItemType()const;
    VGMissionPlan *GetMissionPlan()const;
    VGWayPointPlan *GetWayPointPlan()const;
    void SetCurrentExecuteItem(int idx);
    void showSquences(bool b);
    void AtachByPlant();
    void SetSelected(bool);
    uint32_t CountBlock()const;
    double GetSpeed()const;
    VGCoordinate *GetSupportEnter()const;
    VGCoordinate *GetSupportReturn()const;
    QString GetInfo()const;
    VGMissionItem *AddWayPoint(int pos=-1, const QGeoCoordinate &c=QGeoCoordinate(), uint16_t tp=0);
    Q_INVOKABLE void clearSupport(bool bEnter = true, bool bRcv = false);
    Q_INVOKABLE void addSupport(const QGeoCoordinate &coor, bool bEnter = true, bool bRcv = false);
    VGLandBoundary *GetBelongBoundary()const;
    float MaxWorkAlt()const;
    double GetOpHeight()const;

    int GetBegin()const;
    int GetEnd()const;
    double GetOpVoyage()const;
    QString GetFlyRouteID()const;
    void SetSuspend(int ridge, const QGeoCoordinate &c);
    void UpdateMissionItem();
    QmlObjectListModel *GetWayPoints()const;
public:
    static VGVehicleMission *fromInfo(const QString &info);
protected:
    bool canSync2Vehicle()const;
    Q_INVOKABLE void sync2Vehicle();

    void SetBegin(int beg);
    void SetEnd(int end);
    void SetOpHeight(double f);
    float GetMedPerAcre()const;
    void SetMedPerAcre(float f);
    bool HasEnterSup()const;
    bool HasReturnSup()const;
    double GetEnterHeight()const;
    void SetEnterHeight(double f);
    double GetReturnHeight()const;
    void SetReturnHeight(double f);
    double GetLength()const;
    VGLandInformation *GetLandInformation()const;
    void processSaveReslt(const DescribeMap &);
    int CountItems()const;
    void SetSpeed(double f);
    int GetCountOperationLine()const;
    bool HasSuspend()const;
    bool IsMissionSuspend()const;
    void SetMissionSuspend(bool);
    void onMapIdChanged();
signals:
    void pathChanged(const QVariantList &path);
    void beginChanged(int beg);
    void endChanged(int end);
    void opHeightChanged(double f);
    void medPerAChanged(double f);
    void hasEnterSupChanged(bool b);
    void hasReturnSupChanged(bool b);
    void hasSuspendChanged();
    void msSuspendChanged();
    void enterHeightChanged(double f);
    void returnHeightChanged(double f);
    void lengthChanged(double f);
    void countItemChanged();
    void speedChanged();
protected:
    void onItemDestoyed(QObject *obj);
    void onItemChanged();
private:
    void _generateMission(VGMissionPlan *fr);
    void _genMissionItem(const QList<VGCoordinate*> &coors);
    int  _getLinePntIndex(int nline, bool bStart = true);
    void _adjustSequence(int beg=0);
    void _supportSegChanged(bool bEnter);
    void _calculatLength();
    void _genTipPoint(VGLandPolyline *ol, int beg, int end);
    void _sendSupport(bool bEnter, VGCoordinate *pnt);
    bool _checkSupport(const QGeoCoordinate &c);
    bool _checkSupportHeight(double f);
    void _genPath();
    void _genMapBoundary();
private:
    QmlObjectListModel      *m_missionItems;
    QVariantList            m_path;
    QList<double>           m_boundarys;
    bool					m_bExecute;
    bool					m_hasSuspend;
    bool					m_msSuspend;
    VGCoordinate            *m_supportEnter;
    VGCoordinate            *m_supportReturn;
    int                     m_beg;
    int                     m_end;
    VGCoordinate            *m_begTip;
    VGCoordinate            *m_endTip;
    double                  m_opHeight;
    double                  m_enterHeight;
    double                  m_returnHeight;
    double                  m_speed;
    double                  m_length;
    double                  m_dOpVoyage;
    int                     m_curRidge;
    VGSupportPolyline       *m_segEnter;
    VGSupportPolyline       *m_segReturn;
    int                     m_iCurExecuteItem;
    MissionItem             *m_return;
    bool                    m_bShowSeq;
    VGPlanningWorker        *m_bdrStruct;
    QGeoCoordinate          m_suspend;
};

#endif // __VGVEHICLE_MISSION_H__
