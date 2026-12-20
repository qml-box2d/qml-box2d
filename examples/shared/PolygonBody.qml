import Box2D 3.0

Body {
    id: body

    property alias fixture: polygon

    property alias density: polygon.density
    property alias friction: polygon.friction
    property alias restitution: polygon.restitution
    property alias sensor: polygon.sensor
    property alias categories: polygon.categories
    property alias collidesWith: polygon.collidesWith
    property alias groupIndex: polygon.groupIndex

    property alias vertices: polygon.vertices

    signal beginContact(Fixture other, contact contact)
    signal endContact(Fixture other, contact contact)

    Polygon {
        id: polygon

        onBeginContact: (other, contact) => body.beginContact(other, contact)
        onEndContact: (other, contact) => body.endContact(other, contact)
    }
}
