import QtQuick
import Box2D 3.0
import "../shared"

Item {
    id: screen
    property alias debugView: debugDraw
    width: 800
    height: 600
    focus: true

    // A heavy ball that will be created dynamically with the timer below
    Component {
        id: heavyBall
        PhysicsItem {
            bodyType: Body.Dynamic
            world: physicsWorld

			fixtures: Circle {
                id: circle
                radius: 40
                density: 5
                friction: 0.3
                restitution: 0.2
            }

            Rectangle {
                width: 80; height: 80
                radius: 40
                smooth: true
                color: "black"
            }
        }
    }

    Component {
        id: lightBall
        PhysicsItem {
			bodyType: Body.Dynamic
            world: physicsWorld

            fixtures: Circle {
                id: circle
                radius: 40
                density: 2
                friction: 0.3
                restitution: 0.2
            }

            Rectangle {
                width: 80; height: 80
                radius: 40
                smooth: true
                color: "black"
            }
        }
    }

    Component {
        id: extraJoint
        DistanceJoint {
            enableSpring: true
            hertz: 20
            dampingRatio: 0.5
            collideConnected: false
        }
    }

    // Timer that keeps creating heavy balls that crash down on the building
    Timer {
        running: true
        repeat: false
        interval: 4000
        onTriggered: {
            var ball = heavyBall.createObject(screen)
            ball.x =  400
            ball.y = 50
            var ball2 = lightBall.createObject(screen)
            ball2.x =  150
            ball2.y = 50
            var joint = extraJoint.createObject(screen)
            joint.bodyA = ball.body
            joint.bodyB = ball2.body
        }
    }

    // BOX2D WORLD
    World { id: physicsWorld }

    ScreenBoundaries {}

    Ball {
        id: ball
        x: 100
        y: 100
        rotation: 0
        width: 80
        height: 80
    }

    Square {
        id: square
        x: 180
        y: 120
        rotation: 0
        width: 80
        height: 80
    }

    DistanceJoint {
        id: joint
        enableSpring: true
        hertz: 15
        dampingRatio: 0.5
        collideConnected: true
        bodyA: ball.body
        bodyB: square.body
    }

    PhysicsItem {
        id: bar
        width: 300
        height: 50
        anchors.centerIn: parent

        fixtures: Box {
            width: bar.width
            height: bar.height
        }

        Rectangle {
            anchors.fill: parent
            radius: 6
            color: "black"
        }
    }

    property alias winch: winch
    property Item controls: DemoPanel {
        description: "Reel the weight in or out. The motor needs enough force to lift it against gravity. Tap the scene to kick the striped ball."
        Row {
            spacing: 5
            DemoButton { width: 64; text: "In"; checked: direction === -1; onClicked: direction = -1 }
            DemoButton { width: 64; text: "Hold"; checked: direction === 0; onClicked: direction = 0 }
            DemoButton { width: 64; text: "Out"; checked: direction === 1; onClicked: direction = 1 }
        }
        ParameterSlider { id: speed; label: "Speed"; to: 200; value: 90; unit: " px/s" }
        ParameterSlider { id: force; label: "Force limit"; to: 100; value: 60; unit: " N" }
        Text { text: "Cable length  " + screen.cableLength + " px"; color: "#183650"; font.pixelSize: 14 }
    }
    property int direction: 0
    property int cableLength: 0

    RectangleBoxBody {
        id: drum
        world: physicsWorld
        x: 670; y: 40
        width: 40; height: 26
        color: "#29475e"
        radius: 4
    }
    RectangleBoxBody {
        id: load
        world: physicsWorld
        x: 666; y: 276
        width: 48; height: 48
        bodyType: Body.Dynamic
        fixedRotation: true
        density: 1
        color: "#158779"
        radius: 5
    }
    Rectangle {
        x: drum.x + drum.width / 2 - 1
        y: drum.y + drum.height / 2
        width: 2
        height: Math.hypot(load.x + load.width / 2 - x, load.y + load.height / 2 - y)
        transformOrigin: Item.Top
        rotation: -Math.atan2(load.x + load.width / 2 - x, load.y + load.height / 2 - y) * 180 / Math.PI
        color: "#29475e"
        z: -1
    }
    DistanceJoint {
        id: winch
        bodyA: drum.body
        bodyB: load.body
        enableSpring: true
        hertz: 0
        enableLimit: true
        minLength: 50
        maxLength: 480
        enableMotor: true
        motorSpeed: screen.direction * speed.value
        maxMotorForce: force.value
    }
    Connections {
        target: physicsWorld
        function onStepped() { screen.cableLength = Math.round(winch.getCurrentLength()) }
    }

    // Debug
    DebugDraw {
        id: debugDraw
        z: 1000
        world: physicsWorld
        opacity: 0.75
        visible: false
    }

    MouseArea {
        anchors.fill: parent
        onClicked: {
            ball.body.applyLinearImpulse(
                        Qt.point((mouseX - ball.x),
                                 (mouseY - ball.y)),
                        Qt.point(ball.x, ball.y))
        }
    }
}
