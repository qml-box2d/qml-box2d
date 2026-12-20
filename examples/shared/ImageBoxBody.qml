import QtQuick
import Box2D 3.0

Image {
    id: image

    property alias body: boxBody
    property alias fixture: box

    // Body properties
    property alias world: boxBody.world
    property alias linearDamping: boxBody.linearDamping
    property alias angularDamping: boxBody.angularDamping
    property alias bodyType: boxBody.bodyType
    property alias bullet: boxBody.bullet
    property alias sleepingAllowed: boxBody.sleepingAllowed
    property alias fixedRotation: boxBody.fixedRotation
    property alias bodyEnabled: boxBody.enabled
    property alias awake: boxBody.awake
    property alias linearVelocity: boxBody.linearVelocity
    property alias angularVelocity: boxBody.angularVelocity
    property alias fixtures: boxBody.fixtures
    property alias gravityScale: boxBody.gravityScale

    // Box properties
    property alias density: box.density
    property alias friction: box.friction
    property alias restitution: box.restitution
    property alias sensor: box.sensor
    property alias categories: box.categories
    property alias collidesWith: box.collidesWith
    property alias groupIndex: box.groupIndex

    signal beginContact(Fixture other, contact contact)
    signal endContact(Fixture other, contact contact)

    Body {
        id: boxBody

        target: image

        Box {
            id: box

            width: image.width
            height: image.height

            onBeginContact: (other, contact) => image.beginContact(other, contact)
            onEndContact: (other, contact) => image.endContact(other, contact)
        }
    }
}
