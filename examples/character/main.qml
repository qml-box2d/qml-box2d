import QtQuick
import Box2D 3.0
import "../shared"

CharacterCourse {
    id: course
    dynamic: true
    characterX: player.x
    characterY: player.y

    Body { id: reference; world: course.world }
    Item {
        id: player
        x: 90; y: 400
        Body {
            id: actor
            world: course.world
            bodyType: Body.Dynamic
            fixedRotation: true
            sleepingAllowed: false
            Capsule {
                point1: Qt.point(0, -16)
                point2: Qt.point(0, 16)
                radius: 14
                density: 1
                friction: 0
                categories: Fixture.Category2
            }
        }
    }

    MoverJoint {
        id: drive
        bodyA: reference
        bodyB: actor
        collideConnected: true
        maxVelocityForce: Qt.point(course.grounded ? 150 : 40, 0)
    }
    PogoJoint {
        id: spring
        bodyB: actor
        collideConnected: true
        localAnchorB: Qt.point(0, 16)
        restLength: 24
        hertz: course.springHertz
        dampingRatio: 0.85
        maxCompressionForce: 900
        maxTensionForce: 400
    }

    property bool jumping: false
    onJump: {
        if (!grounded)
            return
        spring.bodyA = null
        grounded = false
        jumping = true
        actor.linearVelocity = Qt.point(actor.linearVelocity.x, -jumpSpeed)
    }

    Connections {
        target: course.world
        function onStepped() {
            if (player.y > course.height + 40) {
                player.x = 90
                player.y = 400
                actor.linearVelocity = Qt.point(0, 0)
            }
            if (actor.linearVelocity.y >= 0)
                course.jumping = false

            // Probe below the bottom circle. The extra reach keeps contact
            // while descending the ramp. Ignore the character's own fixture.
            const foot = actor.toWorldPoint(spring.localAnchorB)
            const end = Qt.point(foot.x, foot.y + (course.grounded ? 42 : 25))
            const hit = course.world.rayCastClosest(foot, end, {maskBits: Fixture.Category1})
            course.grounded = !course.jumping && !!hit.fixture && hit.normal.y < -0.5
            let platformSpeed = 0
            if (course.grounded) {
                const ground = hit.fixture.getBody()
                spring.normal = hit.normal
                spring.localAnchorA = ground.toLocalPoint(hit.point)
                spring.bodyA = ground
                platformSpeed = ground.getLinearVelocityFromWorldPoint(hit.point).x
            } else {
                spring.bodyA = null
            }
            drive.linearVelocity = Qt.point(course.walkSpeed + platformSpeed, 0)
        }
    }
}
