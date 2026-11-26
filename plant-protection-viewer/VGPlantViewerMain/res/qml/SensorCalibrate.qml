import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Controls 1.4
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.1

import VGGroundControl   1.0

Rectangle{
    clip:           true
    color:          "transparent"
    property int sensorTp: SensorsMgr.Sensor_Num
    property var curMission: null
    onVisibleChanged:   mapManager.centVis = visible
    Column {
        id: col
        spacing: 5
        anchors {left: parent.left; leftMargin: 8; top: parent.top; topMargin: 6}
        Repeater {
            model:  sensorsMgr.sensorCals
            delegate: VGTextButton{
                visible:    btnVisible
                width:      implicitWidth<col.width ? col.width : implicitWidth
                strText:    sensorName
                bCheck:     sensorsMgr.curCal===strText
                onBtnClicked: {
                    sensorsMgr.curCal=strText
                    sensorTp = sensorType
                }
            }
        }
    }

    Rectangle {
        id: accelerateCal
        anchors {left: col.right; leftMargin: 15; top: col.top; right: parent.right; rightMargin: 10; bottom: parent.bottom; bottomMargin: 10}
        visible: sensorTp === SensorsMgr.Sensor_AcceleratMeter
        color: "transparent"
        Grid {
            anchors {left: parent.left; top: parent.top; bottom: parent.bottom; right: colBtn.left; rightMargin: 10}
            columns: 3
            spacing: 6
            Repeater {
                model: sensorsMgr.accCalSt
                delegate: Rectangle {
                    width: 256
                    height: width
                    radius: 5
                    border {width: 2; color: boardCol}
                    VGImage {
                        anchors.centerIn:   parent
                        width:              240
                        height:             width
                        bMosEnable:         false
                        source:             icName
                    }
                    Rectangle {
                        anchors {bottom: parent.bottom; bottomMargin: 4; right: parent.right; rightMargin: 4}
                        visible:            finished
                        width:              24
                        height:             width
                        radius:             width/2
                        border {width: 2; color: "green"}
                        VGImage {
                            anchors.centerIn: parent
                            width:              20
                            height:             width
                            iconName:           "checked"
                        }
                    }
                }
            }
        }
        Column {
            id: colBtn
            visible: sensorTp < SensorsMgr.Sensor_Num
            spacing: 5
            anchors {right: parent.right; top: parent.top; topMargin: 6}
            VGTextButton{
                width:      implicitWidth<colBtn.width ? colBtn.width : implicitWidth
                strText:    qsTr("Start")
                bCheck:     sensorsMgr.curCal===strText
                onBtnClicked: sensorsMgr.startCalibration(sensorTp)
                enabled: sensorsMgr.accCal.canStart
            }
            VGTextButton{
                width:      implicitWidth<colBtn.width ? colBtn.width : implicitWidth
                strText:    qsTr("Finish")
                bCheck:     sensorsMgr.curCal===strText
                onBtnClicked: sensorsMgr.stopCalibration()
                enabled: sensorsMgr.accCal.canFinish
            }
            VGTextButton{
                visible:    btnVisible
                width:      implicitWidth<colBtn.width ? colBtn.width : implicitWidth
                strText:    qsTr("Cancel")
                bCheck:     sensorsMgr.curCal===strText
                onBtnClicked: sensorsMgr.cancelCalibration()
                enabled: sensorsMgr.accCal.canCancel
            }
        }
    }
}
