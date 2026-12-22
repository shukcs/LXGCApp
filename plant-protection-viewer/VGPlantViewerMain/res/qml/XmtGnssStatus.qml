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
           text:                   qsTr("Location valid:") //定位有效:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.locValid ? qsTr("true"):qsTr("false")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Speed valid:") //速度有效:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.velValid ? qsTr("true"):qsTr("false")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("latitude:")//
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.gnssLat.toFixed(7)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Longitude:")//主惯导数据接收状态:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.gnssLon.toFixed(7)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Speed north:")//北向速度:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.gnssSpeedN.toFixed(3)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Speed north:")//东向速度:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.gnssSpeedE.toFixed(3)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Speed ground:")//导航模式:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.gnssSpeedG.toFixed(3)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("PDOP:")//导引头观测情况:
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.currentPlant.moreStat.pdop.toFixed(1)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
    }
}
