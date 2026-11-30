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
        enabled: sensorsMgr.canStart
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
            anchors {left: parent.left; top: parent.top; bottom: parent.bottom; right: comment.left; rightMargin: 10}
            columns: 3
            spacing: 6
            Repeater {
                model: sensorsMgr.accCalSt
                delegate: Rectangle {
                    width: 256
                    height: width
                    radius: 5
                    border {width: 3; color: boardCol}
                    VGImage {
                        anchors.centerIn:   parent
                        width:              248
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
                        border {width: 2; color: boardCol}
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
        Label {
            id: comment
            visible: !sensorsMgr.accCal.canStart
            anchors {right: colBtn.left; rightMargin: 15; bottom: parent.verticalCenter; topMargin: 6}
            width: 200
            wrapMode: Text.WordWrap
            text: sensorsMgr.accCal.detectAll ? qsTr("Each side as shown in the diagram OK, click Finish end calibrate.")
                       : qsTr("Rotate the body to each side as shown in the diagram and wait for each side to display an orange box.")
        }
        Column {
            id: colBtn
            visible: sensorTp < SensorsMgr.Sensor_Num
            spacing: 5
            anchors {right: parent.right; top: parent.top; topMargin: 6}
            VGTextButton{
                width:      implicitWidth<colBtn.width ? colBtn.width : implicitWidth
                strText:    qsTr("Start")
                onBtnClicked: sensorsMgr.startCalibration(sensorTp)
                enabled: sensorsMgr.accCal.canStart
            }
            VGTextButton{
                width:      implicitWidth<colBtn.width ? colBtn.width : implicitWidth
                strText:    qsTr("Next") ///下一步
                onBtnClicked: sensorsMgr.doNext()
                enabled: sensorsMgr.accCal.canNext
            }
            VGTextButton{
                width:      implicitWidth<colBtn.width ? colBtn.width : implicitWidth
                strText:    qsTr("Finish")
                onBtnClicked: sensorsMgr.stopCalibration()
                enabled: sensorsMgr.accCal.canFinish
            }
            VGTextButton{
                visible:    btnVisible
                width:      implicitWidth<colBtn.width ? colBtn.width : implicitWidth
                strText:    qsTr("Cancel")
                onBtnClicked: sensorsMgr.cancelCalibration()
                enabled: sensorsMgr.accCal.canCancel
            }
        }
    }
}
