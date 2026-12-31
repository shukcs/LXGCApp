import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Controls 1.4
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.1
import QtPositioning    5.5

import VGGroundControl          1.0

Rectangle {
    id:root
    color:                "#F5F5F5"
    anchors.fill:         parent
    MouseArea{
        anchors.fill: parent
        onClicked:    {}
        onWheel:      {}
    }
    Rectangle {
        id: rctTitle
        anchors {left: parent.left; top:parent.top; right: parent.right}
        height: 48
        VGImage {
            id: backImg
            anchors     {left: parent.left; leftMargin:15; verticalCenter: parent.verticalCenter}
            width:      36
            height:     width
            iconName:   "backb"
            onImgClicked: vgMainPage.onSigBack()
        }
        Label{
            id: lbTitle
            anchors     {verticalCenter: backImg.verticalCenter; horizontalCenter: parent.horizontalCenter}
            text:       qsTr("Voice Setting")//qsTr("语音播报设置")
            font:       vgMainPage.biggerFont(true)
        }
    }
    Column {
        spacing: 5
        anchors {left: parent.left; right: parent.right; top:rctTitle.bottom; topMargin: 5}
        Rectangle {
            id:    rctVoice
            width: parent.width
            height: (txtVs.height > cmdVs.height?txtVs.height:cmdVs.height) + 10
            Text{
                id: txtVs
                font: vgMainPage.biggerFont()
                anchors {left: parent.left; leftMargin: 25; verticalCenter: parent.verticalCenter}
                text: qsTr("Voice select:")///波音员:
            }
            VGComboBox {
                id: cmdVs
                anchors {right: parent.right; rightMargin: 10; verticalCenter: parent.verticalCenter}
                model: ttsAudio.voices
                width:      280
                colBorder:  "#01113d"
                currentIndex: ttsAudio.voiceIndex
                onCurrentTextChanged: ttsAudio.voice=currentText
            }
        }
        Rectangle {
            width: parent.width
            height: rctVoice.height
            Text{
                id: txtSpeed
                font: vgMainPage.biggerFont()
                anchors {left: parent.left; leftMargin: 25; verticalCenter: parent.verticalCenter}
                text: qsTr("Voice Rate:")///语速:
            }
            VGSlider{
                anchors {right: parent.right; rightMargin: 10; verticalCenter: parent.verticalCenter}
                height: 20
                width: parent.width/2
                value: ttsAudio.rate
                stepSize: 0.05
                maximumValue:   1
                minimumValue:   -1
                onValueChanged: ttsAudio.rate=value
            }
        }
        Rectangle {
            width: parent.width
            height: rctVoice.height
            Text{
                id: txtPitch
                font: vgMainPage.biggerFont()
                anchors {left: parent.left; leftMargin: 25; verticalCenter: parent.verticalCenter}
                text: qsTr("Voice pitch:")///语调:
            }
            VGSlider{
                anchors {right: parent.right; rightMargin: 10; verticalCenter: parent.verticalCenter}
                height: 20
                width: parent.width/2
                value: ttsAudio.pitch
                stepSize: 0.05
                maximumValue:   1
                minimumValue:   -1
                onValueChanged: ttsAudio.pitch=value
            }
        }
        VGSwitch {
            width: parent.width
            txtKey:  qsTr("Height")//qsTr("高度")
            bSwitch: plantManager.voiceHeight
            fontKey: vgMainPage.biggerFont()
            onSwitchChanged: plantManager.voiceHeight = open
        }
        VGSwitch {
            width: parent.width
            txtKey:  qsTr("Speed")//qsTr("速度")
            bSwitch: plantManager.voiceSpeed
            fontKey: vgMainPage.biggerFont()
            onSwitchChanged: plantManager.voiceSpeed = open
        }
        VGSwitch {
            width: parent.width
            txtKey:  qsTr("velocity of flow")//qsTr("流速")
            bSwitch: plantManager.voiceVS
            fontKey: vgMainPage.biggerFont()
            onSwitchChanged: plantManager.voiceVS = open
        }
        VGSwitch {
            width: parent.width
            txtKey:  qsTr("Satellities")//qsTr("星数")
            bSwitch: plantManager.voiceSat
            fontKey: vgMainPage.biggerFont()
            onSwitchChanged: plantManager.voiceSat = open
        }
        VGSwitch {
            width: parent.width
            txtKey:  qsTr("Stat text")//qsTr("文字事件")
            bSwitch: plantManager.voiceEvent
            fontKey: vgMainPage.biggerFont()
            onSwitchChanged: plantManager.voiceEvent = open
        }
    }
    Connections{
        target: vgMainPage
        onSigShowPage: root.visible = vgMainPage.isVisible(root)
        onSigBack: {
            if (page === root)
                vgMainPage.onSigBack()
        }
    }
}

