#ifndef VGLANDBLOCKOBJECT_H
#define VGLANDBLOCKOBJECT_H

#include "VGLandInformation.h"

class VGGetGpsLocation;
class VGLandInformation;
class VGLandBoundary;
class VGMissionPlan;
class VGWayPointPlan;
class VGBDLocation;
class VGNetManager;
class VGPlanningWorker;

class VGLandManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QGeoCoordinate curGPS READ GetCurCoordinate NOTIFY curCoordinateChanged)
    Q_PROPERTY(bool curCoordValid READ IsCurCoordValid NOTIFY curCoordValidChanged)
    Q_PROPERTY(bool isGPSOpened READ isGPSOpened CONSTANT)
    Q_PROPERTY(int landCount READ landCount CONSTANT)
    Q_PROPERTY(int numbSatlate READ GetNumbSatlate NOTIFY numbSatlateChanged)
    Q_PROPERTY(VGLandInformation* curLand READ GetCurLand NOTIFY curLandChanged)
    Q_PROPERTY(VGMissionPlan* curFlyRoute READ GetCurFlyRoute WRITE SetCurFlyRoute NOTIFY curFlyRouteChanged)
    Q_PROPERTY(VGWayPointPlan* curWPPlan READ GetCurWPPlan WRITE SetCurWPPlan NOTIFY curWPPlanChanged)
public:
    explicit VGLandManager(QObject *parent = 0);
    ~VGLandManager();

    bool    isGPSOpened() const;
    void    setError(const QString &error);
    void    SetCurCoordinat(const QGeoCoordinate &coor);
    VGBDLocation *GetBDLocation()const;

    Q_INVOKABLE void    startGetGps(int timeOut);       //启动GPS定位功能
    Q_INVOKABLE void    stopGetGps();                   //停止定位功能

    int landCount() const; //我的地块中地块数
    QString GetUserId()const;
    void uploadLandInfo(MapAbstractItem::MapItemType tp, const MapAbstractItem *parent=NULL);
    void SetCurFlyRoute(VGMissionPlan *rt);
    void SetCurWPPlan(VGWayPointPlan *rt);
    QList<VGMissionPlan*> GetRoutesOfBoundary(VGLandBoundary *bdr);
    void  BoundaryChanged(const QList<double> &bdr);
    int   Indexof(VGMissionPlan *rt);
    void  AddChild(MapAbstractItem *item);
    void  InitialNetWork(VGNetManager *nm);
    VGLandBoundary * getVGLandBoundaryById(const QString &id);
    VGLandInformation *Clone(VGLandInformation *item, bool bNew=false);
    VGLandBoundary *Clone(VGLandBoundary *item, VGLandInformation *p);
    VGMissionPlan *Clone(VGMissionPlan *item, VGLandBoundary *p);
    VGLandInformation *GetSurveyLand()const;
    QGeoCoordinate GetCurCoordinate() const;
    int GetNumbSatlate()const;
    const QList<VGLandInformation*> &Lands()const;
    const QList<VGLandBoundary*> &Boundaries()const;
    const QList<VGMissionPlan*> &FlyRoutes()const;
    const QList<VGWayPointPlan*> &WayPointPlans()const;
    bool Contains(const MapAbstractItem *item)const;
public:
    static void CloseGPS();
    static VGGetGpsLocation *GetGps();
    static void PreparePlanRoute(VGMissionPlan *fr);
    static VGPlanningWorker *PlanningWorker();
    static const QMap<QString, uint16_t> &getMissionCmdDiscs();
    static const QMap<QString, uint16_t> &getMissionFrameDiscs();
protected:
    //只允许Qml调用
    Q_INVOKABLE QStringList missionTypeNames()const;
    Q_INVOKABLE QStringList missionFrameNames()const;
    Q_INVOKABLE  VGMissionPlan *preparePlanRoute(VGLandBoundary *bdy);
    Q_INVOKABLE  VGWayPointPlan *preparePlanWayPoint();
    Q_INVOKABLE VGLandInformation *surveyLand();
    Q_INVOKABLE VGLandBoundary *editBoundary(MapAbstractItem *item);
    Q_INVOKABLE void quitOperation();
    VGMissionPlan *GetCurFlyRoute()const;
    VGWayPointPlan *GetCurWPPlan()const;
    VGLandInformation *GetCurLand()const;
    void SetCurLand(VGLandInformation *land); 
    bool IsCurCoordValid()const;

    //overload
    void timerEvent(QTimerEvent *e);
signals:
    void    curCoordinateChanged(const QGeoCoordinate &coor);
    void    errorChanged(const QString &strError);
    void    boundaryCoordinateChanged(double e, double w, double s, double n);
    void    curFlyRouteChanged(VGMissionPlan *rt);
    void    curWPPlanChanged(VGWayPointPlan *rt);
    void    curLandChanged(VGLandInformation *land);
    void    numbSatlateChanged(int numb);
    void    curCoordValidChanged(bool b);
public slots:
    void    onQueryItem(MapAbstractItem *item, const DescribeMap &dsc);
    void    sltSurveyError(int errorInfo);
protected slots :
    void    onChildDestroyed();
    void    onSelectedChanged(bool b);
    void    onLandSurveyed(VGLandInformation *land);//地块测绘完成
    void    onEditFinished(VGLandBoundary *bd);
    void    onGpsPosition(double lat, double lon, double alt, int sat);
    void    onPlanFinished();
private:
    VGLandInformation *_getLandInformation();
    VGLandBoundary    *_getBoundary();
    MapAbstractItem   *findItem(const DescribeMap &dsc)const;
    VGMissionPlan     *_getPlanFlyRoute(VGLandBoundary *bdy);
    void initialGPS(VGLandManager *mgr);
    bool appedSurveyLand(VGLandInformation *land, bool b=true);
    bool appendBoundary(VGLandBoundary *bdy);
    bool appendRoute(VGMissionPlan *fr);
private:
    int                                 m_tmId;
	int                                 m_gptTimeout;       //gps超时时间
	int                                 m_connectState;
    int                                 m_numbSatlate;      //卫星数
    QGeoCoordinate                      m_coorCur;
    qint64                              m_tmLastGps;

    //
    QList<VGLandInformation*>           m_lstLand;          //地块列表
    QList<VGLandBoundary*>              m_lstBoundary;      //地边列表
    QList<VGMissionPlan*>               m_lstRoute;         //规划列表
    QList<VGWayPointPlan*>              m_wpPlans;          //WayPoint航线列表
    VGLandInformation                   *m_landCur;         //当前地块
    VGLandInformation                   *m_landSurvey;      //当前测绘地块
    VGMissionPlan                       *m_routeCur;        //当前航线规划
    VGMissionPlan                       *m_flyRoutePlan;

    VGWayPointPlan                      *m_wayPointPlan;//当前航线规划

    VGLandBoundary                      *m_boundaryEdit;    //编辑地边图
    VGBDLocation                        *m_location;
};

#endif // VGLANDBLOCKOBJECT_H
