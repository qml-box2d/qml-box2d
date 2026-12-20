import QtQuick
import Box2D 3.0
import "../shared"

Item {
    id: screen
    property alias debugView: debugDraw
    width: 800
    height: 600
    focus: true

    // BOX2D WORLD
    World { id: physicsWorld }

    ScreenBoundaries {}

    Ball {
        id: ball
        x: parent.width / 2
        y: parent.height / 2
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
