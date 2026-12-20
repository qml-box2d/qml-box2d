import QtQuick
import "../shared"

ImageBoxBody {
    source: "../shared/images/wall.jpg"
    fillMode: Image.Tile

    world: physicsWorld

    friction: 1
    density: 1
}
