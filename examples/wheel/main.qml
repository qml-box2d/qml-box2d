import QtQuick
import Box2D 3.0
import "../shared"

Rectangle {
    id: screen
    property alias debugView: debugDraw
    width: 800
    height: 600
    color: "#EFEFFF"

    readonly property int wallMeasure: 40 
    readonly property int ballDiameter: 20
    readonly property int minBallPos: Math.ceil(wallMeasure)
    readonly property int maxBallPos: Math.floor(screen.width - (wallMeasure + ballDiameter))

    Component {
        id: ballsComponent
        PhysicsItem {
            id: ball
            width: ballDiameter
            height: ballDiameter
            bodyType: Body.Dynamic
            property color boxColor: "blue"
            fixtures: Circle {
                id: fx
                radius: ball.width / 2
                density: 0.1
                friction: 1
                restitution: 0.5
            }
            Rectangle {
                radius: parent.width / 2
                border.color: "blue"
                color: "#EFEFEF"
                width: parent.width
                height: parent.height
                smooth: true
            }
        }
    }
    World { id: physicsWorld }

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

    PhysicsItem {
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 40
        anchors.rightMargin: 40
        width: 300
        height: 300
        fixtures: Chain {
            id: ramp
            // Trace the slope downhill so its collision surface faces the car.
            vertices: [
                Qt.point(300,300),
                Qt.point(300,0),
                Qt.point(220,0),
                Qt.point(240,50),
                Qt.point(240,130),
                Qt.point(210,180),
                Qt.point(0,300)
            ]
        }
        Canvas {
            id: canvas1
            anchors.fill: parent
            onPaint: {
                var context = canvas1.getContext("2d");
                var points = ramp.vertices;
                context.beginPath();
                context.moveTo(points[0].x, points[0].y);
                for (var i = 1; i < points.length; ++i)
                    context.lineTo(points[i].x, points[i].y);
                context.fillStyle = "#AAA";
                context.fill();
            }
        }
    }

    Wall {
        anchors.right: parent.right
        anchors.rightMargin: wallMeasure
        width:500
        height: wallMeasure
        y: 220
    }

    PhysicsItem {
        id: body
        property int speed: speedSlider.value
        property int k: -1
        x: 600
        y: 100
        width: 100
        height: 20
        bodyType: Body.Dynamic
        fixtures: Box {
            width: body.width
            height: body.height
            density: 0.8
            friction: 0.5
            restitution: 0.8
        }
        Rectangle {
            anchors.fill: parent
            color: "orange"
        }
    }
    PhysicsItem {
        id: wheelA
        x: 700
        y: 100
        width: 48
        height: 48
        bodyType: Body.Dynamic
        fixtures: Circle {
            radius: wheelA.width / 2
            density: 0.8
            friction: 10
            restitution: 0.8
        }
        Image {
            source: "images/wheel.png"
            anchors.fill: parent
        }
    }

    PhysicsItem {
        id: wheelB
        x: 600
        y: 100
        width: 48
        height: 48
        bodyType: Body.Dynamic
        fixtures: Circle {
            radius: wheelB.width / 2
            density: 0.8
            friction: 10
            restitution: 0.8
        }
        Image {
            source: "images/wheel.png"
            anchors.fill: parent
        }
    }

    WheelJoint {
        id: wheelJointA
        bodyA: body.body
        bodyB: wheelA.body
        localAnchorA: Qt.point(100,10)
        localAnchorB: Qt.point(24,24)
        enableMotor: true
        motorSpeed: body.k * body.speed
        maxMotorTorque: torqueSlider.value
        hertz: stiffness.value
        dampingRatio: damping.value
        enableLimit: true
        lowerTranslation: -travel.value
        upperTranslation: travel.value
    }

    WheelJoint {
        id: wheelJointB
        bodyA: body.body
        bodyB: wheelB.body
        localAnchorA: Qt.point(0,10)
        localAnchorB: Qt.point(24,24)
        enableMotor: true
        motorSpeed: body.k * body.speed
        maxMotorTorque: torqueSlider.value
        hertz: stiffness.value
        dampingRatio: damping.value
        enableLimit: true
        lowerTranslation: -travel.value
        upperTranslation: travel.value
    }

    property Item controls: DemoPanel {
        description: "Drive off the ledge, then reverse to climb the ramp. Debug view shows the suspension."
        Row {
            spacing: 6
            DemoButton { width: 98; text: "Left"; checked: body.k < 0; onClicked: body.k = -1 }
            DemoButton { width: 98; text: "Right"; checked: body.k > 0; onClicked: body.k = 1 }
        }
        ParameterSlider { id: speedSlider; label: "Speed"; to: 720; value: 360; unit: "°/s" }
        ParameterSlider { id: torqueSlider; label: "Torque"; from: 1; to: 100; value: 50; unit: " Nm" }
        ParameterSlider { id: stiffness; label: "Suspension"; from: 1; to: 20; value: 10; unit: " Hz" }
        ParameterSlider { id: damping; label: "Damping ratio"; to: 2; value: 0.7; stepSize: 0.05; decimals: 2 }
        ParameterSlider { id: travel; label: "Travel per side"; to: 40; value: 20; unit: " px" }
    }

    DebugDraw {
        id: debugDraw
        z: 1000
        world: physicsWorld
        opacity: 0.5
        visible: false
    }

    function xPos() {
        return (Math.floor(Math.random() * (maxBallPos - minBallPos)) + minBallPos)
    }

    Timer {
        id: ballsTimer
        interval: 1000
        running: true
        repeat: true
        onTriggered: {
            var newBox = ballsComponent.createObject(screen);
            newBox.x = xPos()
            newBox.y = 50;
        }
    }
}
