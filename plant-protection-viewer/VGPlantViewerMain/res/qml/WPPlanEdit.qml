import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Controls 1.4
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.1

import VGGroundControl   1.0

Rectangle{
    clip:           true
    property var    wplan:       landManager.curWPPlan
    property bool   bEditValue:  false
    signal editRouteInfo(var rt)
    signal finishPlan()
    signal exitPlan()
    signal listFold()
    color: "#F6F6F6"
    onVisibleChanged: {
        if (visible)
            mapManager.wpEdit = true
    }
    function initial(bEdit) {
        idWpEd.curMission = wplan.mission
        bEditValue = bEdit
        mapManager.wpEdit = true
        if (wplan)
            wplan.selected = true
    }
    function addWayPoint(c) {
        idWpEd.addWayPoint(c)
    }
    Rectangle{
        id: rectHeader
        anchors     {left: parent.left; right: parent.right; top: parent.top}
        height:     tabFunc.height+seperator.height
        color:      "transparent"
        VGImage {
            id: backImg
            anchors {left: parent.left; leftMargin: 10; verticalCenter: tabFunc.verticalCenter}
            width:      30
            height:     width
            iconName:   "backb"
            onImgClicked: {
                mapManager.wpEdit = false
                emit:exitPlan()
            }
        }
        VGTabHeader {
            id:                     tabFunc
            txtFont:                vgMainPage.font(true)
            anchors {top: parent.top; left:backImg.right; leftMargin: 5}
            currentIndex: 1
            Component.onCompleted: {
                addTab(qsTr("Information")) //"信息"
                addTab(qsTr("WayPoints"))   //"参数"
            }
            onCurrentChanged: {
                flickable.contentX = idx*flickable.width
            }
        }
        VGImage{
            id: imgFold
            width:      30
            height:     width
            iconName: "fold"
            anchors {right: parent.right; rightMargin: 10; verticalCenter: tabFunc.verticalCenter}
            onImgClicked:       {emit:listFold()}
            visible:            !wplan.newPlan
        }
        Text {
            id: txtSave
            anchors {right: parent.right; rightMargin: 15; verticalCenter: tabFunc.verticalCenter}
            enabled:   tabFunc.getCurrentIndex()!==1 || (wplan && wplan.valide)
            color:     enabled ? "black":"gray"
            text:      tabFunc.currentIndex===1 ? qsTr("Save") : qsTr("Next")//qsTr("保存") : qsTr("下一步")
            visible:   !imgFold.visible
            MouseArea{
                anchors.fill: parent
                onClicked: {
                    if (tabFunc.currentIndex === 1)
                        emit:finishPlan()
                    else
                        tabFunc.setCurrent(1)
                }
            }
        }
        Rectangle{
            id:                     seperator
            anchors.top:            tabFunc.bottom
            anchors.left:           parent.left
            anchors.right:          parent.right
            height:                 1
            color:                  "#D3D3D3"
        }
    }
    Flickable{
        id:                 flickable
        anchors {top: rectHeader.bottom; left: parent.left; bottom: parent.bottom}
        width:              parent.width
        clip:               true
        flickableDirection: Flickable.HorizontalFlick
        contentHeight:      height
        contentWidth:       rowContent.width
        contentX:           tabFunc.currentIndex*parent.width
        Row {
            id:     rowContent
            height: parent.height
            Rectangle {
                height:             parent.height
                width:              flickable.width
                color:              "transparent"
                enabled:            !bEditValue
                VGValueItem{
                    id:             valPesticide
                    strKey:         qsTr("Name")//qsTr("名称")
                    strValue:       wplan ? wplan.name : ""
                    enabled:        wplan && wplan.itemType===MapAbstractItem.Type_WayPointPlan
                    anchors {left: parent.left; leftMargin: 5; top: parent.top; topMargin: 10; right: parent.horizontalCenter; rightMargin: 2}
                    onClickedBtn:   {emit:editRouteInfo(wplan)}
                }
                VGValueItem{
                    strKey:         qsTr("Comment")//qsTr("注释")
                    strValue:       wplan ? wplan.comment : ""
                    enabled:        wplan
                    anchors {left: parent.horizontalCenter; leftMargin: 2; top: parent.top; topMargin: 10; right: parent.right; rightMargin: 5}
                    onClickedBtn:           {emit:editRouteInfo(wplan)}
                }
            }
            WayPointEdit {
                id:                 idWpEd
                height:             parent.height
                width:              flickable.width
                enabled:            wplan
            }
        }
        onMovementEnded:    {
            var idx = contentX<width/2? 0 : 1
            tabFunc.setCurrent(idx)
        }
    }
}
