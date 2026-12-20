import QtQuick
import Box2D 3.0
import QtMultimedia
import "../shared"

Rectangle {
    id: root
    property alias debugView: debugDraw

    width: 800
    height: 600

    Component {
        id: link
        Rectangle {
            id: chainBall

            width: 20
            height: 20
            x: 400
            color: "orange"
            radius: 10

            property Body body: circleBody

            CircleBody {
                id: circleBody
                target: chainBall
                world: physicsWorld

                bodyType: Body.Dynamic
                radius: 10
                friction: 0.9
                density: 0.8
            }
        }
    }

    Component {
        id: linkJoint
        RevoluteJoint {
            localAnchorA: Qt.point(10, 30)
            localAnchorB: Qt.point(10, 5)
            collideConnected: true
        }
    }

    Component {
        id: ball
        Rectangle {
            id: bulletBall

            width: 10
            height: 10
            radius: 5
            property bool explosive: false
            color: explosive ? "#e86229" : "#182b3a"
            smooth: true

            property Body body: circleBody

            CircleBody {
                id: circleBody

                target: bulletBall
                world: physicsWorld

                onBeginContact: (other, contact) => {
                    if (!bulletBall.explosive || other.getBody() === canon.body)
                        return
                    bulletBall.explosive = false
                    const manifold = contact.manifold()
                    const point = manifold ? manifold.points[0].position : circleBody.getWorldCenter()
                    physicsWorld.explode(point, blastRadius.value, strength.value, blastRadius.value / 2)
                    flash.x = point.x - flash.radius
                    flash.y = point.y - flash.radius
                    burst.restart()
                    root.explosions++
                    bulletBall.destroy()
                }
                bullet: true
                bodyType: Body.Dynamic

                radius: 5
                density: 0.9
                friction: 0.9
                restitution: 0.2
            }
        }
    }

    Component {
        id: dominoComponent
        RectangleBoxBody {
            width: 10
            height: 50
            x: 0
            y: 510
            color: "black"

            world: physicsWorld
            bodyType: Body.Dynamic

            density: 1
            friction: 0.3
            restitution: 0.5
        }
    }

    World { id: physicsWorld }

    function createDominos() {
        var i;

        for (i = 0; i < 5; i++) {
            var newDomino = dominoComponent.createObject(root);
            newDomino.x = 500 + 50 * i;
            newDomino.y = 510;
        }
        for (i = 0; i < 4; i ++) {
            newDomino = dominoComponent.createObject(root);
            newDomino.x = 525 + 50 * i;
            newDomino.y = 480;
            newDomino.rotation = 90;
        }
        for (i = 0; i < 4; i ++) {
            newDomino = dominoComponent.createObject(root);
            newDomino.x = 525 + 50 * i;
            newDomino.y = 450;
        }
        for (i = 0; i < 3; i ++) {
            newDomino = dominoComponent.createObject(root);
            newDomino.x = 550 + 50 * i;
            newDomino.y = 420;
            newDomino.rotation = 90;
        }
    }

    function createChain() {
        var i, prev = chainAnchor;
        for (i = 0; i < 12; i++) {
            var y = 300 + i * 20 - 5;
            var newLink = link.createObject(root);
            newLink.y = y;
            var newJoint = linkJoint.createObject(root);
            newJoint.bodyA = prev.body;
            newJoint.bodyB = newLink.body;
            prev = newLink;
        }
    }

    Component.onCompleted: {
        createDominos();
        createChain();
    }

    RectangleBoxBody {
        id: ground
        world: physicsWorld
        height: 40
        anchors {
            left: parent.left
            right: parent.right
            bottom: parent.bottom
        }
        friction: 1
        density: 1
        color: "#DEDEDE"
    }

    Wall {
        id: topWall
        height: 40
        anchors {
            left: parent.left
            right: parent.right
            top: parent.top
        }
    }

    Wall {
        id: leftWall
        width: 40
        anchors {
            left: parent.left
            top: parent.top
            bottom: parent.bottom
            bottomMargin: 40
        }
    }

    Wall {
        id: rightWall
        width: 40
        anchors {
            right: parent.right
            top: parent.top
            bottom: parent.bottom
            bottomMargin: 40
        }
    }

    ImageBoxBody {
        id: canon
        bodyType: Body.Dynamic
        world: physicsWorld
        x: 150
        y: 443
        source: "images/cannon.png"
        density: 0.5
    }

    ImageBoxBody {
        id: canonBase
        x: 50
        y: 493
        source: "images/cannon_base.png"
        world: physicsWorld
        density: 0.5
    }

    RevoluteJoint {
        id: joint
        bodyA: canonBase.body
        bodyB: canon.body
        localAnchorA: Qt.point(75, 18)
        localAnchorB: Qt.point(36, 19)
        collideConnected: false
        motorSpeed: 0
        enableMotor: false
        maxMotorTorque: 100
        enableLimit: true
        lowerAngle: 0
        upperAngle: -60
    }

    RectangleBoxBody {
        id: chainAnchor
        width: 20
        height: 20
        x: 400
        y: 230
        color: "black"
        world: physicsWorld
    }

    property int explosions: 0
    property alias explosive: shells.checked

    function aim(speed) {
        joint.enableMotor = true
        joint.motorSpeed = speed
        if (speed)
            gearSound.play()
        else
            gearSound.stop()
    }

    function fire() {
        const angle = joint.getJointAngle() * Math.PI / 180
        const muzzle = canon.body.toWorldPoint(Qt.point(canon.width + 10, 19))
        const shot = ball.createObject(root, {
            x: muzzle.x - 5, y: muzzle.y - 5, explosive: root.explosive
        })
        shot.body.applyLinearImpulseToCenter(Qt.point(power.value * Math.cos(angle),
                                                      power.value * Math.sin(angle)))
        shotSound.play()
    }

    property Item controls: DemoPanel {
        description: "Hold a button to aim. Explosive shells detonate on contact. The ring marks the full-strength blast radius."
        Row {
            spacing: 6
            DemoButton { width: 98; text: "Aim up"; onPressedChanged: root.aim(pressed ? -30 : 0) }
            DemoButton { width: 98; text: "Aim down"; onPressedChanged: root.aim(pressed ? 30 : 0) }
        }
        ParameterSlider { id: power; label: "Shot impulse"; from: 0.1; to: 5; value: 3; unit: " Ns"; stepSize: 0.1; decimals: 1 }
        DemoButton { id: shells; width: parent.width; text: "Explosive shells"; checkable: true; checked: true }
        ParameterSlider { id: blastRadius; label: "Blast radius"; enabled: shells.checked; from: 20; to: 220; value: 110; unit: " px" }
        ParameterSlider { id: strength; label: "Strength"; enabled: shells.checked; from: 1; to: 15; value: 4; unit: " Ns/m" }
        DemoButton { width: parent.width; text: "Fire"; onClicked: root.fire() }
    }

    Rectangle {
        id: flash
        width: blastRadius.value * 2
        height: width
        radius: width / 2
        color: "#44ff9e38"
        border.width: 3
        border.color: "#e86229"
        opacity: 0
        z: 5
        NumberAnimation {
            id: burst
            target: flash
            property: "opacity"
            from: 1
            to: 0
            duration: 450
        }
    }

    DebugDraw {
        id: debugDraw
        z: 1000
        world: physicsWorld
        visible: false
    }

    SoundEffect { id: shotSound; source: "sounds/cannon.wav" }
    SoundEffect { id: gearSound; source: "sounds/gear.wav" }
}
