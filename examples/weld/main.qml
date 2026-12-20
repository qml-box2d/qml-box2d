import QtQuick
import Box2D 3.0
import "../shared"

Rectangle {
    id: screen
    property alias debugView: debugDraw

    width: 800
    height: 600

    property bool crazy: false
    property int broken: 0
    property alias breakable: breaking.checked

    property Item controls: DemoPanel {
        description: "Lower either limit to make branch welds easier to break. The trunk stays rigid."
        DemoButton {
            width: parent.width
            text: "Flexible branches"
            checked: screen.crazy
            onClicked: screen.crazy = !screen.crazy
        }
        DemoButton {
            id: breaking
            width: parent.width
            text: "Breakable welds"
            checkable: true
        }
        ParameterSlider { id: force; label: "Force limit"; enabled: breaking.checked; to: 50; value: 20; stepSize: 0.1; decimals: 1; unit: " N" }
        ParameterSlider { id: torque; label: "Torque limit"; enabled: breaking.checked; to: 50; value: 30; stepSize: 0.1; decimals: 1; unit: " Nm" }
        Text { text: "Broken welds  " + screen.broken; color: "#183650"; font.pixelSize: 14 }
    }
    readonly property int wallMeasure: 40 
    readonly property int ballDiameter: 20
    readonly property int middlePosX: screen.width / 2
    readonly property int minBallPos: Math.ceil(wallMeasure)
    readonly property int maxBallPos: Math.floor(screen.width - (wallMeasure + ballDiameter))

    Component {
        id: ballComponent

        PhysicsItem {
            id: box

            width: ballDiameter
            height: ballDiameter
            bodyType: Body.Dynamic

            fixtures: Circle {
                radius: box.width / 2
                density: 0.4
                friction: 0.3
                restitution: 0.5
            }

            Rectangle {
                radius: parent.width / 2
                border.color: "blue"
                color: "#EFEFEF"
                width: parent.width
                height: parent.height
            }
        }
    }

    Component {
        id: linkComponent

        PhysicsItem {
            id: link

            z: 1
            bodyType: Body.Dynamic

            fixtures: Box {
                width: link.width
                height: link.height
                density: 0.2
                friction: 0.3
            }

            Rectangle {
                anchors.fill: parent
                border.color: "#DEDEDE"
                color: "#44A51C"
            }
        }
    }

    Component {
        id: branchJoint
        WeldJoint {
            angularHertz: screen.crazy ? 30 : 0
            angularDampingRatio: 0.5
            forceThreshold: screen.breakable ? force.value : 1e30
            torqueThreshold: screen.breakable ? torque.value : 1e30
            onThresholdExceeded: {
                bodyB = null
                screen.broken++
                destroy()
            }
        }
    }

    Component {
        id: trunkJoint
        WeldJoint {}
    }

    function createBranch(base, count) {
        const linkWidth = 20
        const right = count % 2 === 1
        const bend = (right ? -1 : 1) * Math.random() * 3
        let prevLink = base
        for (let i = 0; i < count; ++i) {
            const anchor = Qt.point(right ? prevLink.width : 0, prevLink.height / 2)
            const start = prevLink.mapToItem(screen, anchor)
            const linkHeight = 3 + count - i
            const link = linkComponent.createObject(screen, {
                x: right ? start.x : start.x - linkWidth,
                y: start.y - linkHeight / 2,
                width: linkWidth,
                height: linkHeight,
                transformOrigin: right ? Item.Left : Item.Right,
                rotation: (i + 1) * bend
            })
            branchJoint.createObject(screen, {
                localAnchorA: anchor,
                localAnchorB: Qt.point(right ? 0 : link.width, link.height / 2),
                bodyA: prevLink.body,
                bodyB: link.body
            })
            prevLink = link
        }
    }

    World { id: physicsWorld }

    Component.onCompleted: {
        const linkHeight = 40
        let prevLink = bodyA
        for (let i = 0; i < 10; ++i) {
            const linkWidth = 20 - i * 1.5
            const link = linkComponent.createObject(screen, {
                x: middlePosX - linkWidth / 2,
                y: prevLink.y - linkHeight,
                width: linkWidth,
                height: linkHeight
            })
            trunkJoint.createObject(screen, {
                localAnchorA: Qt.point(prevLink.width / 2, 0),
                localAnchorB: Qt.point(link.width / 2, link.height),
                bodyA: prevLink.body,
                bodyB: link.body
            })
            createBranch(link, 10 - i)
            prevLink = link
        }
    }

    PhysicsItem {
        id: ground
        height: wallMeasure
        anchors {
            left: parent.left
            right: parent.right
            bottom: parent.bottom
        }
        fixtures: Box {
            width: ground.width
            height: ground.height
            friction: 1
            density: 1
        }
        Rectangle {
            anchors.fill: parent
            color: "#DEDEDE"
        }
    }
    Wall {
        id: topWall
        height: wallMeasure
        anchors {
            left: parent.left
            right: parent.right
            top: parent.top
        }
    }

    Wall {
        id: leftWall
        width: wallMeasure
        anchors {
            left: parent.left
            top: parent.top
            bottom: parent.bottom
            bottomMargin: wallMeasure
        }
    }

    Wall {
        id: rightWall
        width: wallMeasure
        anchors {
            right: parent.right
            top: parent.top
            bottom: parent.bottom
            bottomMargin: wallMeasure
        }
    }

    PhysicsItem {
        id: bodyA
        width: 100
        height: 20
        x: middlePosX - (width / 2)
        y: (screen.height - wallMeasure - height)
        fixtures: Box {
            width: bodyA.width
            height: bodyA.height
        }
        Rectangle {
            anchors.fill: parent
            color: "black"
        }
    }

    DebugDraw {
        id: debugDraw
        z: 1000
        world: physicsWorld
        opacity: 1
        visible: false
    }

    function dropBall(x) {
        ballComponent.createObject(screen, { x: x, y: 50 })
    }

    Timer {
        interval: screen.crazy ? 300 : 1000
        running: true
        repeat: true
        onTriggered: {
            const x = Math.floor(Math.random() * (maxBallPos - minBallPos)) + minBallPos
            screen.dropBall(x)
        }
    }
}
