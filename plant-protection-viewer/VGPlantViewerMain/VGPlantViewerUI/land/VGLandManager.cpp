#include "VGLandManager.h"
#include <QtMath>
#include <QDebug>
#include <QQmlEngine>
#include <QThread>
#include <QDateTime>
#include"VGApplication.h"
#include "VGMapManager.h"
#include "VGLandBoundary.h"
#include "VGMissionPlan.h"
#include "VGGetGpsLocation.h"
#include "VGLandPolygon.h"
#include "VGPlanningWorker.h"
#include "VGGlobalFun.h"
#include "VGBDLocation.h"
#include "VGDbManager.h"
#include "VGNetManager.h"
#include "VGToolBox.h"
#include "VGVehicle.h"
#include "VGCoordinate.h"
#include "VGWayPointPlan.h"
#include "mavlink_types.h"
#include "mavlink.h"

#define GPS_ValideTm 5000

static VGGetGpsLocation *s_getGpsObject = NULL;
static QThread *s_gpsThread = NULL;
static VGPlanningWorker* s_planningWorker = NULL;
static QThread*          s_planningThread = NULL;    //规划线程
static void initPlanWork()
{
    qRegisterMetaType<VGRoute>("VGRoute");
    if (s_planningThread && s_planningWorker)
        return;

    if (!s_planningThread)
        s_planningThread = new QThread;

    if (!s_planningWorker)
        s_planningWorker = new VGPlanningWorker;

    if (s_planningThread && s_planningWorker)
    {
        s_planningWorker->moveToThread(s_planningThread);
        s_planningThread->start();
    }
}

//////////////////////////////////////////////////////////////
VGLandManager::VGLandManager(QObject *parent)
: QObject(parent), m_gptTimeout(10)
, m_landCur(nullptr), m_connectState(-1)
, m_landSurvey(nullptr), m_routeCur(nullptr)
, m_boundaryEdit(nullptr), m_flyRoutePlan(nullptr)
, m_tmLastGps(QDateTime::currentMSecsSinceEpoch())
, m_location(new VGBDLocation), m_wayPointPlan(nullptr)
{
    initPlanWork();
    startGetGps(30);
    m_tmId = startTimer(2500);
    QTimer::singleShot(10, this, [=] {
        connect(qvgApp->mapManager(), &VGMapManager::wpEditChanged, this, [=] {
            if (!qvgApp->mapManager()->IsWayPointEdit())
                SetCurWPPlan(nullptr);
        });
    });
}

VGLandManager::~VGLandManager()
{
    killTimer(m_tmId);
}

void VGLandManager::SetCurCoordinat(const QGeoCoordinate &coor)
{
    if (coor == m_coorCur)
        return;

    m_coorCur = coor;
    emit curCoordinateChanged(coor);
}

VGBDLocation *VGLandManager::GetBDLocation() const
{
    return m_location;
}

void VGLandManager::startGetGps(int t)
{
    initialGPS(this);
    GetGps()->startGetGps(t);
}

void VGLandManager::stopGetGps()
{
    if (GetGps())
        GetGps()->stopGetGps();
}

void VGLandManager::sltSurveyError(int errorInfo)
{
    QString strError = "";
    switch(errorInfo)
    {
    case 1000:
        strError = tr("Open GPS denied");//"无打开GPS的权限"
        break;
    case 1001:
        strError = tr("GPS unserver");//"GPS定位服务未开启"
        break;
    case 1002:
        strError = tr("Open GPS fail");//"打开GPS设备失败"
        break;
    case 1003:
        strError = tr("Open GPS success");//"打开GPS成功"
        break;
    case 1004:
        strError = tr("Open GPS timeout");//"打开GPS设备超时");
        break;
    case 1005:
        strError = tr("No GPS is valid");//"无可用GPS设备"
        break;
    case 1006:
        strError = tr("Open GPS fail,used or other");//"打开GPS设备失败，被占用或者其它错误"
        break;
    case 1007:
        strError = tr("Open position device timeout");//"打开定位设备超时"
        break;
    case 1008:
        strError = tr("Open position device channel error");//"打开定位设备通道错误"
        break;
    case 1009:
        strError = tr("Close position device error");//"关闭定位设备错误"
        break;
    case 1010:
        strError = tr("No survey link");//"没有连接测绘设备"
        break;
    default:
        return;
    }

    setError(strError);
}

bool VGLandManager::isGPSOpened() const
{
    return GetGps() && GetGps()->IsOpen();
}

void VGLandManager::setError(const QString &error)
{
    qvgApp->SetQmlTip(error);
    emit errorChanged(error);
}

QGeoCoordinate VGLandManager::GetCurCoordinate() const
{
    return VGGlobalFunc::gpsCorrect(m_coorCur);
}

int VGLandManager::GetNumbSatlate() const
{
    return m_numbSatlate;
}

const QList<VGLandInformation*> & VGLandManager::Lands() const
{
    return m_lstLand;
}

const QList<VGLandBoundary*> & VGLandManager::Boundaries() const
{
    return m_lstBoundary;
}

const QList<VGMissionPlan*> & VGLandManager::FlyRoutes() const
{
    return m_lstRoute;
}

const QList<VGWayPointPlan*> & VGLandManager::WayPointPlans() const
{
    return m_wpPlans;
}

bool VGLandManager::Contains(const MapAbstractItem *item) const
{
    auto ttp = item ? item->ItemType() : MapAbstractItem::Type_Unknow;
    switch (ttp)
    {
    case MapAbstractItem::Type_LandInfo:
        return m_lstLand.contains(const_cast<VGLandInformation*>((const VGLandInformation*)item));
    case MapAbstractItem::Type_LandBoundary:
        return m_lstBoundary.contains(const_cast<VGLandBoundary*>((const VGLandBoundary*)item));
    case MapAbstractItem::Type_MissionInfo:
        return m_lstRoute.contains(const_cast<VGMissionPlan*>((const VGMissionPlan*)item));
    case MapAbstractItem::Type_WayPointPlan:
        return m_wpPlans.contains(const_cast<VGWayPointPlan*>((const VGWayPointPlan*)item));
    default:
        break;
    }
    return false;
}

bool VGLandManager::IsCurCoordValid() const
{
    return QDateTime::currentMSecsSinceEpoch() - m_tmLastGps < GPS_ValideTm;
}

void VGLandManager::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_tmId)
    {
        qint64 tm = QDateTime::currentMSecsSinceEpoch() - m_tmLastGps;
        if (tm > GPS_ValideTm && tm < GPS_ValideTm * 2)
            emit curCoordValidChanged(false);
    }
    else
    {
        QObject::timerEvent(e);
    }
}

int VGLandManager::landCount() const
{
    return m_lstLand.count();
}

VGMissionPlan *VGLandManager::preparePlanRoute(VGLandBoundary *bdy)
{
    if (!m_flyRoutePlan)
    {
        m_flyRoutePlan = _getPlanFlyRoute(bdy);
        PreparePlanRoute(m_flyRoutePlan);
    }

    if (m_flyRoutePlan)
        m_flyRoutePlan->Show(true);

    if (m_routeCur)
    {
        if (Indexof(m_routeCur) >= 0)
            m_routeCur->SetSelected(false);

        SetCurFlyRoute(NULL);
    }
    return m_flyRoutePlan;
}

VGWayPointPlan *VGLandManager::preparePlanWayPoint()
{
    SetCurWPPlan(nullptr);
    if (m_wayPointPlan =  new VGWayPointPlan(this))
    {
        connect(m_wayPointPlan, &VGWayPointPlan::wayPointFinished, this, &VGLandManager::onPlanFinished, Qt::UniqueConnection);
        connect(m_wayPointPlan, &QObject::destroyed, this, &VGLandManager::onChildDestroyed, Qt::UniqueConnection);
        connect(m_wayPointPlan, &VGWayPointPlan::selectedChanged, this, &VGLandManager::onSelectedChanged, Qt::UniqueConnection);
    }

    if (m_wayPointPlan)
        m_wayPointPlan->Show(true);

    emit curWPPlanChanged(m_wayPointPlan);
    return m_wayPointPlan;
}

VGLandInformation *VGLandManager::surveyLand()
{
    if (!m_landSurvey)
    {
        VGLandInformation *tmp = _getLandInformation();
        if (!tmp)
            return tmp;

        m_landSurvey = tmp;
        tmp->Show(true);
    }
    return m_landSurvey;
}

VGLandBoundary *VGLandManager::editBoundary(MapAbstractItem *item)
{
    if (m_boundaryEdit)
        RELEASEPOINTER(m_boundaryEdit);

    if (item && item->ItemType() == MapAbstractItem::Type_LandBoundary)
        m_boundaryEdit = (VGLandBoundary*)item->Clone();
    else
        m_boundaryEdit = _getBoundary();

    if (m_boundaryEdit)
    {
        if (item && item->ItemType() == MapAbstractItem::Type_LandInfo)
            m_boundaryEdit->SetBelongedLand((VGLandInformation*)item);
        connect(m_boundaryEdit, &VGLandBoundary::editFinished, this, &VGLandManager::onEditFinished, Qt::UniqueConnection);
        connect(m_boundaryEdit, &VGLandBoundary::destroyed, this, &VGLandManager::onChildDestroyed, Qt::UniqueConnection);
        connect(m_boundaryEdit, &VGLandBoundary::selectedChanged, this, &VGLandManager::onSelectedChanged, Qt::UniqueConnection);
        m_boundaryEdit->SetVisible(true);
        m_boundaryEdit->SetShowType(MapAbstractItem::Show_LineAndPoint);
        m_boundaryEdit->SetSelected(true);
    }

    return m_boundaryEdit;
}

void VGLandManager::quitOperation()
{
    VGMapManager *mm = qvgApp->mapManager();
    MapAbstractItem *item = mm ? mm->GetSelecedItem(MapAbstractItem::Type_MissionInfo) : NULL;
    if (VGMissionPlan *rt = dynamic_cast<VGMissionPlan*>(item))
        rt->SetSelected(false);
    if (auto wp = dynamic_cast<VGWayPointPlan*>(item))
        wp->SetSelected(false);
}

const QMap<QString, uint16_t> &VGLandManager::getMissionCmdDiscs()
{
    static QMap<QString, uint16_t> sDscs = { { tr("WAYPOINT"), MAV_CMD_NAV_WAYPOINT },
        { tr("LoiterTime"), MAV_CMD_NAV_LOITER_TIME },
        { tr("Ret2Lnch"), MAV_CMD_NAV_RETURN_TO_LAUNCH },
        { tr("LAND"), MAV_CMD_NAV_LAND },
        { tr("TAKEOFF"), MAV_CMD_NAV_TAKEOFF },
        { tr("LAND_LOCAL"), MAV_CMD_NAV_LAND_LOCAL },
        { tr("FOLLOW"), MAV_CMD_NAV_FOLLOW } };
    return sDscs;
}

QStringList VGLandManager::missionTypeNames()const
{
    static QStringList strLs = { getMissionCmdDiscs().key(MAV_CMD_NAV_WAYPOINT), getMissionCmdDiscs().key(MAV_CMD_NAV_LOITER_TIME),
        getMissionCmdDiscs().key(MAV_CMD_NAV_RETURN_TO_LAUNCH), getMissionCmdDiscs().key(MAV_CMD_NAV_LAND),
        getMissionCmdDiscs().key(MAV_CMD_NAV_TAKEOFF), getMissionCmdDiscs().key(MAV_CMD_NAV_LAND_LOCAL), 
        getMissionCmdDiscs().key(MAV_CMD_NAV_FOLLOW) };
    return strLs;
}

const QMap<QString, uint16_t> &VGLandManager::getMissionFrameDiscs()
{
    static QMap<QString, uint16_t> sDscs = { { VGLandManager::tr("MAV_FRAME_GLOBAL"), MAV_FRAME_GLOBAL }
        , { VGLandManager::tr("MAV_FRAME_LOCAL_NED"), MAV_FRAME_LOCAL_NED }
        , { VGLandManager::tr("MAV_FRAME_MISSION"), MAV_FRAME_MISSION }
        , { VGLandManager::tr("MAV_FRAME_GLOBAL_RELATIVE_ALT"), MAV_FRAME_GLOBAL_RELATIVE_ALT }
        , { VGLandManager::tr("MAV_FRAME_LOCAL_ENU"), MAV_FRAME_LOCAL_ENU }
        , { VGLandManager::tr("MAV_FRAME_GLOBAL_INT"), MAV_FRAME_GLOBAL_INT }
        , { VGLandManager::tr("MAV_FRAME_GLOBAL_RELATIVE_ALT_INT"), MAV_FRAME_GLOBAL_RELATIVE_ALT_INT }
        , { VGLandManager::tr("MAV_FRAME_LOCAL_OFFSET_NED"), MAV_FRAME_LOCAL_OFFSET_NED }
        , { VGLandManager::tr("MAV_FRAME_BODY_NED"), MAV_FRAME_BODY_NED }
        , { VGLandManager::tr("MAV_FRAME_BODY_OFFSET_NED"), MAV_FRAME_BODY_OFFSET_NED }
        , { VGLandManager::tr("MAV_FRAME_GLOBAL_TERRAIN_ALT"), MAV_FRAME_GLOBAL_TERRAIN_ALT }
        , { VGLandManager::tr("MAV_FRAME_GLOBAL_TERRAIN_ALT_INT"), MAV_FRAME_GLOBAL_TERRAIN_ALT_INT }
        , { VGLandManager::tr("MAV_FRAME_BODY_FRD"), MAV_FRAME_BODY_FRD }
    };
    return sDscs;
}

QStringList VGLandManager::missionFrameNames() const
{
    return getMissionFrameDiscs().keys();
}

void VGLandManager::onEditFinished(VGLandBoundary *bd)
{
    if (!bd)
        return;

    if (bd == m_boundaryEdit)
    {
        m_boundaryEdit = NULL;
        bd->Show(true);
        bd->SetSelected(true);
    }
}

void VGLandManager::onGpsPosition(double lat, double lon, double alt, int sat)
{
    SetCurCoordinat(QGeoCoordinate(lat, lon, alt));
    qint64 tm = QDateTime::currentMSecsSinceEpoch();
    bool bValidChaged = tm - m_tmLastGps > GPS_ValideTm;
    m_tmLastGps = tm;
    if (sat != m_numbSatlate)
    {
        m_numbSatlate = sat;
        emit numbSatlateChanged(sat);
    }
    if (bValidChaged)
        emit curCoordValidChanged(true);
}

void VGLandManager::onPlanFinished()
{
    if (m_flyRoutePlan == sender())
    {
        m_lstRoute << m_flyRoutePlan;
        m_flyRoutePlan->Show(true);
        m_flyRoutePlan->SetSelected(true);
        m_flyRoutePlan = nullptr;
    }
    else if (m_wayPointPlan == sender())
    {
        m_wayPointPlan->SetSelected(true);
        AddChild(m_wayPointPlan);
    }
}

VGLandInformation * VGLandManager::GetCurLand() const
{
    return m_landCur;
}

QString VGLandManager::GetUserId() const
{
	return qvgApp->GetUserId();
}

void VGLandManager::uploadLandInfo(MapAbstractItem::MapItemType tp, const MapAbstractItem *parent)
{
    if (VGDbManager *db = qvgApp->dbManager())
        db->QueryItems(tp, parent);
}

VGMissionPlan *VGLandManager::GetCurFlyRoute() const
{
    return m_routeCur;
}

VGWayPointPlan * VGLandManager::GetCurWPPlan() const
{
    return m_wayPointPlan;
}

void VGLandManager::SetCurFlyRoute(VGMissionPlan *rt)
{
    if (m_routeCur == rt)
        return;

    if (m_routeCur)
        m_routeCur->SetSelected(false);

    m_routeCur = rt;
    emit curFlyRouteChanged(rt);
}

void VGLandManager::SetCurWPPlan(VGWayPointPlan *rt)
{
    if (m_wayPointPlan == rt)
        return;

    if (m_wayPointPlan)
    {
        m_wayPointPlan->SetSelected(false);
        if (!m_wpPlans.contains(m_wayPointPlan))
            m_wayPointPlan->deleteLater();
    }
    m_wayPointPlan = rt;
    emit curWPPlanChanged(rt);
}

QList<VGMissionPlan*> VGLandManager::GetRoutesOfBoundary(VGLandBoundary *bdr)
{
    QList<VGMissionPlan*> ret;
    if (bdr)
    {
        foreach(VGMissionPlan *bdy, m_lstRoute)
        {
            if (bdy->GetBelongedBoundary() == bdr)
                ret << bdy;
        }
    }
    return ret;
}

void VGLandManager::BoundaryChanged(const QList<double> &bdr)
{
    if (bdr.count() != 4)
        return;

    emit boundaryCoordinateChanged(bdr.at(0), bdr.at(1), bdr.at(2), bdr.at(3));
}

int VGLandManager::Indexof(VGMissionPlan *rt)
{
    return m_lstRoute.indexOf(rt);
}

void VGLandManager::AddChild(MapAbstractItem *item)
{
    if (!item)
        return;

    if (item->ItemType() == MapAbstractItem::Type_LandInfo)
        m_lstLand << (VGLandInformation*)item;
    else if (item->ItemType() == MapAbstractItem::Type_LandBoundary)
        m_lstBoundary << (VGLandBoundary*)item;
    else if (item->ItemType() == MapAbstractItem::Type_MissionInfo)
        m_lstRoute << (VGMissionPlan*)item;
    else if (item->ItemType() == MapAbstractItem::Type_WayPointPlan)
        m_wpPlans << (VGWayPointPlan*)item;
    else
        return;

    qvgApp->mapManager()->InsertItem(item);
    connect(item, &MapAbstractItem::selectedChanged, this, &VGLandManager::onSelectedChanged, Qt::UniqueConnection);
    connect(item, &QObject::destroyed, this, &VGLandManager::onChildDestroyed, Qt::UniqueConnection);
}

void VGLandManager::InitialNetWork(VGNetManager *nm)
{
    connect(nm, &VGNetManager::sigQueryItem, this, &VGLandManager::onQueryItem, Qt::UniqueConnection);
}

VGLandBoundary *VGLandManager::getVGLandBoundaryById(const QString &id)
{
    for (auto bdr : m_lstBoundary)
    {
        if(bdr->GetBoundaryId() == id)
            return bdr;
    }
    return nullptr;
}

VGLandInformation * VGLandManager::Clone(VGLandInformation *item, bool bNew)
{
    if (!item)
        return nullptr;

    if (VGLandInformation *land = new VGLandInformation(*item))
    {
        if (bNew)
        {
            land->setActualSurveyId(QString());
            land->SetUploaded(false);
            land->SetSaveLocal(false);
            land->SetSurveyTime(0);
        }

        connect(land, &VGLandInformation::selectedChanged, this, &VGLandManager::onSelectedChanged, Qt::UniqueConnection);
        connect(land, &QObject::destroyed, this, &VGLandManager::onChildDestroyed, Qt::UniqueConnection);
        return appedSurveyLand(land, bNew) ? land : NULL;
    }
    return NULL;
}

VGLandBoundary *VGLandManager::Clone(VGLandBoundary *item, VGLandInformation *parent)
{
    if (!item)
        return NULL;

    if (VGLandBoundary *bdy = new VGLandBoundary(*(VGLandBoundary*)item))
    { 
        connect(bdy, &VGLandBoundary::selectedChanged, this, &VGLandManager::onSelectedChanged, Qt::UniqueConnection);
        connect(bdy, &QObject::destroyed, this,  &VGLandManager::onChildDestroyed, Qt::UniqueConnection);
        bdy->SetBelongedLand(parent);

        return appendBoundary(bdy) ? bdy : NULL;
    }
    return NULL;
}

VGMissionPlan *VGLandManager::Clone(VGMissionPlan *item, VGLandBoundary *p)
{
    if (!item)
        return NULL;

    if (VGMissionPlan *ft = new VGMissionPlan(*(VGMissionPlan*)item))
    {
        ft->setBelongBoundary(p);
        connect(ft, &VGMissionPlan::selectedChanged, this, &VGLandManager::onSelectedChanged, Qt::UniqueConnection);
        connect(ft, &VGMissionPlan::destroyed, this, &VGLandManager::onChildDestroyed, Qt::UniqueConnection);
        return appendRoute(ft) ? ft : NULL;
    }
    return NULL;
}

VGLandInformation *VGLandManager::GetSurveyLand() const
{
    return m_landSurvey;
}

void VGLandManager::SetCurLand(VGLandInformation *land)
{
    if (land == m_landCur)
        return;
    m_landCur = land;
    emit curLandChanged(land);
}

void VGLandManager::onChildDestroyed()
{
    QObject *obj = sender();
    if (m_landSurvey == obj)
        m_landSurvey = nullptr;
    if (m_landCur == obj)
        m_landCur = nullptr;
    if (m_boundaryEdit == obj)
        m_boundaryEdit = nullptr;
    if (m_routeCur == obj)
        m_routeCur = nullptr;
    if (m_flyRoutePlan == obj)
        m_flyRoutePlan = nullptr;
    if (m_wayPointPlan == obj)
        m_wayPointPlan = nullptr;

	m_lstLand.removeAll((VGLandInformation*)obj);
    m_lstBoundary.removeAll((VGLandBoundary*)obj);
    m_lstRoute.removeAll((VGMissionPlan*)obj);
    m_wpPlans.removeAll((VGWayPointPlan*)obj);
}

void VGLandManager::onLandSurveyed(VGLandInformation *land)
{
    if (land && !m_lstLand.contains(land))
        m_lstLand.append(land);

    if (m_landSurvey == land)
    {
        m_landSurvey = NULL;
        land->Show(true);
        land->SetSelected(true);
    }
}

void VGLandManager::onSelectedChanged(bool b)
{
    if (!b)
        return;

    if (MapAbstractItem *item = dynamic_cast<MapAbstractItem*>(sender()))
    {
        if (item->ItemType() == MapAbstractItem::Type_LandInfo)
            m_landCur = (VGLandInformation *)item;
        else if (item->ItemType() == MapAbstractItem::Type_MissionInfo)
            m_routeCur = (VGMissionPlan*)item;
        else if (item->ItemType() == MapAbstractItem::Type_WayPointPlan)
            SetCurWPPlan((VGWayPointPlan*)item);
    }
}

VGLandInformation *VGLandManager::_getLandInformation()
{
    VGLandInformation *ret = new VGLandInformation(this);
    if (ret)
    {
        connect(ret, &VGLandInformation::selectedChanged, this, &VGLandManager::onSelectedChanged, Qt::UniqueConnection);
        connect(ret, &VGLandInformation::destroyed, this, &VGLandManager::onChildDestroyed, Qt::UniqueConnection);
    }

    return ret;
}

VGLandBoundary * VGLandManager::_getBoundary()
{
    if (m_boundaryEdit && !m_lstBoundary.contains(m_boundaryEdit))
    {
        delete m_boundaryEdit;
        m_boundaryEdit = NULL;
    }

    return new VGLandBoundary(this);
}

MapAbstractItem *VGLandManager::findItem(const DescribeMap &dsc) const
{
    for (auto rt : m_lstRoute)
    {
        DescribeMap tmp;
        VGGlobalFunc::initialItemDescribe(tmp, *rt);
        if (tmp == dsc)
            return rt;
    }
    for (auto bdy : m_lstBoundary)
    {
        DescribeMap tmp;
        VGGlobalFunc::initialItemDescribe(tmp, *bdy);
        if (tmp == dsc)
            return bdy;
    }
    for (auto land : m_lstLand)
    {
        DescribeMap tmp;
        VGGlobalFunc::initialItemDescribe(tmp, *land);
        if (tmp == dsc)
            return land;
    }
    return NULL;
}

VGMissionPlan * VGLandManager::_getPlanFlyRoute(VGLandBoundary *bdy)
{
    if (VGMissionPlan *tmp = new VGMissionPlan(bdy))
    {
        connect(tmp, &VGMissionPlan::planRouteFinished, this, &VGLandManager::onPlanFinished, Qt::UniqueConnection);
        connect(tmp, &VGMissionPlan::destroyed, this, &VGLandManager::onChildDestroyed, Qt::UniqueConnection);
        connect(tmp, &VGMissionPlan::selectedChanged, this, &VGLandManager::onSelectedChanged, Qt::UniqueConnection);
        return tmp;
    }

    return NULL;
}

void VGLandManager::onQueryItem(MapAbstractItem *item, const DescribeMap &dsc)
{
    if (!item)
        return;

    MapAbstractItem::MapItemType tp = item->ItemType();
    if (tp != MapAbstractItem::Type_LandInfo && tp != MapAbstractItem::Type_LandBoundary && tp != MapAbstractItem::Type_MissionInfo)
        return;

    DescribeMap tmp = dsc;
    VGGlobalFunc::initialItemDescribe(tmp, *item);
    if (!findItem(tmp))
    {
        if (tp == MapAbstractItem::Type_LandInfo)
            Clone((VGLandInformation*)item);
        else if (tp == MapAbstractItem::Type_LandBoundary)
            Clone((VGLandBoundary*)item, qobject_cast<VGLandInformation*>(item->FindParentByProperty(dsc)));
        else if (tp == MapAbstractItem::Type_MissionInfo)
            Clone((VGMissionPlan*)item, qobject_cast<VGLandBoundary*>(item->FindParentByProperty(dsc)));
    }

    item->deleteLater();
}

void VGLandManager::initialGPS(VGLandManager *mgr)
{
    if (!s_getGpsObject || !s_getGpsObject)
    {
        if (!s_getGpsObject)
            s_getGpsObject = new VGGetGpsLocation;
        if (!s_gpsThread)
            s_gpsThread = new QThread;

        if (s_getGpsObject && s_gpsThread)
            s_getGpsObject->moveToThread(s_gpsThread);
        if (m_location)
            m_location->moveToThread(s_gpsThread);
    }

    if (!s_gpsThread->isRunning())
    {
        connect(s_getGpsObject, &VGGetGpsLocation::errorInfoChanged, mgr, &VGLandManager::sltSurveyError, Qt::UniqueConnection);
        connect(s_getGpsObject, &VGGetGpsLocation::sigGetGpsCoordinate, mgr, &VGLandManager::onGpsPosition, Qt::UniqueConnection);
        s_gpsThread->start();
    }
}

bool VGLandManager::appedSurveyLand(VGLandInformation *land, bool b)
{
    if (!land)
        return false;

    QString strId = land->actualSurveyId();
    if (!strId.isEmpty())
    {
        for (VGLandInformation* item : m_lstLand)
        {
            if (item->actualSurveyId() == strId)
            {
                land->deleteLater();
                return false;
            }
        }
    }

    m_lstLand.append(land);
    qvgApp->mapManager()->InsertItem(land);
    if (!land->IsSaveLocal() && !b)
        land->save(false);
    return true;
}


bool VGLandManager::appendBoundary(VGLandBoundary *bdy)
{
    if (!bdy)
        return false;

    QString strId = bdy->GetBoundaryId();
    if (!strId.isEmpty())
    {
        for (VGLandBoundary* item : m_lstBoundary)
        {
            if (item->GetBoundaryId() == strId)
            {
                bdy->deleteLater();
                return false;
            }
        }
    }

    m_lstBoundary.append(bdy);
    qvgApp->mapManager()->InsertItem(bdy);
    if (!bdy->IsSaveLocal())
        bdy->save(false);
	return true;
}

bool VGLandManager::appendRoute(VGMissionPlan *fr)
{
    if (!fr)
        return false;

    QString strId = fr->GetActId();
    if(!strId.isEmpty())
    {
        for (VGMissionPlan* item : m_lstRoute)
        {
            if (item->GetActId() == strId)
            {
                fr->deleteLater();
                return false;
            }
        }
    }

    m_lstRoute.append(fr);
    qvgApp->mapManager()->InsertItem(fr);
    if (!fr->IsSaveLocal())
        fr->save(false);

    return true;
}

void VGLandManager::CloseGPS()
{
    if (s_getGpsObject)
	{
		s_getGpsObject->deleteLater();
		s_gpsThread->deleteLater();
		s_getGpsObject = NULL;
		s_gpsThread = NULL;
    }
}

void VGLandManager::PreparePlanRoute(VGMissionPlan *fr)
{
    if (fr)
    {
        connect(s_planningWorker, &VGPlanningWorker::planFinished, fr, &VGMissionPlan::showPlanningResult, Qt::UniqueConnection);
        s_planningWorker->BoundaryPlan(fr, fr->m_homePoint->GetGpsCoordinate());
    }
}

VGPlanningWorker *VGLandManager::PlanningWorker()
{
    return s_planningWorker;
}

VGGetGpsLocation *VGLandManager::GetGps()
{
    return s_getGpsObject;
}
