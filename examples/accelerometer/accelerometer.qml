import QtQuick
import Box2D 3.0
import QtSensors
import "../shared"

Image {
    id: screen
    property alias debugView: debugDraw

    width: 640
    height: 480

    source: "background.png"

    World { id: physicsWorld }

    Repeater {
        model: 3
        delegate: WoodenBox {
            x: Math.random() * (screen.width - 100);
            y: Math.random() * (screen.height / 3);
            rotation: Math.random() * 90;
        }
    }

    ScreenBoundaries {}

    DebugDraw {
        id: debugDraw
        z: 1000
        world: physicsWorld
        opacity: 0.75
        visible: false
    }
    Accelerometer {
        Component.onCompleted: start()
        onReadingChanged: {
            var r = reading;
            physicsWorld.gravity = Qt.point(r.x, r.y);
        }
    }
}
