import QtQuick 2.7
import QtQuick.Controls 1.4
import QtQuick.Controls 2.0
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.1

import VGGroundControl   1.0

Rectangle {
    id:                     root
    anchors.fill:           parent
    color:                  "#1f000000"

    property string idParam
    MouseArea{
        anchors.fill:               parent
        onClicked:                  {}
        onWheel:                    {}
        onDoubleClicked:            {}
        onPressed:                  {}
    }
    function setParamId(id) {
        idParam = id
        paramOpts.visible =  parameters.isList(id)
        txtHeader.text = qsTr("Modify parameter")+"("+id+")"//qsTr("修改参数")
        editV.visible = !paramOpts.visible
        if (paramOpts.visible) {
            paramOpts.model = parameters.getDscribes(idText)
            paramOpts.model = plantManager.getParamIndex(idText)
        }
        else {
            editV.text = plantManager.getParamValue(id)
        }
        idDesc.text = parameters.getDescribe(id)
    }
    Rectangle{
        anchors.centerIn:               parent
        id:                             contentRect
        width:                          500
        height:                         400
        color:                          vgMainPage.backColor
        radius:                         4

        Rectangle {
            id: header
            anchors {horizontalCenter: parent.horizontalCenter; top: parent.top; topMargin: 2}
            width:  parent.width - 4
            height: txtHeader.contentHeight*2
            color: "transparent"
            Label{
                id:                         txtHeader
                anchors {verticalCenter: parent.verticalCenter; left: parent.left; leftMargin: 20}
                text:                       strHeader
                font:                       vgMainPage.font(true)
                color: "#0b81ff"
            }
            Rectangle{
                height: 1
                width:  parent.width
                anchors {bottom: parent.bottom; left: parent.left; bottomMargin: 1}
                color: "#C8C8C8"
            }
        }
        Rectangle {
            id: paramDes
            anchors {horizontalCenter: parent.horizontalCenter; top: header.bottom; topMargin: 6}
            width:  parent.width
            height: (paramOpts.visible ? paramOpts.height : editV.height) + 12
            Label{
                anchors {verticalCenter: parent.verticalCenter; left: parent.left; leftMargin: 12}
                text:                       idParam
                font:                       vgMainPage.font()
            }
            VGComboBox{
                id:                         paramOpts
                anchors {verticalCenter: parent.verticalCenter; left: parent.verticalCenter; right: parent.right; rightMargin: 12}
                colBorder:                  "#01113a"
                font:                       vgMainPage.font()
                anchors {verticalCenter: parent.verticalCenter; right: parent.right; rightMargin: 20}
                width:                      200
            }
            DoubleValidator{
                id: valDouble
                decimals: 7
            }
            IntValidator{
                id: valInt
            }
            VGTextField {
                id:         editV
                anchors {verticalCenter: parent.verticalCenter; left: parent.verticalCenter; right: parent.right; rightMargin: 12}
                visible: !paramOpts.visible
                width: 150
                bBorder: true
                inputMethodHints:   Qt.ImhPreferNumbers
                validator:  "Float"===valType ? valDouble : valInt
            }
        }
        Rectangle{
            id: split
            anchors {horizontalCenter: parent.horizontalCenter; top: paramDes.bottom; bottomMargin: 2}
            height: 1
            width:  parent.width
            color: "#C8C8C8"
        }
        Label {
            id: idDesc
            anchors {horizontalCenter: parent.horizontalCenter; top: split.bottom; bottomMargin: 2}
            width:      parent.width*2/3
            wrapMode:  Text.WordWrap
        }
        Rectangle {
            width:      parent.width
            anchors {left: parent.left; bottom: parent.bottom; bottomMargin: 12}
            height:     btnCancel.height+24
            color: "transparent"
            Rectangle{
                id: split2
                width:      parent.width
                height: 1
                anchors {left: parent.left; top: parent.top}
                color: "#C8C8C8"
            }
            VGTextButton{
                id:         btnCancel
                anchors {right: btnOk.left; rightMargin: 12; verticalCenter: parent.verticalCenter}
                strText:    qsTr("Cancel")
                boardCol:   "red"
                onBtnClicked: vgMainPage.onSigBack()
            }
            VGTextButton{
                id:         btnOk
                anchors {right: parent.right; rightMargin: 12; verticalCenter: parent.verticalCenter}
                strText:    qsTr("OK")
                onBtnClicked: vgMainPage.onSigBack()
            }
        }
    }
    Connections{
        target: vgMainPage
        onSigShowPage: {
            root.visible = root === page
        }
    }
}
