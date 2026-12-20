import Box2D 3.0

Body {
    id: body

    property alias fixture: box

    property alias density: box.density
    property alias friction: box.friction
    property alias restitution: box.restitution
    property alias sensor: box.sensor
    property alias categories: box.categories
    property alias collidesWith: box.collidesWith
    property alias groupIndex: box.groupIndex

    property alias x: box.x
    property alias y: box.y
    property alias width: box.width
    property alias height: box.height

    signal beginContact(Fixture other, contact contact)
    signal endContact(Fixture other, contact contact)

    Box {
        id: box

        onBeginContact: (other, contact) => body.beginContact(other, contact)
        onEndContact: (other, contact) => body.endContact(other, contact)
    }
}
