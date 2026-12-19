import QtQuick
import Box2D 3.0
import "../shared"

Rectangle {
    id: screen
    width: 800
    height: 600
    property alias debugView: debugDraw
    property alias velocityMode: velocity.checked
    property real targetX: 180
    property real phase: 0
    property int direction: 1

    property Item controls: DemoPanel {
        description: screen.velocityMode
            ? "Drive the boat at a target speed. The motor reverses near the ends of the bay."
            : "The boat follows the orange marker. Tap the water to move the target."
        Row {
            spacing: 6
            DemoButton {
                width: 98
                text: "Spring"
                checked: !velocity.checked
                onClicked: velocity.checked = false
            }
            DemoButton {
                id: velocity
                width: 98
                text: "Velocity"
                onClicked: checked = true
            }
        }
        ParameterSlider { id: speed; label: "Speed"; from: 0; to: 6; value: 2; stepSize: 0.1; decimals: 1; unit: " m/s" }
        ParameterSlider { id: force; label: "Force limit"; to: 200; value: 60; unit: " N" }
        ParameterSlider { id: torque; label: "Torque limit"; to: 50; value: 10; unit: " Nm" }
        ParameterSlider { id: frequency; label: "Frequency"; visible: !velocity.checked; from: 0.2; to: 10; value: 3; stepSize: 0.1; decimals: 1; unit: " Hz" }
        ParameterSlider { id: damping; label: "Damping ratio"; visible: !velocity.checked; to: 2; value: 0.7; stepSize: 0.05; decimals: 2 }
        ParameterSlider { id: spin; label: "Rotation"; visible: velocity.checked; from: -180; to: 180; value: 0; unit: "°/s" }
    }

    World {
        id: physicsWorld
        gravity: Qt.point(0, 0)
        onStepped: {
            screen.phase += timeStep * 3
            if (screen.velocityMode)
                screen.targetX = boat.x + boat.width / 2
            else
                screen.targetX += screen.direction * speed.value * pixelsPerMeter * timeStep
            if (screen.targetX >= 725)
                screen.direction = -1
            if (screen.targetX <= 155)
                screen.direction = 1
        }
    }

    gradient: Gradient {
        GradientStop { position: 0; color: "#b9e2f6" }
        GradientStop { position: 0.52; color: "#fff2cc" }
    }
    Rectangle { x: 620; y: 120; width: 76; height: 76; radius: 38; color: "#ffcf74" }
    Image {
        y: 300
        width: parent.width
        height: 30
        source: "images/wave.png"
        fillMode: Image.Tile
    }
    Rectangle {
        y: 330
        width: parent.width
        height: parent.height - y
        gradient: Gradient {
            GradientStop { position: 0; color: "#74c2e6" }
            GradientStop { position: 1; color: "#206f90" }
        }
    }
    Body { id: berth; world: physicsWorld }
    ScreenBoundaries {}
    PhysicsItem {
        id: boat
        width: 56
        height: 56
        x: 152
        y: 268
        bodyType: Body.Dynamic
        fixtures: Box {
            width: boat.width
            height: boat.height
            density: 1
        }
        Image { anchors.fill: parent; source: "images/boat.png" }
    }

    MotorJoint {
        id: joint
        bodyA: berth
        bodyB: boat.body
        localAnchorA: Qt.point(screen.targetX, 296 + 9 * Math.sin(screen.phase))
        localAnchorB: Qt.point(boat.width / 2, boat.height / 2)
        localAngleA: Math.sin(screen.phase) * 12

        linearHertz: frequency.value
        angularHertz: frequency.value
        linearDampingRatio: damping.value
        angularDampingRatio: damping.value
        maxSpringForce: screen.velocityMode ? 0 : force.value
        maxSpringTorque: screen.velocityMode ? 0 : torque.value

        linearVelocity: Qt.point(screen.direction * speed.value, 0)
        angularVelocity: spin.value
        maxVelocityForce: screen.velocityMode ? force.value : 0
        maxVelocityTorque: screen.velocityMode ? torque.value : 0
    }

    Rectangle {
        x: joint.localAnchorA.x - width / 2
        y: joint.localAnchorA.y - height / 2
        width: 12
        height: 12
        radius: 6
        color: "#f67834"
        border.color: "white"
        border.width: 2
        visible: !screen.velocityMode
    }
    TapHandler {
        enabled: !screen.velocityMode
        onTapped: point => screen.targetX = Math.max(100, Math.min(750, point.position.x))
    }

    DebugDraw { id: debugDraw; world: physicsWorld; visible: false }
}
