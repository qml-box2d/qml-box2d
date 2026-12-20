pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Window
import QtQuick.Controls.Basic
import "shared"

Window {
    id: window
    title: "Box2D examples"
    width: 1250
    height: 694
    minimumWidth: 860
    minimumHeight: 510
    color: "#e9eff3"
    visible: true

    readonly property var scene: sceneLoader.item
    readonly property Item controls: scene && "controls" in scene ? scene.controls : null
    readonly property Item debugView: scene ? scene.debugView : null

    function reload() {
        const debug = debugView && debugView.visible
        sceneLoader.active = false
        sceneLoader.active = true
        if (debugView)
            debugView.visible = debug
    }

    ListModel {
        id: scenesList
        ListElement {
            name: "Accelerometer"
            path: "accelerometer/accelerometer.qml"
        }
        ListElement {
            name: "Angle tracking"
            path: "angletracking/angleTracking.qml"
        }
        ListElement {
            name: "Boxes"
            path: "boxes/boxes.qml"
        }
        ListElement {
            name: "Cannon"
            path: "cannon/main.qml"
        }
        ListElement {
            name: "Character"
            path: "character/main.qml"
        }
        ListElement {
            name: "Contacts"
            path: "contacts/main.qml"
        }
        ListElement {
            name: "Demolition"
            path: "demolition/demolition.qml"
        }
        ListElement {
            name: "Distance"
            path: "distance/distance.qml"
        }
        ListElement {
            name: "Filtering"
            path: "filtering/filtering.qml"
        }
        ListElement {
            name: "Fixtures"
            path: "fixtures/main.qml"
        }
        ListElement {
            name: "Friction"
            path: "friction/main.qml"
        }
        ListElement {
            name: "Impulse"
            path: "impulse/impulse.qml"
        }
        ListElement {
            name: "Kinematic"
            path: "kinematic/main.qml"
        }
        ListElement {
            name: "Monera"
            path: "monera/monera.qml"
        }
        ListElement {
            name: "Motor joint"
            path: "motorjoint/boat.qml"
        }
        ListElement {
            name: "Mouse"
            path: "mouse/main.qml"
        }
        ListElement {
            name: "Moving box"
            path: "movingBox/movingBox.qml"
        }
        ListElement {
            name: "Polygons"
            path: "polygons/polygons.qml"
        }
        ListElement {
            name: "Prismatic"
            path: "prismatic/prismatic.qml"
        }
        ListElement {
            name: "Ray cast"
            path: "raycast/main.qml"
        }
        ListElement {
            name: "Replay"
            path: "replay/main.qml"
        }
        ListElement {
            name: "Revolute"
            path: "revolute/revolute.qml"
        }
        ListElement {
            name: "Revolute plot"
            path: "revoluteplotangle/revolutePlotAngle.qml"
        }
        ListElement {
            name: "Rope"
            path: "rope/main.qml"
        }
        ListElement {
            name: "Weld"
            path: "weld/main.qml"
        }
        ListElement {
            name: "Wheel"
            path: "wheel/main.qml"
        }
        ListElement {
            name: "Wind tunnel"
            path: "wind/main.qml"
        }
    }

    Rectangle {
        id: sidebar
        width: 182
        height: parent.height
        color: "#142e42"

        Text {
            x: 18
            height: 60
            verticalAlignment: Text.AlignVCenter
            text: "Box2D"
            color: "#86e1cc"
            font.pixelSize: 23
            font.bold: true
        }

        ListView {
            id: list
            anchors.fill: parent
            anchors.topMargin: 60
            anchors.bottomMargin: 8
            clip: true
            model: scenesList
            ScrollBar.vertical: ScrollBar {}
            delegate: ItemDelegate {
                id: entry
                required property int index
                required property string name
                required property string path
                width: list.width
                height: 36
                highlighted: ListView.isCurrentItem
                contentItem: Text {
                    leftPadding: 8
                    text: entry.name
                    color: entry.highlighted ? "#102a3e" : "#ecf4fa"
                    font.pixelSize: 14
                    font.weight: entry.highlighted ? Font.DemiBold : Font.Normal
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    anchors.fill: parent
                    anchors.margins: 2
                    anchors.leftMargin: 9
                    anchors.rightMargin: 9
                    radius: 6
                    color: entry.highlighted ? "#86e1cc" : entry.hovered ? "#27475e" : "transparent"
                }
                onClicked: {
                    list.currentIndex = index
                    sceneLoader.source = path
                    sceneLoader.forceActiveFocus()
                }
            }
        }
    }

    Rectangle {
        id: header
        anchors.left: sidebar.right
        anchors.right: parent.right
        height: 60

        Text {
            anchors.left: parent.left
            anchors.leftMargin: 20
            anchors.verticalCenter: parent.verticalCenter
            text: list.currentIndex < 0 ? "" : scenesList.get(list.currentIndex).name
            font.pixelSize: 20
            font.weight: Font.DemiBold
            color: "#142e42"
        }

        Row {
            anchors.right: parent.right
            anchors.rightMargin: 18
            anchors.verticalCenter: parent.verticalCenter
            spacing: 10
            DemoButton {
                text: "Debug view"
                enabled: !!window.debugView
                checked: !!window.debugView && window.debugView.visible
                onClicked: window.debugView.visible = !checked
            }
            DemoButton {
                text: "Reset"
                onClicked: window.reload()
            }
        }
    }

    Rectangle {
        anchors.top: header.bottom
        anchors.bottom: parent.bottom
        anchors.right: parent.right
        anchors.topMargin: 1
        width: window.controls ? window.controls.width + 36 : 0
        id: inspector
        clip: true

        Flickable {
            id: form
            anchors.fill: parent
            anchors.margins: 18
            clip: true
            contentHeight: window.controls ? window.controls.height : 0
            boundsBehavior: Flickable.StopAtBounds
            ScrollBar.vertical: ScrollBar {}
        }
    }

    Item {
        anchors.top: header.bottom
        anchors.bottom: parent.bottom
        anchors.left: sidebar.right
        anchors.right: inspector.left

        Rectangle {
            anchors.centerIn: parent
            width: 800
            height: 600
            scale: Math.min((parent.width - 24) / width, (parent.height - 24) / height)
            clip: true
            Loader {
                id: sceneLoader
                objectName: "sceneLoader"
                anchors.fill: parent
                focus: true
                onLoaded: {
                    if (window.controls)
                        window.controls.parent = form.contentItem
                    form.contentY = 0
                    forceActiveFocus()
                }
            }
            Text {
                anchors.centerIn: parent
                visible: sceneLoader.status === Loader.Error
                text: "Couldn't load this example. Check the console for missing Qt modules."
            }
        }
    }

    Component.onCompleted: {
        for (let i = 0; i < scenesList.count; ++i) {
            if (scenesList.get(i).path === "motorjoint/boat.qml") {
                list.currentIndex = i
                sceneLoader.source = scenesList.get(i).path
                break
            }
        }
    }
}
