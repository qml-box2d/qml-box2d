import QtQuick
import Box2D 3.0
import "../shared"

Rectangle {
    id: screen
    width: 800
    height: 600
    color: "#edf5f7"
    property alias debugView: debugDraw
    property alias windSpeed: wind.value
    property alias liftFactor: lift.value
    property alias wing: foil
    property real offset: 0

    property Item controls: DemoPanel {
        description: "Three shapes hang from identical springs in zero gravity. Change the wind and the angle to compare their deflection."
        ParameterSlider { id: wind; label: "Wind"; from: -8; to: 8; value: 6; unit: " m/s"; stepSize: 0.5; decimals: 1 }
        ParameterSlider { id: drag; label: "Drag"; to: 2; value: 1; stepSize: 0.05; decimals: 2 }
        ParameterSlider { id: lift; label: "Lift"; to: 2; value: 1; stepSize: 0.05; decimals: 2 }
        ParameterSlider { id: pitch; label: "Angle"; from: -75; to: 75; value: -25; unit: "°" }
        DemoButton { width: parent.width; text: "Reverse wind"; onClicked: wind.value = -wind.value }
        DemoButton { width: parent.width; text: "Still air"; onClicked: wind.value = 0 }
    }

    World {
        id: physicsWorld
        gravity: Qt.point(0, 0)
        onStepped: {
            const velocity = Qt.point(wind.value, 0)
            for (const shape of [circle, blade, plate])
                shape.applyWind(velocity, drag.value, lift.value)
            screen.offset = (screen.offset + wind.value * timeStep * pixelsPerMeter + 90) % 90
        }
    }
    Body { id: frame; world: physicsWorld }
    ScreenBoundaries {}

    Repeater {
        model: 3
        delegate: Rectangle {
            required property int index
            y: index * 200
            width: screen.width; height: 199
            color: index % 2 ? "#dae9ef" : "#edf5f7"
            clip: true
            Repeater {
                model: 60
                delegate: Rectangle {
                    required property int index
                    x: (index % 10 - 1) * 90 + screen.offset
                    y: 24 + Math.floor(index / 10) * 30
                    height: 2
                    width: Math.abs(wind.value) * 5
                    color: "#9bc5d2"
                }
            }
        }
    }

    component Sample: PhysicsItem {
        id: sample
        required property int lane
        required property string caption
        width: 100; height: 44
        x: 340
        y: lane * 200 + 78
        bodyType: Body.Dynamic
        fixedRotation: true
        rotation: lane === 0 ? 0 : pitch.value
        readonly property real dx: x - 340
        readonly property real dy: y - (lane * 200 + 78)

        MotorJoint {
            bodyA: frame
            bodyB: sample.body
            localAnchorA: Qt.point(390, sample.lane * 200 + 100)
            localAnchorB: Qt.point(50, 22)
            maxSpringForce: 500
            linearHertz: 0.65
            linearDampingRatio: 0.3
        }

        Rectangle {
            parent: screen
            x: 386; y: sample.lane * 200 + 96
            width: 8; height: 8; radius: 4
            color: "#26445b"
        }
        Rectangle {
            parent: screen
            x: 390; y: sample.lane * 200 + 99
            height: 2
            width: Math.hypot(sample.dx, sample.dy)
            transformOrigin: Item.Left
            rotation: Math.atan2(sample.dy, sample.dx) * 180 / Math.PI
            color: "#26445b"
            z: 1
        }
        Rectangle {
            parent: screen
            x: 18; y: sample.lane * 200 + 16
            width: 180; height: 56; radius: 6
            color: "#f7ffffff"
            Text {
                x: 12; y: 8
                text: sample.caption
                color: "#183650"
                font.pixelSize: 15
                font.bold: true
            }
            Text {
                x: 12; y: 30
                text: "x  " + Math.round(sample.dx) + " px     y  " + Math.round(sample.dy) + " px"
                color: "#406078"
                font.pixelSize: 13
            }
        }
    }

    Sample {
        lane: 0
        caption: "Circle"
        fixtures: Circle { id: circle; x: 28; radius: 22; density: 1 }
        Rectangle { anchors.centerIn: parent; width: 44; height: 44; radius: 22; color: "#6450aa" }
    }
    Sample {
        id: foil
        lane: 1
        caption: "Capsule"
        fixtures: Capsule {
            id: blade
            point1: Qt.point(10, 22)
            point2: Qt.point(90, 22)
            radius: 10
            density: 1
        }
        Rectangle { anchors.centerIn: parent; width: 100; height: 20; radius: 10; color: "#128574" }
    }
    Sample {
        lane: 2
        caption: "Box"
        fixtures: Box { id: plate; width: 100; height: 20; y: 12; density: 1 }
        Rectangle { anchors.centerIn: parent; width: 100; height: 20; color: "#dc743f" }
    }
    DebugDraw { id: debugDraw; world: physicsWorld; visible: false; z: 10 }
}
