import QtQuick
import Box2D 3.0
import "../shared"

Rectangle {
    id: scene
    property alias debugView: debugDraw
    width: 800
    height: 600

    Component {
        id: ballComponent
        PhysicsItem {
            id: ball
            width: 20
            height: 20
            bodyType: Body.Dynamic

            fixtures: Circle {
                property bool isBall: true
                categories: Fixture.Category2
                radius: 10
                density: 0.5
                friction: 1
                restitution: 0.2
            }

            Rectangle {
                id: ballShape
                border.color: "#999"
                color: "#DEDEDE"
                width: parent.width
                height: parent.height
                radius: 10
            }
        }
    }

    property int mode: 0
    readonly property real halfLength: mode === 2 ? 28 : 0
    readonly property real castRadius: mode === 0 ? 0 : sizeSlider.value

    property Item controls: DemoPanel {
        description: "The bucket follows balls detected in the sweep. The tinted area shows the whole path and the dot marks contact."
        Repeater {
            model: ["Ray", "Circle", "Capsule"]
            DemoButton {
                required property int index
                required property string modelData
                text: modelData
                width: parent.width
                checked: scene.mode === index
                onClicked: scene.mode = index
            }
        }
        ParameterSlider { id: fractionSlider; label: "Range"; from: 50; to: 670; value: 640; unit: " px" }
        ParameterSlider { id: sizeSlider; label: "Radius"; enabled: scene.mode > 0; from: 4; to: 28; value: 15; unit: " px" }
    }

    World {
        id: physicsWorld
        onStepped: {
            if (scene.mode === 0) {
                rayCast(sensorRay, sensorRay.point1, sensorRay.point2)
            } else {
                const points = scene.mode === 1 ? [Qt.point(0, 0)]
                    : [Qt.point(0, -scene.halfLength), Qt.point(0, scene.halfLength)]
                shapeCast(sensorRay, sensorRay.point1, sensorRay.point2, points, scene.castRadius)
            }
        }
    }

    Item {
        id: physicsRoot
        anchors.fill: parent

        Wall {
            id: leftWall
            width: 40
            anchors {
                left: parent.left
                top: parent.top
                bottom: parent.bottom
                bottomMargin: 40
            }
        }

        Wall {
            id: rightWall
            width: 40
            anchors {
                right: parent.right
                top: parent.top
                bottom: parent.bottom
                bottomMargin: 40
            }
        }

        PhysicsItem {
            id: ground
            height: 40
            anchors {
                left: parent.left
                right: parent.right
                bottom: parent.bottom
            }
            fixtures: Polygon {
                // The ground's anchors haven't resolved when the fixture is created.
                vertices: [
                    Qt.point(0,0),
                    Qt.point(scene.width,ground.height),
                    Qt.point(0,ground.height)
                ]
                friction: 0.2
                density: 0.5
            }
            Canvas {
                id: groundCanvas
                anchors.fill: parent
                onPaint: {
                    var context = groundCanvas.getContext("2d");
                    context.beginPath();
                    context.moveTo(0,0);
                    context.lineTo(parent.width,parent.height);
                    context.lineTo(0,parent.height);
                    context.lineTo(0,0);
                    context.fillStyle = "#DEDEDE";
                    context.fill();
                }
            }
        }

        RayCast {
            id: sensorRay
            filter: ({ maskBits: Fixture.Category2 })
            property point point1: Qt.point(70, 200)
            property point point2: Qt.point(70 + fractionSlider.value, 200)
            onFixtureReported: ( fixture, point, normal, fraction ) => {
                if (fixture.isBall) {
                    intersectionPoint.x = point.x - 5;
                    intersectionPoint.y = point.y - 5;
                    intersectionPoint.opacity = 1;
                    pointHideAnimation.restart()
                    bucketAnimation.to = point.x - 15;
                    bucketAnimation.running = true;
                }
            }
        }

        Rectangle {
            x: sensorRay.point1.x - scene.castRadius
            y: sensorRay.point1.y - height / 2
            width: fractionSlider.value + 2 * scene.castRadius
            height: Math.max(2, 2 * (scene.halfLength + scene.castRadius))
            radius: scene.castRadius
            color: "#3319b3a0"
            border.color: "#118478"
            Repeater {
                model: scene.mode === 0 ? 0 : 2
                Rectangle {
                    required property int index
                    x: index * fractionSlider.value
                    height: parent.height
                    width: 2 * scene.castRadius
                    radius: scene.castRadius
                    color: "#5519b3a0"
                    border.color: "#118478"
                }
            }
        }

        PhysicsItem {
            id: bucket
            x: 60
            y: 480
            height: 50
            width: 40
            bodyType: Body.Kinematic
            fixtures: [
                Polygon {
                    vertices: [
                        Qt.point(0,0),
                        Qt.point(40,0),
                        Qt.point(35,50),
                        Qt.point(5,50)
                    ]
                },
                Edge {
                    vertices: [
                        Qt.point(0,-1),
                        Qt.point(40,-1)
                    ]
                    sensor: true
                    onBeginContact: other => {
                        if (other.isBall)
                            other.getBody().target.destroy();
                    }
                }
            ]
            Canvas {
                id:bucketCanvas
                anchors.fill: parent
                onPaint: {
                    var context = bucketCanvas.getContext("2d");
                    context.beginPath();
                    context.moveTo(0,0);
                    context.lineTo(40,0);
                    context.lineTo(35,50);
                    context.lineTo(5,50);
                    context.lineTo(0,0);
                    context.fillStyle = "lightblue";
                    context.fill();
                }
            }
            PropertyAnimation {
                id:bucketAnimation
                target: bucket
                property: "x"
                duration: 300
                easing.type: Easing.OutBack
            }
        }

        DebugDraw {
            id: debugDraw
            z: 1000
            world: physicsWorld
            opacity: 0.7
            visible: false
        }
    }

    Rectangle {
        id: intersectionPoint
        width: 10
        height: 10
        radius: 5
        color: "red"
        border.color: "yellow"
        opacity: 0
        PropertyAnimation {
            id: pointHideAnimation
            target: intersectionPoint
            property: "opacity"
            to: 0
            duration: 200
        }
    }

    Timer {
        id: rectTimer
        interval: 1000
        running: true
        repeat: true
        onTriggered: {
            var newBall = ballComponent.createObject(physicsRoot);
            newBall.x = 100 + (Math.random() * 600);
            newBall.y = 50;
        }
    }
}
