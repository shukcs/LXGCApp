import QtQuick          2.3
import QtQuick.Controls 1.2
import QtQuick.Dialogs  1.2

import VGGroundControl                       1.0

Rectangle {
    id:         root
    visible:    oisFD02.connect
    radius:     4
    //color:      "#7fffffff"
    width: 37 + (grid.visible ? grid.width+5 : 0)
    height: (grid.visible ? grid.height : 33) + 4

    function setDetail(b) {
        grid.visible = b
        imgDetail.visible = !b
        imgMin.visible = b
        oisFD02.detail = b
    }
    Component.onCompleted: {
        setDetail(oisFD02.detail)
    }

    VGToolButton {
        id: imgDetail
        anchors {top:parent.top; topMargin: 2; right: parent.right; rightMargin: 1}
        iconName: "fd02"
        onBtnClicked: setDetail(true)
    }
    VGToolButton {
        id:        imgMin
        anchors {top:parent.top; topMargin: 2; right: parent.right; rightMargin: 1}
        iconName: "fold"
        rotation: 180
        onBtnClicked: setDetail(false)
    }
    Grid {
        id: grid
        anchors {right: parent.right; rightMargin:39; top: rowSz.top}
        columns: 2
        rowSpacing: 2
        columnSpacing: 10
        Text {
           text:                   qsTr("FD02: ") + oisFD02.stat1
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.stat2
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.stat3
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.stat5
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }

        Text {
           text:                   qsTr("Latitude:")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.latitude.toFixed(7)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Longitude:")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.longitude.toFixed(7)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Altitude:")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.altitude.toFixed(4)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Roll:")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.roll.toFixed(2)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Pitch:")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.pitch.toFixed(2)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Yaw:")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.yaw.toFixed(2)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("North speed:")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.velN.toFixed(2)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("East speed:")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.velE.toFixed(2)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Ground speed:")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.velG.toFixed(2)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
    }
}
