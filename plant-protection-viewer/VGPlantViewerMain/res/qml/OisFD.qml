import QtQuick          2.3
import QtQuick.Controls 1.2
import QtQuick.Dialogs  1.2

import VGGroundControl                       1.0

Rectangle {
    id:         root
    visible:    oisFD02.connect
    radius:     4
    //color:      "#7fffffff"
    width: 36 + (grid.visible ? grid.width+5 : 0)
    height: (grid.visible ? grid.height : 32) + 4

    function setDetail(b) {
        grid.visible = b
        imgDetail.visible = !b
        imgMin.visible = b
    }
    Component.onCompleted: {
        setDetail(oisFD02.detail)
    }

    VGImage {
        id: imgDetail
        anchors {top:parent.top; topMargin: 2; right: parent.right; rightMargin: 2}
        width:     32
        height:    width
        iconName: "fd02"
        onImgClicked: setDetail(true)
    }
    VGImage {
        id:        imgMin
        anchors {top:parent.top; topMargin: 2; right: parent.right; rightMargin: 2}
        width:     32
        height:    width
        iconName: "fold"
        rotation: 180
        onImgClicked: setDetail(false)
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
           text:                   qsTr("Latitude")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.latitude.toFixed(7)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   qsTr("Longitude")
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
        Text {
           text:                   oisFD02.longitude.toFixed(7)
           font:                   vgMainPage.font()
           height:                 vgMainPage.fontHeight(font)
        }
    }
}
