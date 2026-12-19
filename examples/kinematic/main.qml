import QtQuick
import Box2D 3.0
import "../shared"

CharacterCourse {
    id: course
    characterX: 90
    characterY: 400
    property real verticalSpeed: 0

    // A standalone capsule is query geometry. No dynamic body is needed.
    Capsule {
        id: player
        point1: Qt.point(0, -16)
        point2: Qt.point(0, 16)
        radius: 14
    }

    onJump: {
        if (grounded) {
            verticalSpeed = -jumpSpeed
            grounded = false
        }
    }

    Connections {
        target: course.world
        function onStepped() {
            const world = course.world
            const scale = world.timeStep * world.pixelsPerMeter
            course.verticalSpeed += world.gravity.y * world.timeStep
            const start = Qt.point(course.characterX, course.characterY)
            const delta = Qt.point(course.walkSpeed * scale, course.verticalSpeed * scale)
            const move = world.moveCapsule(player, start, delta)
            course.characterX = move.position.x
            course.characterY = move.position.y
            course.grounded = false
            if (course.verticalSpeed >= 0) {
                // Snap down to follow the ramp, including its downhill side.
                const down = Qt.point(0, 3)
                const fraction = world.castMover(player, move.position, down)
                if (fraction < 1) {
                    course.characterY += fraction * down.y
                    course.grounded = true
                    course.verticalSpeed = 0
                }
            } else if (move.clippedDelta.y >= 0) {
                course.verticalSpeed = 0
            }
            if (course.characterY > course.height + 40) {
                course.characterX = 90
                course.characterY = 400
                course.verticalSpeed = 0
            }
        }
    }
}
