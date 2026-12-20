import QtQuick
import Box2D 3.0
import "../shared"

PhysicsItem {
    id: wall

    signal beginContact(Fixture other, contact contact)

    fixtures: Box {
        width: wall.width
        height: wall.height
        friction: 1
        density: 1
        onBeginContact: (other, contact) => wall.beginContact(other, contact)
    }

    Image {
        source: "images/wall.jpg"
        fillMode: Image.Tile
        anchors.fill: parent
    }
}
