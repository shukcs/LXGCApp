import QtQuick          2.3
import QtQuick.Controls 1.2
import QtQuick.Dialogs  1.2

import VGGroundControl                       1.0

Rectangle {
    id:     root
    color:  "transparent"
    property alias fontTitle:       txtHeader.font
    property var   serialCmd:       null
    implicitHeight: txtHeader.height + gridContent.height+21

    Component.onCompleted: {
        serialCmd = linkManager.createLinkCmd(LinkCommand.TypeSerial)
    }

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
                serialCmd.name = currentText
                baudCombo.currentIndex = linkManager.serialBautIndex(currentText)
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
            onCurrentTextChanged: {
                linkManager.setBautSerial(commPortCombo.currentText, parseInt(currentText))
                serialCmd.baud = parseInt(linkManager.serialBaudRates[index])
            }
            Component.onCompleted: {
                currentIndex = linkManager.serialBautIndex(commPortCombo.currentText)
            }
        }
    }
    VGTextButton{
        id:     btnConnect
        anchors {bottom: gridContent.bottom; left: gridContent.right; leftMargin: 16}
        strText: qsTr("Link")//qsTr("连接")
        onBtnClicked: {
            serialCmd.name = linkManager.serialPorts[commPortCombo.currentIndex]
            serialCmd.baud = parseInt(linkManager.serialBaudRates[baudCombo.currentIndex])
            linkManager.endCreateLinkCmd(serialCmd)
        }
    }
}
