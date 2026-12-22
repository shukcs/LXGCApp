import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Controls 1.4
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2
import QtLocation       5.5
import QtPositioning    5.5

import VGGroundControl   1.0

/*
  * 子页面：我的作业子页面
  *
*/
Page {
    id: opRoot
    property var planEdit: null
    property var routeSelected: null
    property bool bShowCenter: false
    property var curPlant: plantManager.currentPlant
    property var shrinkPage: null
    property var pageParam: null
    function clearShowMsgItem() {
        vgPopupMsg.clearItem()
    }

    function enterMission(bM) {
        if (bM) {
            mapManager.showMission = true
            missionCtrl.setOperationRoute(routeSelected)
        }
        else {
            mapManager.showMission = false
        }

        mapRect.setBtnVisible("mission", !bM)
        mapRect.setBtnVisible("operation", bM)
        missionCtrl.curOp = 0
    }
    function finish(accept, id) {
        if (id === 0) {
            if (accept && planEdit) {
                planEdit.selected = false
                if (planEdit.itemType!==MapAbstractItem.Type_WayPointPlan)
                    planEdit.releaseSafe()
                planEdit = null
            }
            if (accept)
                planCtrl.bEditValue = false
        }
        else if (id === 1 && accept) {
            plantManager.shutdown()
        }
        else if (id === 2 && accept) {
            curPlant.arm = true
        }
        else if (id === 3 && accept) {
            plantManager.disarm()
        }
        else if (id === 4 && accept) {
            if (!pageParam) {//作为自页存在
                pageParam = parameterCom.createObject(opRoot)
                vgMainPage.addQmlObject(pageParam, opRoot)
            }
            vgMainPage.curQmlPage = pageParam
        }
    }
    function backQml() {
        mapRect.setBtnVisible("mission", true)
        mapRect.setBtnVisible("operation", false)
        routeSelected = null
        landManager.quitOperation()
        vgMainPage.onSigBack()
        mapManager.showMission = false
        mapManager.wpEdit = false
    }
    Component{
        id: routeInfoCom
        RouteInfoEdit{
            onClickedOK:  {
                enterMission(false)
                planEdit = rt
                planCtrl.initial()
            }
        }
    }
    Component{
        id: wpPlanEditCom
        WPPlanInfoEdit {
            onClickedOK:  {
                enterMission(false)
                planEdit = rt       
                wpPlanCtrl.wplan = rt
                wpPlanCtrl.initial(false)
            }
        }
    }
    Component{
        id: routeDetailCom
        LandRouteOption {
            contendWidth:   opRoot.width/2
            onOpration:  {
                routeSelected = flyRoute
                enterMission(true)
            }
        }
    }
    Component{
        id: parameterCom
        ParameterView {}
    }
    Component{
        id: groundSetting
        GroundSetting {}
    }
    Component{
        id: testMotorCom
        TestMotorPage {}
    }
    Component{
        id: vgTipCom
        VGTip {
            strTitle:   qsTr("Tip")//qsTr("提示")
            onFinished: finish(accept, id)
        }
    }
    Component{
        id: bounarySelctCom
        LandManager {
            anchors.fill: parent
            bCanEdit: false
            onBoundarySelected: {
                if (bdr.itemType !== MapAbstractItem.Type_LandBoundary || !planEdit)
                    return
                planEdit.setBelongBoundary(bdr)
                bdr.showType = MapAbstractItem.Show_Line
            }
        }
    }
    Component{
        id: bltSettingsCom
        BluetoothSettings {}
    }
    Component{
        id: shrinkEdgeCom
        VGEdgeShrink {}
    }
    Component {
        id: magneticTip
        VGTip2 {
            strTip:   qsTr("While correct, Uav auto fly and rotate correct magnetic compass, ensure uav in safe area!")//"校准过程中,飞机将自动起飞,在空中水平转动校准磁罗盘,请处于安全区域!"
            onFinished: {
                if (accept)
                    plantManager.magnetic()
                vgMainPage.onSigBack()
            }
        }
    }

    VGMap{
        id:             mapRect
        anchors.fill:   parent
        fScaleBottom:   rctBottom.height
        fBtnTop:        headerRct.height
        bOptionEnable:  plantManager.connected
        //bDrawCenter:    missionCtrl.visible && missionCtrl.curOp===2
        function prcsClickBtn(txt) {
            if (txt === "blueTooth"){
                var page = bltSettingsCom.createObject(opRoot)
                vgMainPage.curQmlPage = page
            }
            else if (txt === "clear") {
                plantManager.clear()
            }
            else if (txt === "mission") {
                if (!planEdit && curPlant) {
                    plantManager.mission = true
                    enterMission(true)
                    missionCtrl.enterVMission()
                }
            }
            else if (txt === "operation") {
                enterMission(false)
            }
            else if (txt === "shutdown") {
                var v = vgTipCom.createObject(opRoot)
                v.strTip = qsTr("Uav reboot, Do you confirm?")//"是否确认重启飞控？"
                v.idTip = 1
                vgMainPage.curQmlPage = v
            }
            else if (txt === qsTr("Test pump")) {//"测试水泵"
                plantManager.testPump()
            }
            else if (txt === qsTr("Test motor")) {//"测试电机"
                vgMainPage.curQmlPage = testMotorCom.createObject(opRoot)
            }
            else if (txt === qsTr("Disarm")) {//加锁
                var vLock = vgTipCom.createObject(opRoot)
                vLock.strTip = qsTr("Is Uav disarm?")//"是否确认加锁？"
                vLock.idTip = 3
                vgMainPage.curQmlPage = vLock
            }
            else if (txt === qsTr("Return")) {//"返航"
                if (curPlant)
                    curPlant.flightMode = "RTL"
            }
            else if (txt === qsTr("Hold")) {//"悬停"
                if (curPlant)
                    curPlant.flightMode = "POSHOLD"
            }
            else if (txt === qsTr("Land")) {//"迫降"
                if (curPlant)
                    curPlant.flightMode = "LAND"
            }
            else if (txt === qsTr("Parameter setting")) {//参数设置
                finish(true, 4)
            }
            else if (txt === qsTr("Imitation setting")) {//"仿地设置"
               vgMainPage.curQmlPage =  groundSetting.createObject(opRoot)
            }
            else if (txt === qsTr("Auto magic correct")) {//"空中校磁"
               vgMainPage.curQmlPage =  magneticTip.createObject(opRoot)
            }
        }
        signal shrinkEdgeSelected()
        MapItemView {//飞机Home点
            model:    mapManager.getSpecItems(MapAbstractItem.Type_Home)
            delegate: MapQuickItem{
                anchorPoint {x: homeImg.width/2; y: homeImg.height}
                coordinate :     object.coordinate
                visible:         object.selected (mapManager.showMission || mapManager.wpEdit)
                z:               104
                sourceItem: VGImage {
                    id:     homeImg
                    height:     30
                    width:      height
                    iconName:   "H"
                    bMosEnable: false
                }
            }
        }
        MapItemView {//飞机中断点
            model:    mapManager.getSpecItems(MapAbstractItem.Type_ContinueFly)
            delegate: MapQuickItem{
                anchorPoint {x: imgCtn.width/2; y: imgCtn.height}
                coordinate :     object.coordinate
                z:               104
                sourceItem: VGImage {
                    id:         imgCtn
                    height:     30
                    width:      height
                    iconName:   "C"
                    bMosEnable: false
                }
            }
        }  
        MapItemView {//AB点中断点
            model:    mapManager.getSpecItems(MapAbstractItem.Type_ABContinueFly)
            delegate: MapQuickItem{
                anchorPoint {x: imgABCtn.width/2; y: imgABCtn.height}
                coordinate :     object.coordinate
                z:               104
                sourceItem: VGImage {
                    id:         imgABCtn
                    height:     30
                    width:      height
                    iconName:   "ABC"
                    bMosEnable: false
                }
            }
        }
        MapItemView {//飞机AB点A点
            model:    mapManager.getSpecItems(MapAbstractItem.Type_APoint)
            delegate: MapQuickItem{
                anchorPoint {x: imgAtn.width/2; y: imgAtn.height}
                coordinate :     object.coordinate
                z:               104
                sourceItem: VGImage {
                    id:         imgAtn
                    height:     30
                    width:      height
                    iconName:   "A"
                    bMosEnable: false
                }
            }
        }
        MapItemView {//飞机AB点B点
            model:    mapManager.getSpecItems(MapAbstractItem.Type_BPoint)
            delegate: MapQuickItem{
                anchorPoint {x: imgBtn.width/2; y: imgBtn.height}
                coordinate :     object.coordinate
                z:               104
                sourceItem: VGImage {
                    id:         imgBtn
                    height:     30
                    width:      height
                    iconName:   "B"
                    bMosEnable: false
                }
            }
        }
        MapItemView {//实时障碍物显示
            model:      mapManager.getSpecItems(MapAbstractItem.Type_Block)
            delegate: MapQuickItem {
                anchorPoint {x: blockRec.width/2; y: blockRec.height/2}
                visible:    object.visble
                coordinate: object.coor
                z:          106
                sourceItem:Rectangle {
                    id:         blockRec
                    width:      txtSeq.widthProp
                    height:     width
                    radius:     width / 2
                    color:      "red"
                    antialiasing:   true
                    border{width: 1; color:object.borderColor}
                    Text{
                        id: txtSeq
                        property int widthProp: (contentHeight>contentWidth?contentHeight:contentWidth)+4
                        anchors.centerIn: parent
                        text:                       object.id>0 ? object.id : ""
                        font:                       vgMainPage.littleFont()
                        horizontalAlignment:        Text.AlignHCenter
                        verticalAlignment:          Text.AlignVCenter
                        color:                      "white"
                    }
                }
            }
        }     
        MapItemView {//单边缩放可选边
            id:         selectableEdge
            model:      mapManager.getSpecItems(MapAbstractItem.Type_SelectEdge)
            delegate: MapPolyline {
                path:           object.path
                line  {color: object.itemColor; width: 3}
                visible:        object.visible && mapManager.showLand
                smooth:         true
                z:              103
            }
        }     
        MapItemView {//单边缩放点击位置
            model:    mapManager.getSpecItems(MapAbstractItem.Type_PointSelect)
            delegate: MapQuickItem {
                anchorPoint {x: selectablePoint.width/2; y: selectablePoint.height/2}
                coordinate: object.coordinate
                visible:    object.visible
                z:          106
                sourceItem: Rectangle {
                    id:         selectablePoint
                    width:      24
                    height:     width
                    radius:     width / 2
                    border{width: 2; color:object.color}
                    VGImage {
                        visible: object.selected    //hide点不到
                        anchors.centerIn: parent
                        height: 16
                        width: height
                        iconName: "checked"
                        bMosEnable: false
                    }
                    MouseArea{
                        anchors {fill: selectablePoint; margins: 3}
                        onClicked:      {
                            if (!object.selected) {
                                object.selected=true
                                emit:shrinkEdgeSelected()
                            }
                        }
                    }
                }
            }
        }
        MapItemView {//辅助点
            model:      mapManager.getSpecItems(MapAbstractItem.Type_SupportPoint)
            delegate:   MapQuickItem {
                anchorPoint.x: supportPoint.width/2
                anchorPoint.y: supportPoint.height/2
                coordinate: object.coordinate
                visible:    object.visible && mapManager.showMission
                z:          106
                sourceItem: Rectangle {
                    id:         supportPoint
                    width:      object.width
                    height:     width
                    radius:     width / 2
                    antialiasing:   true
                    color:      object.color
                    border{color: object.borderColor; width: 1}
                }
            }
        }
        MapItemView {//任务起终点
            model:    mapManager.getSpecItems(MapAbstractItem.Type_RouteTip)
            delegate: MapQuickItem{
                anchorPoint.x:   tipPointImg.width/2
                anchorPoint.y:   tipPointImg.height
                coordinate :     object.coordinate
                visible:         object.visible && mapManager.showMission
                z:               99
                sourceItem: VGImage {
                    id:       tipPointImg
                    height:   32
                    width:    height
                    iconName: object.id===VGCoordinate.Route_Start?"start":"end"
                    bMosEnable:false
                }
            }
        }      
        MapItemView {//虚线
            model:    mapManager.getSpecItems(MapAbstractItem.Type_DashLine)
            delegate: VGPolylineMapItem {
                visible:        object.visible && mapManager.showMission
                path:           object.path
                line    {color: object.borderColor; width: object.width; pxSeg: 5}
                smooth:         true
                z:              105
            }
        }
        MapItemView {//序列点
            model:    mapManager.getSpecItems(MapAbstractItem.Type_SequencePoint)
            delegate: MapQuickItem{
                id: idWayPoint
                anchorPoint.x: pointR.width/2
                anchorPoint.y: pointR.height/2
                coordinate : object.coordinate
                visible: object.visible && (mapManager.showMission || mapManager.wpEdit)
                z: 110
                sourceItem: Rectangle {
                    id:         pointR
                    width:      sequece.contentHeight>sequece.contentWidth ? sequece.contentHeight:sequece.contentWidth
                    height:     width
                    radius:     width / 2
                    color:      (mapManager.wpEdit&&object.selected) ? "#ff8000":object.color
                    Text{
                        id: sequece
                        anchors.centerIn:           parent
                        text:                       object.sequence
                        font:                       vgMainPage.font()
                        horizontalAlignment:        Text.AlignHCenter
                        verticalAlignment:          Text.AlignVCenter
                    }
                    MouseArea {
                        id: idWayPointMous
                        anchors.fill: parent
                        enabled: mapManager.wpEdit && mapManager.centVis
                        onClicked:  object.selected = true
                        onDoubleClicked: object.releaseSafe()
                        preventStealing:    true
                        drag.target: idWayPoint ///拖拽需要是MapQuickItem
                        drag.axis: Drag.XAndYAxis
                        property bool dragActive:   drag.active
                        onDragActiveChanged: {
                            if (!drag.active) {
                                var pos = Qt.point(idWayPoint.x+idWayPoint.width/2, idWayPoint.y+idWayPoint.height/2)
                                object.setMapCoor(mapRect.toCoordinate(pos))
                            }
                        }
                    }
                }
            }
        }
        MapItemView {//任务航线
            model:    mapManager.getSpecItems(MapAbstractItem.Type_VehicleMission)
            delegate: MapPolyline {
                visible:        object.visible && (mapManager.showMission || mapManager.wpEdit)
                path:           object.path
                line {color: object.borderColor; width: object.width}
                smooth:         true
                z:              105
            }
        }
        VGOperationHeader{
            id: headerRct
            anchors {left:parent.left; top:parent.top; right: parent.right}
            z:      200
            onBackClickd: backQml()
        }
        VGImage{
            id: btnShowRctRoute
            width: 32
            height: width
            z:      200
            visible: false
            iconName: "expand"
            anchors {left: parent.left; leftMargin: 2; verticalCenter: parent.verticalCenter}
            onImgClicked:   {
                rctRoute.bShow = true
                btnShowRctRoute.visible = false
            }
        }
        Rectangle{
            id:         rctRoute
            clip:       true
            visible:    width > 0
            property bool bShow: true
            anchors {left: parent.left; verticalCenter: parent.verticalCenter}
            width:  bShow ? parent.width/2-30 : 0
            height: parent.height-headerRct.height*2-30
            z:      200
            color:          "#7fffffff"
            MouseArea{
                anchors.fill:               parent
                onClicked:                  {}
                onWheel:                    {}
                onDoubleClicked:            {}
                onPressed:                  {}
                onMouseXChanged:            {}
                onMouseYChanged:            {}
            }
            Behavior on width   {
                NumberAnimation{duration: 200}
            }
            BorderImage {
                anchors {fill:routeList;leftMargin: -5;topMargin:-3;rightMargin:-5;bottomMargin:-7}
                border { left: 5; top: 3; right: 5; bottom: 7 }
                horizontalTileMode: BorderImage.Stretch
                verticalTileMode:   BorderImage.Stretch
                smooth: true
                source: "qrc:/images/shadow.png"
            }
            Rectangle {
                id:             routeList
                anchors {fill: parent; leftMargin: 10; topMargin: 3; rightMargin: 10; bottomMargin: 10 }
                color:          "transparent"
                VGRouteList{
                    id:             routList
                    anchors.fill:   parent
                    visible:        !planEdit && !mapManager.showMission
                    onCreateClick:  {
                        if (tp === MapAbstractItem.Type_MissionInfo)
                            vgMainPage.curQmlPage = routeInfoCom.createObject(opRoot)
                        else if(tp === MapAbstractItem.Type_WayPointPlan)
                            vgMainPage.curQmlPage = wpPlanEditCom.createObject(opRoot)
                    }
                    onDetailRout: {
                        if (rt.itemType === MapAbstractItem.Type_MissionInfo) {
                            var page = routeDetailCom.createObject(opRoot)
                            page.flyRoute = rt
                            vgMainPage.curQmlPage = page
                        }
                        else if (rt.itemType === MapAbstractItem.Type_WayPointPlan) {
                            planEdit = rt
                            wpPlanCtrl.wplan = rt
                            wpPlanCtrl.initial(true)
                        }
                    }
                    onSelectRoute: routeSelected = rt
                    onListFold: {
                        rctRoute.bShow = false
                        btnShowRctRoute.visible = true
                    }
                }
                VGRoutePlan {
                    id:             planCtrl
                    anchors.fill:   parent
                    routeInfo:      planEdit
                    visible:        planEdit && planEdit.itemType===MapAbstractItem.Type_MissionInfo
                    onExitPlan:  {
                        if (planEdit) {
                            var page = vgTipCom.createObject(opRoot)
                            page.strTip = qsTr("Do you drop current plan？")//"确认取消创建任务？"
                            page.idTip = 0
                            vgMainPage.curQmlPage = page
                        }
                    }
                    onFinishPlan:   {
                        if (!planEdit || !planEdit.valide)
                            return
                        planEdit.save(false)
                        planEdit.save(true)
                        planEdit = null
                        enterMission(false)
                    }
                    onEditRouteInfo:    {
                        var page = routeInfoCom.createObject(opRoot)
                        page.setMissionPlan(rt)
                        vgMainPage.curQmlPage = page
                    }
                    onSelectBoundary:  vgMainPage.curQmlPage = bounarySelctCom.createObject(opRoot.parent)
                    onEditShrink: {
                        if (null===shrinkPage) {
                            shrinkPage = shrinkEdgeCom.createObject(planCtrl)
                            vgMainPage.addQmlObject(shrinkPage, opRoot)
                        }
                        vgMainPage.curQmlPage = shrinkPage
                        shrinkPage.setRoute(rt)
                    }
                }
                WPPlanEdit {
                    id:             wpPlanCtrl
                    anchors.fill:   parent
                    visible:        planEdit && planEdit.itemType===MapAbstractItem.Type_WayPointPlan
                    onExitPlan:  {
                        if (planEdit && planEdit.newPlan) {
                            var page = vgTipCom.createObject(opRoot)
                            page.strTip = qsTr("Do you drop current plan？")//"确认取消创建任务？"
                            page.idTip = 0
                            vgMainPage.curQmlPage = page
                        }
                        else {
                            planEdit = null
                        }
                    }
                    onEditRouteInfo:    {
                        var page = wpPlanEditCom.createObject(opRoot)
                        page.setWayPointPlan(rt)
                        vgMainPage.curQmlPage = page
                    }
                    onFinishPlan:   {
                        if (!visible)
                            return

                        planEdit.endEdit()
                        planEdit.save(true)
                        planEdit = null
                        enterMission(false)
                    }
                    onListFold: {
                        rctRoute.bShow = 0
                        btnShowRctRoute.visible = true
                    }
                }
                VGMission {
                    id:             missionCtrl
                    visible:        mapManager.showMission
                    anchors.fill:   parent
                    onExitMission: {
                        enterMission(false)
                        mapManager.showLand = true
                        planEdit = null
                    }
                    onStartMission: {
                        var v = vgTipCom.createObject(opRoot)
                        if (curPlant && (curPlant.restrain || plantManager.sps)) {
							if (curPlant.restrain)
								v.strTip = qsTr("Do u let Uav excute mission?")//"是否执行作业任务？"
							else	
								v.strTip = qsTr("Do u let Uav no rtk excute mission?")//"是否单点执行作业任务？"
                            v.idTip = 2
                        }
                        else {
                            v.strTip = qsTr("Position of Uav is not prepair, do u set param permision arming?")//"飞机未就绪，是否设置参数允许解锁？"
                            v.idTip = 4
                        }
                        vgMainPage.curQmlPage = v
                    }
                    onAddSupport:  setSupportPoint(mapRect.center, bEnter)
                    onBtnMissionClicked:  checkSupport(opRoot)
                    onListFold: {
                        rctRoute.bShow = 0
                        btnShowRctRoute.visible = true
                    }
                }
            }
        }
        UavEvents{
            z:      199
            anchors {left: rctRoute.visible ? rctRoute.right : parent.left; leftMargin: 15; top:headerRct.bottom; topMargin: 20}
            width:  parent.width*1/3
            height: plantEvents.showAll ? parent.height-65-headerRct.height : 25
        }
        OisFD {
            anchors {right:parent.right; rightMargin: 10; top: parent.verticalCenter}
        }
        Rectangle{
            id:     rctBottom
            color:  "#7FFFFFFF"
            height: txtPri.contentHeight
            z:      200
            anchors {left: parent.left; right: parent.right; bottom: parent.bottom}
            Text {
                id: txtPri
                anchors {left: parent.left; leftMargin: 5; verticalCenter: parent.verticalCenter}
                text: qsTr("Precision:") + (plantManager.currentPlant?plantManager.currentPlant.moreStat.precision.toFixed(2):"N/A")//"航向精度:"
            }
            VGImage {
                anchors             {right: parent.right; rightMargin: 15; verticalCenter: parent.verticalCenter}
                fillMode:           Image.PreserveAspectFit
                width:              parent.height
                height:             width
                bMosEnable:         false
                iconName:           "user"
                bImgNormal:         netManager.connectState===1
            }
        }
        onClickBtn:    prcsClickBtn(txt)
        onShrinkEdgeSelected: {
            if (shrinkPage)
                shrinkPage.freshValue()
        }
        XmtSysStatus {
            id: xmtStat
            anchors {top: colPlant.top; right: colPlant.left; rightMargin: 10}
        }
        XmtGnssStatus {
            anchors {top: colPlant.top; right: xmtStat.left; rightMargin: 10}
        }
        Column {
            id: colPlant
            anchors {top: headerRct.bottom; topMargin: 15; right: parent.right; rightMargin: 60}
            spacing:                5
            z:                      200
            Repeater{
                model: mapManager.getSpecItems(MapAbstractItem.Type_PlantInfo)
                delegate: Rectangle{
                    height:     colC.height + 4 > 50 ? colC.height + 4 : 50
                    width:      imgPlant.width + 15 +colC.width
                    visible:    object.monitor
                    color:      "#1F5F5FFF"
                    border  {width: 1; color:object===curPlant?"#0b81ff":"transparent"}
                    VGImage{
                        id:imgPlant
                        anchors {left: parent.left;leftMargin: 5; verticalCenter: parent.verticalCenter}
                        height: 40
                        width:	height
                        iconName: "craft"
                        bImgNormal: object.status===VGPlantInformation.Connected
                        onImgClicked: {
                            plantManager.currentPlant = object
                            if (mapManager.showMission)
                                missionCtrl.enterVMission()
                            if (object.status===VGPlantInformation.Connected && object.coordinate.isValid)
                                mapRect.center = object.coordinate
                        }
                    }
                    VGImage{
                        visible: object.binded
                        anchors {left: imgPlant.left;leftMargin: -3; top: imgPlant.top; topMargin: -3}
                        height: 16
                        width: height
                        iconName: "bind"
                        bMosEnable: false
                    }
                    VGImage{
                        visible: !object.moreStat.wlcLose && object.status===VGPlantInformation.Connected
                        anchors {left: imgPlant.left;leftMargin: -3; bottom: imgPlant.bottom; bottomMargin: -3}
                        height: 16
                        width: height
                        iconName: "wlc"
                        bMosEnable: false
                    }
                    VGImage{
                        visible: object.status===VGPlantInformation.Connected
                        anchors {bottom: imgPlant.bottom;bottomMargin: -3; right: imgPlant.right; rightMargin: -3}
                        height: 16
                        width: height
                        iconName: object.restrain ? "checked":"forbidden"
                        bMosEnable: false
                    }
                    Column {
                        id: colC
                        anchors {left: imgPlant.right; leftMargin: 5; verticalCenter: parent.verticalCenter}
                        spacing: 3
                        VGCheckBox {
                            id:   idCB
                            visible: oisFD02.connect
                            enabled: object.status===VGPlantInformation.Connected
                            bold: true
                            width:  implicitWidth<colC.width ? colC.width : implicitWidth
                            text: qsTr("Correct")
                            colText: "#47ffff"
                            onCheckedChanged: object.moreStat.correct = checked
                        }
                        Text{
                            id:     mastor
                            width:  implicitWidth<colC.width ? colC.width : implicitWidth
                            font:  vgMainPage.littleFont(true)
                            color: object.status===VGPlantInformation.Connected? "#47ffff":"gray"
                            elide: Text.ElideLeft
                            text:   object.master.length>0?object.master:qsTr("Unnamed")//"未命名"
                        }
                        Text{
                            id:     name
                            width:  implicitWidth<colC.width ? colC.width : implicitWidth
                            font:  vgMainPage.littleFont()
                            color: object.status===VGPlantInformation.Connected? "#47ffff":"gray"
                            elide: Text.ElideLeft
                            text:   object.planeId.length>0?object.planeId:qsTr("00000000")
                        }
                    }
                    Component.onCompleted: idCB.checked = object.moreStat.correct
                }
            }
        }
        Column{
            id: rowBlock
            anchors {top: colPlant.bottom; topMargin: 15; right: parent.right; rightMargin: 60}
            spacing:                0
            z:                      200
            Repeater{
                model: mapManager.getSpecItems(MapAbstractItem.Type_Block)
                delegate: Rectangle{
                    visible:    object.visble
                    height:     18
                    width:      blockMsg.contentWidth
                    color:      "white"
                    Text{
                        id:     blockMsg
                        anchors.centerIn: parent
                        font:  vgMainPage.font()
                        color: "red"
                        elide: Text.ElideLeft
                        text:   qsTr("blocks") + object.id + qsTr(":angle:") + object.angle.toFixed(2)
                                + qsTr("degree;distance:") + object.dis.toFixed(2) + qsTr("M")
                    }
                }
            }
        }

        Connections{
            target: landManager
            onBoundaryCoordinateChanged: {
                var tL = QtPositioning.coordinate(n + (n - s)/8.0, w)
                var bR = QtPositioning.coordinate(s - (n - s)/8.0, e)
                mapRect.visibleRegion = QtPositioning.rectangle(tL, bR)
            }
        }
        Component.onCompleted: {
            addBtn("blueTooth", "")
            addBtn("clear", "clear")
            //addBtn("mission", "plant")
            //addBtn("operation", "routePlan")
            addBtn("shutdown", "shutdown")
            //addOptionBtn(qsTr("Test pump"), "pump")
            addOptionBtn(qsTr("Test motor"), "motor")
            addOptionBtn(qsTr("Disarm"), "lock")
            addOptionBtn(qsTr("Return"), "return")
            addOptionBtn(qsTr("Hold"), "hold")
            addOptionBtn(qsTr("Land"), "land")
            //addOptionBtn(qsTr("Imitation setting"), "imitateGround")
            //addOptionBtn(qsTr("Auto magic correct"), "magnetic")
            addOptionBtn(qsTr("Parameter setting"), "dataSetting")
            setBtnVisible("operation", false)
        }
        MouseArea {
            anchors.fill: parent
            Timer{
                id: tmAdd
                property bool bAdd: false
                interval:           500
                onTriggered: {
                    bAdd = false
                    stop()
                }
            }
            enabled: landManager.curWPPlan && mapManager.wpEdit && mapManager.centVis
            onPressed: {
                tmAdd.bAdd = true
                tmAdd.start()
            }
            onClicked: {
                if (!tmAdd.bAdd) return;
                var coord = mapRect.toCoordinate(Qt.point(mouseX, mouseY), false)
                wpPlanCtrl.addWayPoint(coord)
            }
        }
    }
    Connections{
        target: vgMainPage
        onSigBack: {
            if (opRoot === page)
                backQml()
        }
        onSigShowPage: {
            if (opRoot === page) {
                mapRect.center = mapManager.mapCenter
                mapManager.showLand = true
                mapManager.showPlane = true
                mapManager.onlyStreet = false
                if (routList.visible)
                    routList.initail(routList.bLsRp)
            }

            var vis = vgMainPage.isVisible(opRoot);
            if (vis) {
                vgMainPage.titleVisible = false
                vgMainPage.scrHoriz = true
            }
            else {
                mapManager.saveConfig()
                plantManager.writeConfig()
                vgMainPage.scrHoriz = false
                if (wpPlanCtrl.visible || planCtrl.visible)
                    finish(true, 0)
            }
            opRoot.visible = vis
        }
    }
}
