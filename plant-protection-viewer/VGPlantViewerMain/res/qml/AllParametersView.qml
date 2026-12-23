import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Controls 1.4
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.0

import VGGroundControl   1.0

Rectangle {
    id:                     rctAllParams
    clip:                   true
    FileDialog {
        id: fileDialog
        property int work: 0
        onAccepted: {
            if (0===work)
                plantManager.uploadParams(fileUrl)
            else if (1===work)
                plantManager.saveParams(fileUrl)
            else if (2===work)
                parameters.covertLimits(fileUrl)
        }
    }
    Column {
        id: colBtn
        anchors {top:parent.top; right: parent.right; rightMargin: 10}
        spacing: 8
        VGTextButton    {
            strText: qsTr("Upload paramters file")  ///上传参数
            onBtnClicked: {
                fileDialog.title = qsTr("Please select a parameters file") //"请选择一个文件"
                fileDialog.nameFilters = ["Parameters file(*.param)"]//参数文件
                fileDialog.selectExisting = true
                fileDialog.work = 0
                fileDialog.open()
            }
        }
        VGTextButton    {
            strText: qsTr("Save all parameters")    ///保存参数
            onBtnClicked: {
                fileDialog.title = qsTr("Please select a parameters file") //"请选择一个文件"
                fileDialog.nameFilters = ["Parameters file(*.param)"]//参数文件
                fileDialog.selectExisting = false
                fileDialog.work = 1
                fileDialog.open()
            }
        }
        VGTextButton    {
            strText: qsTr("Parameters comment file")
            visible: parameters.custom
            onBtnClicked: {
                fileDialog.title = qsTr("Please select a parameters comment file") //"请选择一个文件"
                fileDialog.nameFilters = ["*.xml"]//参数文件
                fileDialog.selectExisting = true
                fileDialog.work = 2
                fileDialog.open()
            }
        }
    }
    Column {
        id: colLabel
        anchors {top:parent.top; bottom: parent.bottom; left: parent.left}
        width:          200
        spacing:        4
        Row {
            id:         rowSearch
            spacing:        6
            VGTextField {
                id: editSrc
                height:             parent.height
                width:              120
                bBorder:            true
                placeholderText:    qsTr("Search")//qsTr("搜索")
                text:               parameters.search
                onEditingFinished:  parameters.search = text
            }
            VGTextButton {
                enabled:    plantManager.connected
                strText:    qsTr("clear")//qsTr("清除")
                onBtnClicked: parameters.search = ""
            }
        }
        Rectangle{
            anchors {top: rowSearch.bottom; topMargin: 4}
            id: sprr
            color: "#C8C8C8"
            height: 1
            width:  parent.width
        }
        Flickable {
            id:                     flickCnt
            anchors {top: sprr.bottom; topMargin: 4; bottom: parent.bottom}
            clip:                   true
            width:                  parent.width
            contentWidth:           width
            contentHeight:          colBt.height
            flickableDirection:     Flickable.VerticalFlick
            Column {
                id:      colBt
                anchors.horizontalCenter: parent.horizontalCenter
                spacing:    6
                enabled:    plantManager.connected
                Repeater{
                    model: parameters.labels
                    VGTextButton {
                        id: btn
                        width:      flickCnt.width-12
                        strText:    modelData//qsTr("修改")
                        bCheck:     modelData===parameters.button
                        onBtnClicked: parameters.button = modelData
                    }
                }
            }
        }
    }
    Flickable {
        id:                     flickParas
        anchors {top: parent.top; bottom: parent.bottom; right:colBtn.left; left: colLabel.right; leftMargin: 20; rightMargin: 12}
        clip:                   true
        contentWidth:           width
        contentHeight:          colParas.height
        flickableDirection:     Flickable.VerticalFlick
        Column {
            id:         colParas
            anchors.horizontalCenter: parent.horizontalCenter
            spacing:    6
            visible:    parameters.params
            width:      parent.width
            property string curIndex: ""
            Repeater{
                model: parameters.params
                Rectangle {
                    width:                  colParas.width
                    height:                 rowParam.height
                    color:                  idText===colParas.curIndex ? "#cde6ff" : "transparent"
                    MouseArea {
                        z:  -100
                        anchors.fill: parent
                        onPressed: colParas.curIndex = idText
                    }
                    Row {
                        id: rowParam
                        anchors.centerIn:       parent
                        width:                  colParas.width
                        spacing: 12
                        Label {
                            id: idF
                            anchors.verticalCenter: parent.verticalCenter
                            width: 180
                            text: idText
                        }
                        VGComboBox {
                            id:         reptDsc
                            anchors.verticalCenter: parent.verticalCenter
                            width:      180
                            height:     26
                            visible:    limit && limit.list
                            colBorder:  "#01113d"
                            model:      limit ? limit.vals : null
                            currentIndex:   plantManager.getParamIndex(idText)
                            onPressedChanged: {if(pressed)colParas.curIndex = idText}
                        }
                        DoubleValidator {
                            id: valDouble
                            decimals: 7
                        }
                        IntValidator {
                            id: valInt
                        }
                        VGTextField {
                            id:         editV
                            anchors.verticalCenter: parent.verticalCenter
                            visible: !reptDsc.visible
                            readOnly: limit && limit.readOnly
                            width: 180
                            bBorder: true
                            inputMethodHints:   Qt.ImhPreferNumbers
                            text: "Float"===valType ? object.toFixed(6) : object
                            validator:  "Float"===valType ? valDouble : valInt
                            onFocusChanged: {if(focus)colParas.curIndex = idText}
                        }
                        VGTextButton{
                            id: btnCf
                            anchors.verticalCenter: parent.verticalCenter
                            strText: qsTr("Confirm")
                            visible: idText===colParas.curIndex && !editV.readOnly
                            onBtnClicked: {
                                if (reptDsc.visible)
                                    plantManager.setParameter(idText, reptDsc.currentText)
                                else
                                    plantManager.setParameter(idText, editV.text)
                            }
                        }
                        Label {
                            anchors {verticalCenter: parent.verticalCenter}
                            visible: idText!==colParas.curIndex
                            width: colParas.width-400
                            text: limit ? limit.tip : "("+valType+")"
                            elide: Text.ElideRight
                        }
                        Label {
                            anchors {verticalCenter: parent.verticalCenter}
                            visible: idText===colParas.curIndex && limit
                            width: colParas.width-412-btnCf.width
                            text: limit.detail
                            wrapMode:  Text.WordWrap
                        }
                    }
                }
            }
        }
    }
}
