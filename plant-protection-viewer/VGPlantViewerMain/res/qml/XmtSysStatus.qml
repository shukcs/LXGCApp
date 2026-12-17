import QtQuick          2.3
import QtQuick.Controls 1.2
import QtQuick.Dialogs  1.2

import VGGroundControl                       1.0

Rectangle {
    id:         root
    visible:    curPlant && curPlant.moreStat.xmt && plantManager.showXmt
    radius:     4
    color:      "#7fffffff"
    width: grid.width+12
    height: grid.height+12
    property var curPlant: plantManager.currentPlant
    Grid {
        id: grid
        anchors {centerIn: parent}
        columns: 2
        rowSpacing: 4
        columnSpacing: 10
        Text {
           text:                   qsTr("Self check status:") //自检状态:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.selfCheck
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }

        Text {
           text:                   qsTr("GPS positioning status:")//GPS定位状态:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.gpsLoc
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Master Inertial Navigation receive:")//主惯导数据接收状态:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.primINRcv
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Align status:")//对准状态:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.alignStat
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Align Mode:")//对准模式:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.alignMode
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Navigation mode:")//导航模式:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.navMode
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Guidance observe:")//导引头观测情况:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.guidObs
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Guidance lock:")//导引头锁定情况:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.guidLock
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
    }
}
