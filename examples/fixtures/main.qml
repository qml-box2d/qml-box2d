import QtQuick
import Box2D 3.0
import "../shared"

Rectangle {
    id: screen
    property alias debugView: debugDraw

    width: 800
    height: 600

    readonly property int wallMeasure: 40 
    readonly property int ballDiameter: 20
    readonly property int minBallPos: Math.ceil(wallMeasure)
    readonly property int maxBallPos: Math.floor(screen.width - (wallMeasure + ballDiameter))

    Component {
        id: ballComponent
        Rectangle {
            id: ball

            width: ballDiameter
            height: ballDiameter
            radius: 10
            border.color: "blue"
            color: "#EFEFEF"

            CircleBody {
                target: ball
                world: physicsWorld

                bodyType: Body.Dynamic

                radius: ball.width / 2
                density: 0.1
                friction: 0.3
                restitution: 0.5
            }
        }
    }

    property int ballCount: 0
    property Item controls: DemoPanel {
        description: "Change the fixtures while the world runs. Turn on Debug view to see the gap in the blue platform."
        DemoButton { width: parent.width; text: "Falling balls  (" + screen.ballCount + ")"; checkable: true; onToggled: ballsTimer.running = checked }
        DemoButton { width: parent.width; text: "Resize split platform"; onClicked: {
            dynamicTest.width = dynamicTest.width === 200 ? 300 : 200
            dynamicTest.height = dynamicTest.width === 200 ? 30 : 50
        } }
        DemoButton { width: parent.width; text: "Resize static platform"; onClicked: {
            staticTest.width = staticTest.width === 100 ? 200 : 100
            staticTest.height = staticTest.width === 100 ? 25 : 50
        } }
        DemoButton { width: parent.width; text: "Change triangle"; onClicked: {
            if (polygonTest.height === 100)
                polygonTest.height = 200
            else if (polygonTest.width === 100)
                polygonTest.width = 200
            else
                polygonTest.width = polygonTest.height = 100
        } }
        DemoButton { width: parent.width; text: "Change terrain"; onClicked: ground.height = ground.height === 100 ? screen.wallMeasure : 100 }
        ParameterSlider { id: circleSize; label: "Circle radius"; from: 20; to: 75; value: 50; unit: " px" }
        ParameterSlider { id: rounding; label: "Corner radius"; to: 12; value: 9; unit: " px" }
        ParameterSlider { id: endRadius; label: "Capsule radius"; from: 5; to: 30; value: 18; unit: " px" }
    }

    PhysicsItem {
        id: capsule
        x: 100; y: 65
        width: 110; height: 60
        bodyType: Body.Dynamic
        angularVelocity: 65
        fixtures: Capsule {
            point1: Qt.point(30, 30)
            point2: Qt.point(80, 30)
            radius: endRadius.value
            density: 1
        }
        Rectangle {
            anchors.centerIn: parent
            width: 50 + height
            height: 2 * endRadius.value
            radius: endRadius.value
            color: "#7249b8"
        }
    }

    World { id: physicsWorld }

    PhysicsItem {
        function getVertices(height) {
            var pos = height;
            var arr = [];
            arr.push(Qt.point(0,0));
            arr.push(Qt.point(height,0));
            while (pos < 700) {
                var y = Math.round(Math.random() * height);
                var x = Math.round(20 + Math.random() * 40);
                pos += x;
                arr.push(Qt.point(pos,y));
            }
            arr.push(Qt.point(760,0));
            arr.push(Qt.point(800,0));
            arr.push(Qt.point(800,height));
            arr.push(Qt.point(0,height));
            // The top of the chain must run right to left to support the balls.
            return arr.reverse();
        }
        height: wallMeasure
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        z: 100
        id: ground
        fixtures: Chain {
            id: groundShape
            vertices: ground.getVertices(ground.height)
            loop: true
        }
        Canvas {
            id: groundCanvas
            anchors.fill: parent
            onPaint: {
                var context = groundCanvas.getContext("2d");
                context.beginPath();
                var points = groundShape.vertices;
                context.moveTo(points[0].x, points[0].y);
                for (var i = 1; i < points.length; i++) {
                    var point = points[i];
                    var x = point.x;
                    var y = point.y;
                    context.lineTo(x,y);
                }
                context.fillStyle = "#000000";
                context.fill();
            }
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
        id: dynamicTest
        x: 200
        y: 150
        width: 200
        height: 30
        fixtures: [
            Box {
                x: 0
                y: 0
                width: dynamicTest.width * 0.45
                height: dynamicTest.height
            },
            Box {
                x: dynamicTest.width * 0.55
                y: 0
                width: dynamicTest.width * 0.45
                height: dynamicTest.height
            }
        ]
        Rectangle {
            anchors.fill: parent
            color: "blue"
        }
    }

    PhysicsItem {
        id: staticTest
        x: 350
        y: 250
        width: 100
        height: 25
        fixtures: Box {
            x: 0
            y: 0
            width: staticTest.width
            height: staticTest.height
            radius: rounding.value
        }
        Rectangle {
            anchors.fill: parent
            color: "orange"
            radius: rounding.value
        }
    }

    PhysicsItem {
        id: radiusTest
        bodyType: Body.Dynamic
        x: 600
        y: 100
        fixtures: [
            Circle {
                id: circleShape
                radius: circleSize.value
                x: -circleShape.radius
                y: -circleShape.radius
                density: 0.9
                friction: 0.3
                restitution: 0.8
            }
        ]
        Rectangle {
            width: circleShape.radius * 2
            height: circleShape.radius * 2
            anchors.centerIn: parent
            radius: circleShape.radius
            color: "red"
        }
    }

    PhysicsItem {
        id: polygonTest
        world: physicsWorld
        bodyType: Body.Dynamic
        x: 450
        y: 50
        width: 100
        height: 100
        fixtures: Polygon {
            radius: rounding.value
            vertices: [
                Qt.point(polygonTest.width / 2,0),
                Qt.point(polygonTest.width,polygonTest.height),
                Qt.point(0,polygonTest.height)
            ]
            density: 0.9
            friction: 0.3
            restitution: 0.8
        }
        Canvas {
            anchors.fill: parent
            anchors.margins: -rounding.value
            onPaint: {
                const ctx = getContext("2d")
                ctx.reset()
                const r = rounding.value
                ctx.beginPath()
                ctx.moveTo(width / 2, r)
                ctx.lineTo(r, height - r)
                ctx.lineTo(width - r, height - r)
                ctx.closePath()
                ctx.fillStyle = ctx.strokeStyle = "#198747"
                ctx.fill()
                if (r > 0) {
                    ctx.lineJoin = "round"
                    ctx.lineWidth = 2 * r
                    ctx.stroke()
                }
            }
        }
    }

    function xPos() {
        return (Math.floor(Math.random() * (maxBallPos - minBallPos)) + minBallPos)
    }

    Timer {
        id: ballsTimer
        interval: 200
        running: false
        repeat: true
        onTriggered: {
            var newBox = ballComponent.createObject(screen);
            newBox.x = xPos();
            newBox.y = 50;
            screen.ballCount++
        }
    }

    DebugDraw {
        id: debugDraw
        z: 1000
        anchors.fill: parent
        world: physicsWorld
        opacity: 1
        visible: false
    }
}
