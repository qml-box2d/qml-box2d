import Box2D 3.0

Body {
    id: body

    property alias fixture: chain

    property alias density: chain.density
    property alias friction: chain.friction
    property alias restitution: chain.restitution
    property alias sensor: chain.sensor
    property alias categories: chain.categories
    property alias collidesWith: chain.collidesWith
    property alias groupIndex: chain.groupIndex

    property alias vertices: chain.vertices
    property alias loop: chain.loop
    property alias prevVertex: chain.prevVertex
    property alias nextVertex: chain.nextVertex

    signal beginContact(Fixture other, contact contact)
    signal endContact(Fixture other, contact contact)

    Chain {
        id: chain

        onBeginContact: (other, contact) => body.beginContact(other, contact)
        onEndContact: (other, contact) => body.endContact(other, contact)
    }
}
