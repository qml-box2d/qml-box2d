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
        description: "Drop balls on the welded branches. Lower either limit to break weaker joints."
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
        ParameterSlider { id: force; label: "Force limit"; enabled: breaking.checked; to: 30; value: 6; stepSize: 0.1; decimals: 1; unit: " N" }
        ParameterSlider { id: torque; label: "Torque limit"; enabled: breaking.checked; to: 10; value: 2; stepSize: 0.1; decimals: 1; unit: " Nm" }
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
                density: 0.1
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

            width: 20
            height: 20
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
        id: linkJoint
        WeldJoint {
            angularHertz: screen.crazy ? 15 : 0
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

    function createBranch(base,count) {
        var prevLink = base;
        var angle = Math.random() * 10 - 5;
        for (var i = 0; i < count; i++) {
            var newLink = linkComponent.createObject(screen);
            newLink.width = 20;
            newLink.height = 3 + count - i;
            if (count % 2) {
                newLink.x = prevLink.x + prevLink.width;
                newLink.y = prevLink.y - (prevLink.height / 2);
            } else {
                newLink.x = prevLink.x - newLink.width;
                newLink.y = prevLink.y - (prevLink.height / 2);
            }
            var newJoint = linkJoint.createObject(screen);
            if (count % 2) {
                newJoint.localAnchorA = Qt.point(prevLink.width, prevLink.height / 2);
                newJoint.localAnchorB = Qt.point(0, newLink.height / 2);
            } else {
                newJoint.localAnchorA = Qt.point(0, prevLink.height / 2);
                newJoint.localAnchorB = Qt.point(newLink.width, newLink.height / 2);
            }
            newJoint.referenceAngle = angle;
            newJoint.bodyA = prevLink.body;
            newJoint.bodyB = newLink.body;
            prevLink = newLink;
        }
    }

    World { id: physicsWorld }

    Component.onCompleted: {
        var prevLink = bodyA;
        for (var i = 0; i < 10; i++) {
            var newLink = linkComponent.createObject(screen);
            newLink.x = middlePosX + i * 3;
            newLink.y = (screen.height - wallMeasure - bodyA.height) - (i * 40);
            newLink.width = 20 - i * 1.5;
            newLink.height = 40;
            var newJoint = linkJoint.createObject(screen);
            if (i == 0)
                newJoint.localAnchorA = Qt.point(bodyA.width / 2, 0);
            else
                newJoint.localAnchorA = Qt.point(newLink.width / 2, 0);
            newJoint.localAnchorB = Qt.point(newLink.width / 2, newLink.height);
            newJoint.bodyA = prevLink.body;
            newJoint.bodyB = newLink.body;
            prevLink = newLink;
            createBranch(newLink, 10 - i);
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

    function xPos() {
        return (Math.floor(Math.random() * (maxBallPos - minBallPos)) + minBallPos)
    }

    Timer {
        interval: screen.crazy ? 300 : 1000
        running: true
        repeat: true
        
        onTriggered: {
            var newBox = ballComponent.createObject(screen)
            newBox.x = xPos()
            newBox.y = 50;
        }
    }
}
