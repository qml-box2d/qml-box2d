import Box2D 3.0

Body {
    id: body

    property alias fixture: edge

    property alias density: edge.density
    property alias friction: edge.friction
    property alias restitution: edge.restitution
    property alias sensor: edge.sensor
    property alias categories: edge.categories
    property alias collidesWith: edge.collidesWith
    property alias groupIndex: edge.groupIndex

    property alias vertices: edge.vertices

    signal beginContact(Fixture other, contact contact)
    signal endContact(Fixture other, contact contact)

    Edge {
        id: edge

        onBeginContact: (other, contact) => body.beginContact(other, contact)
        onEndContact: (other, contact) => body.endContact(other, contact)
    }
}
