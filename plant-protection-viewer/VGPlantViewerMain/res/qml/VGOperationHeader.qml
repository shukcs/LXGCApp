import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.1
import VGGroundControl   1.0

Rectangle{
    id:     root
    color:  "#7FFFFFFF"
    height: rowPlantStat.height+6
    signal backClickd()
    property var curPlant: plantManager.currentPlant
    VGImage {
        id: imgBack
        anchors {left: parent.left; leftMargin:5; verticalCenter:parent.verticalCenter}
        width: 30
        height: width
        iconName: "backb"
        onImgClicked:   root.backClickd()
    }
    Row{
        id:     rowPlantStat
        anchors {left: imgBack.right; leftMargin: 5; verticalCenter:parent.verticalCenter}
        spacing:    1
        VGPopupView{
            id:paramMed
            width:      (root.width-imgBack.width-20)/13-1
            iconName:   (curPlant&&!curPlant.landed)?"model2":"model"
            strText:    plantManager.connected?curPlant.flightMode:"N/A"
        }
        VGParamView{
            width:      paramMed.width
            iconName:   plantManager.imGnd ? "height2":"height"
            strText:    plantManager.connected ? curPlant.heigth.toFixed(2):"N/A"
        }
        VGParamView{
            width:      paramMed.width
            iconName:   "speed"
            strText:    plantManager.connected ? curPlant.moreStat.horSpeed.toFixed(2):"N/A"
        }
        VGParamView{
            width:      paramMed.width
            iconName:   "power"
            strText:    plantManager.connected ? curPlant.moreStat.valt.toFixed(1):"N/A"
        }
        VGParamView{
            width:      paramMed.width
            iconName:   "satellite"
            strText:    plantManager.connected ? curPlant.moreStat.satlateNumb : "N/A"
        }
        VGParamView{
            width:      paramMed.width
            iconName:   "gps"
            strText:     curPlant ? curPlant.moreStat.posTip :"N/A"
        }
        VGParamView{
            width:      paramMed.width
            iconName:   "compass"
            strText:    plantManager.connected ? curPlant.moreStat.compass.toFixed(1)+qsTr("degree"):"N/A"
        }
        VGParamView{
            width:      paramMed.width
            iconName:   "roll"
            strText:    plantManager.connected ? curPlant.moreStat.roll.toFixed(1)+qsTr("degree"):"N/A"
        }
        VGParamView{
            width:      paramMed.width
            iconName:   "pitch"
            strText:    plantManager.connected ? curPlant.moreStat.pitch.toFixed(1)+qsTr("degree"):"N/A"//"°"
        }
    }
    VGCheckBox {
        id:  cbSysShow
        anchors {right: parent.right; rightMargin:3; verticalCenter:parent.verticalCenter}
        text: qsTr("Show System status and GNSS")
        visible: curPlant && curPlant.moreStat.xmt
        checked: plantManager.showXmt
        onCheckedChanged: plantManager.showXmt=checked
    }
    Grid {
        id: gridLatLon
        anchors {right: cbSysShow.visible ? cbSysShow.left : parent.right; rightMargin:8; verticalCenter:parent.verticalCenter}
        columns: 2
        columnSpacing: 10
        rowSpacing: 2
        Text {
           text:                   qsTr("lat:")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.connected ? curPlant.lat.toFixed(7):"N/A"
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("lon:")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   plantManager.connected ? curPlant.lon.toFixed(7):"N/A"
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
    }
}
