import QtQuick          2.3
import QtQuick.Controls 1.2
import QtQuick.Dialogs  1.2

import VGGroundControl                       1.0

Rectangle {
    id:     root
    color:  "transparent"
    property alias fontTitle:       txtHeader.font
    implicitHeight: txtHeader.height + gridContent.height+21


    Text {
        id: txtHeader
        anchors{top:parent.top; topMargin: height/2; left: parent.left; leftMargin: 25}
        text:   qsTr("Serial link:")//qsTr("串口连接:")
    }
    Grid {
        id:             gridContent
        anchors {top:txtHeader.bottom; topMargin: 5; left: txtHeader.left; leftMargin: 6}
        columns:        2
        columnSpacing:  20
        rowSpacing:     4
        Label {
            text:   qsTr("Serial list:")//qsTr("串口列表:")
            height: commPortCombo.height
            verticalAlignment: Text.AlignVCenter
        }
        VGComboBox {
            id:                     commPortCombo
            width:                  root.width/5
            colBorder:              "darkGray"
            model:                  linkManager.serialPorts
            onCurrentTextChanged: {
                var index = linkManager.serialPorts.index(currentIndex, 0)
                baudCombo.currentIndex = linkManager.serialPorts.data(index, 259)
                btnConnect.enabled = !linkManager.serialPorts.data(index, 258).connected
            }
        }
        Label {
            text:   qsTr("Baud:")//qsTr("波特率:")
            height: baudCombo.height
            verticalAlignment: Text.AlignVCenter
        }
        VGComboBox {
            id:             baudCombo
            model:          linkManager.serialBaudRates
            width:          root.width/5
            colBorder:              "darkGray"
            currentIndex: {
                var index = linkManager.serialPorts.index(currentIndex, 0)
                return linkManager.serialPorts.data(index, 259)
            }
            onCurrentTextChanged: {
                var index = linkManager.serialPorts.index(commPortCombo.currentIndex, 0)
                var cmd = linkManager.serialPorts.data(index, 258)
                if (cmd)
                    cmd.baud = parseInt(currentText)
            }
        }
    }
    VGTextButton{
        id:     btnConnect
        anchors {bottom: gridContent.bottom; left: gridContent.right; leftMargin: 16}
        strText: qsTr("Link")//qsTr("连接")
        onBtnClicked: {
            var item = linkManager.serialPorts.data(linkManager.serialPorts.index(commPortCombo.currentIndex, 0), 256 + 2)
            linkManager.endCreateLinkCmd(item, true)
        }
    }
}
