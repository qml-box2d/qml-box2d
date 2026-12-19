import QtQuick
import Box2D 3.0
import "../shared"

Rectangle {
    id: screen
    width: 800
    height: 600
    color: "#f7fafb"

    property alias debugView: debugDraw
    property alias ignorePair: pair.checked
    property alias highOnly: high.checked
    readonly property string highBit: "0x8000000000000000"
    property point center: Qt.point(400, 490)
    property var hits: []

    property Item controls: DemoPanel {
        description: "The two blocks on the track share a FilterJoint. Toggle it to let them pass through each other."
        DemoButton {
            id: pair
            width: parent.width
            text: "Ignore this pair"
            checkable: true
            checked: true
        }
        Text {
            width: parent.width
            wrapMode: Text.WordWrap
            font.pixelSize: 14
            color: "#496377"
            text: "Below, blue and red pieces pass through their own colour. Green uses bit 64. Drag the circle to query nearby pieces."
        }
        DemoButton {
            id: same
            text: "Same colours collide"
            width: parent.width
            checkable: true
        }
        DemoButton {
            id: high
            width: parent.width
            text: "Query green only"
            checkable: true
        }
        ParameterSlider { id: radiusSlider; label: "Query radius"; from: 30; to: 200; value: 130; unit: " px" }
        Text {
            color: "#183650"
            text: "Matches  " + screen.hits.length + "\nMask  " + screen.queryMask
            font.pixelSize: 13
            lineHeight: 1.5
        }
    }

    readonly property string queryMask: highOnly ? highBit : "0x800000000000000c"

    World {
        id: physicsWorld
        onStepped: screen.hits = overlapShape(screen.center, [Qt.point(0, 0)],
                                             radiusSlider.value, {maskBits: screen.queryMask})
    }
    ScreenBoundaries {}

    Rectangle { width: parent.width; height: 155; color: "#e5edf1" }
    Rectangle { y: 76; width: parent.width; height: 2; color: "#b2c8d3" }
    component Runner: RectangleBoxBody {
        width: 60; height: 60
        y: 47
        radius: 5
        world: physicsWorld
        bodyType: Body.Dynamic
        gravityScale: 0
        fixedRotation: true
        restitution: 1
        density: 1
        categories: Fixture.Category2
        opacity: 0.85
    }
    Runner { id: left; x: 90; color: "#186a95"; linearVelocity: Qt.point(6, 0) }
    Runner { id: right; x: 650; color: "#ea7841"; linearVelocity: Qt.point(-6, 0) }
    FilterJoint {
        bodyA: left.body
        bodyB: right.body
        collideConnected: !screen.ignorePair
    }

    RectangleBoxBody {
        y: 155
        width: screen.width; height: 6
        world: physicsWorld
        color: "#29475e"
    }
    Repeater {
        model: 15
        delegate: RectangleBoxBody {
            required property int index
            readonly property int group: index % 3
            width: 52; height: 52
            x: 92 + (index % 5) * 142
            y: 180 + Math.floor(index / 5) * 90
            rotation: index * 23
            color: ["#358cc5", "#e56355", "#12a082"][group]
            opacity: 0.85
            border.width: screen.hits.indexOf(fixture) >= 0 ? 4 : 0
            border.color: "#103146"

            world: physicsWorld
            bodyType: Body.Dynamic
            sleepingAllowed: false
            density: 1
            friction: 0.3
            restitution: 0.65
            fixture.categoryBits: ["0x4", "0x8", screen.highBit][group]
            fixture.maskBits: same.checked || group === 2 ? "0xffffffffffffffff"
                              : group === 0 ? "0x8000000000000009" : "0x8000000000000005"
        }
    }
    Rectangle {
        width: 2 * radiusSlider.value
        height: width
        radius: width / 2
        x: screen.center.x - radius
        y: screen.center.y - radius
        color: "#1214756b"
        border.width: 2
        border.color: "#14756b"
    }
    MouseArea {
        anchors.fill: parent
        onPressed: mouse => screen.center = Qt.point(mouse.x, mouse.y)
        onPositionChanged: mouse => screen.center = Qt.point(mouse.x, mouse.y)
    }
    DebugDraw { id: debugDraw; world: physicsWorld; visible: false }
}
