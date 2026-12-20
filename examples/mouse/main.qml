import QtQuick
import Box2D 3.0
import "../shared"

Rectangle {
    property alias debugView: debugDraw
    width: 800
    height: 600

    property Body pressedBody: null

    function randomColor() {
        return Qt.rgba(Math.random(), Math.random(), Math.random(), Math.random());
    }

    MotorJoint {
        id: mouseJoint
        bodyA: anchor
        linearHertz: 5
        linearDampingRatio: 0.8
    }

    MouseArea {
        id: mouseArea
        anchors.fill: parent

        onPressed: {
            if (pressedBody != null) {
                mouseJoint.maxSpringForce = pressedBody.getMass() * 500;
                const point = Qt.point(mouseX, mouseY)
                mouseJoint.localAnchorA = anchor.toLocalPoint(point)
                mouseJoint.localAnchorB = pressedBody.toLocalPoint(point)
                mouseJoint.bodyB = pressedBody;
            }
        }

        onPositionChanged: {
            if (mouseJoint.bodyB)
                mouseJoint.localAnchorA = anchor.toLocalPoint(Qt.point(mouseX, mouseY))
        }

        onReleased: {
            mouseJoint.bodyB = null;
            pressedBody = null;
        }
    }

    World { id: physicsWorld }

    RectangleBoxBody {
        id: ground
        color: "#DEDEDE"
        height: 40
        anchors {
            left: parent.left
            right: parent.right
            bottom: parent.bottom
        }
        world: physicsWorld
        friction: 1
        density: 1
    }

    Wall {
        id: topWall
        height: 40
        anchors {
            left: parent.left
            right: parent.right
            top: parent.top
        }
    }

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

    Body {
        id: anchor
        world: physicsWorld
    }

    Repeater {
        model: 20
        Rectangle {
            id: rectangle

            x: 40 + Math.random() * 720
            y: 40 + Math.random() * 520
            width: 20 + Math.random() * 100
            height: 20 + Math.random() * 100
            rotation: Math.random() * 360
            color: randomColor()
            border.color: randomColor()
            smooth: true

            Body {
                id: rectangleBody

                target: rectangle
                world: physicsWorld
                bodyType: Body.Dynamic

                Box {
                    width: rectangle.width
                    height: rectangle.height
                    density: 0.5
                    restitution: 0.5
                    friction: 0.5
                }
            }

            MouseArea {
                anchors.fill: parent
                propagateComposedEvents: true
                onPressed: mouse => {
                    mouse.accepted = false;
                    pressedBody = rectangleBody;
                }
            }
        }
    }

    DebugDraw {
        id: debugDraw
        z: 1000
        world: physicsWorld
        opacity: 0.75
        visible: false
    }
}
