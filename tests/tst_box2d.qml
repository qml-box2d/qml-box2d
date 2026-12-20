import QtQuick
import QtQuick.Window
import QtTest
import Box2D 2.0

Item {
    id: root
    width: 800
    height: 300

    Component {
        id: edgeScene
        Rectangle {
            anchors.fill: parent
            color: "black"
            property alias draw: debugDraw
            property alias edge: edge
            World { id: physicsWorld; running: false; pixelsPerMeter: 50 }
            Body {
                world: physicsWorld
                Edge {
                    id: edge
                    vertices: [Qt.point(20, 40), Qt.point(80, 40)]
                }
            }
            DebugDraw {
                id: debugDraw
                anchors.fill: parent
                world: physicsWorld
                flags: DebugDraw.Shape
            }
        }
    }

    Component {
        id: distanceScene
        Item {
            property alias world: physicsWorld
            property alias joint: joint
            property alias box: box
            World { id: physicsWorld; running: false; pixelsPerMeter: 50 }
            Body { id: anchor; world: physicsWorld }
            Item {
                id: box
                y: 10
                Body {
                    id: bob
                    world: physicsWorld
                    bodyType: Body.Dynamic
                    fixedRotation: true
                    Box { width: 10; height: 10; density: 1 }
                }
            }
            DistanceJoint {
                id: joint
                bodyA: anchor
                bodyB: bob
                localAnchorB: Qt.point(0, 0)
                maxLength: 40
            }
        }
    }

    Component {
        id: wheelScene
        Item {
            property alias wheel: wheel
            World { id: physicsWorld; running: false; pixelsPerMeter: 50 }
            Body { id: anchor; world: physicsWorld }
            Body {
                id: rotor
                world: physicsWorld
                bodyType: Body.Dynamic
                angularVelocity: 90
                Box { width: 50; height: 50; density: 2 }
            }
            WheelJoint {
                id: wheel
                bodyA: anchor
                bodyB: rotor
                onCreated: setLinearStiffness(1, 0.5)
            }
        }
    }

    Component {
        id: worldScene
        Item {
            id: sceneRoot
            property alias body: movingBody
            property alias second: second
            property World observedWorld: movingBody.world
            property int changes: 0

            World { id: first; running: false }
            World { id: second; running: false }
            Body {
                id: movingBody
                world: first
                onWorldChanged: sceneRoot.changes++
            }
        }
    }

    Component {
        id: contactScene
        Item {
            id: contactRoot
            property alias world: physicsWorld
            property int contacts: 0

            World { id: physicsWorld; running: false }
            Body {
                world: physicsWorld
                Box {
                    width: 20
                    height: 20
                    sensor: true
                    onBeginContact: {
                        contactRoot.contacts++
                        physicsWorld.enableContactEvents = false
                    }
                }
            }
            Body {
                world: physicsWorld
                bodyType: Body.Dynamic
                Box { width: 10; height: 10; density: 1 }
            }
        }
    }

    Component { id: extraWorld; World { running: false } }
    Component { id: extraBox; Box { width: 10; height: 10; density: 1 } }
    Component { id: extraTarget; Item {} }

    TestCase {
        name: "Box2D"
        when: windowShown

        function test_disableEventsDuringContact() {
            const scene = createTemporaryObject(contactScene, root)
            scene.world.step()
            compare(scene.contacts, 1)
            compare(scene.world.enableContactEvents, false)
            scene.world.step()
            compare(scene.contacts, 1)
        }

        function test_independentLifetimes() {
            const scene = createTemporaryObject(worldScene, root)
            const body = scene.body
            const world = extraWorld.createObject(scene) as World
            const box = extraBox.createObject(scene) as Box
            const target = extraTarget.createObject(scene)
            body.world = world
            body.bodyType = Body.Dynamic
            body.target = target
            body.addFixture(box)
            compare(body.fixtures.length, 1)
            verify(body.getMass() > 0)

            target.destroy()
            tryVerify(() => body.target === null)
            world.step()
            world.pixelsPerMeter = 40

            world.destroy()
            tryVerify(() => body.world === null)
            box.width = 20
            body.world = scene.second
            verify(body.getMass() > 0)

            box.destroy()
            tryVerify(() => body.fixtures.length === 0)
            compare(body.getMass(), 0)
            scene.second.step()
        }

        function test_worldChanged() {
            const scene = createTemporaryObject(worldScene, root)
            scene.changes = 0
            scene.body.world = scene.second
            compare(scene.observedWorld, scene.second)
            scene.body.world = scene.second
            compare(scene.changes, 1)
            scene.body.world = null
            compare(scene.observedWorld, null)
            compare(scene.changes, 2)
        }

        function test_combinedFlags() {
            const scene = createTemporaryObject(edgeScene, root)
            scene.draw.flags = DebugDraw.Shape | DebugDraw.Joint
            compare(scene.draw.flags, 3)
            scene.edge.categories = Fixture.Category1 | Fixture.Category3
            compare(scene.edge.categories, 5)
            scene.edge.collidesWith = Fixture.Category2 | Fixture.Category4
            compare(scene.edge.collidesWith, 10)
        }

        function test_showDebugDraw_data() {
            return [{tag: "visible", fade: false}, {tag: "opacity", fade: true}]
        }

        function test_showDebugDraw(data) {
            const scene = createTemporaryObject(edgeScene, root)
            const draw = scene.draw
            verify(waitForRendering(scene))
            if (data.fade)
                draw.opacity = 0
            else
                draw.visible = false
            verify(waitForRendering(scene))

            scene.edge.vertices = [Qt.point(20, 90), Qt.point(80, 90)]
            draw.world.step()
            draw.visible = true
            draw.opacity = 1
            // Leave the world paused so a later step cannot mask a stale frame.
            verify(waitForRendering(scene))
            const image = grabImage(scene)
            const scale = scene.Screen.devicePixelRatio
            const x = Math.floor(20.5 * scale)
            compare(image.green(x, Math.floor(40.5 * scale)), 0)
            verify(image.green(x, Math.floor(90.5 * scale)) > 200)
        }

        function test_clearDebugDraw_data() {
            return [{tag: "detach", detach: true}, {tag: "flags", detach: false}]
        }

        function test_clearDebugDraw(data) {
            const scene = createTemporaryObject(edgeScene, root)
            verify(waitForRendering(scene))
            const scale = scene.Screen.devicePixelRatio
            const x = Math.floor(20.5 * scale)
            const y = Math.floor(40.5 * scale)
            verify(grabImage(scene).green(x, y) > 200)

            if (data.detach)
                scene.draw.world = null
            else
                scene.draw.flags = DebugDraw.Joint
            verify(waitForRendering(scene))
            compare(grabImage(scene).green(x, y), 0)
        }

        function test_edgeEndpoints() {
            const scene = createTemporaryObject(edgeScene, root)
            verify(waitForRendering(scene))
            const image = grabImage(scene)
            // Sample the center of each logical pixel in the captured image.
            const scale = scene.Screen.devicePixelRatio
            function green(x, y) {
                return image.green(Math.floor((x + 0.5) * scale),
                                   Math.floor((y + 0.5) * scale))
            }
            for (const x of [20, 80]) {
                // Both endpoints are four pixels wide, centered on the edge.
                verify(green(x - 2, 38) > 200)
                verify(green(x + 1, 41) > 200)
                compare(green(x - 3, 38), 0)
                compare(green(x + 2, 41), 0)
            }
        }

        function test_distanceLimits() {
            const scene = createTemporaryObject(distanceScene, root)
            for (let i = 0; i < 120; ++i)
                scene.world.step()
            fuzzyCompare(scene.box.y, 40, 0.1)
            scene.joint.maxLength = 25
            scene.world.step()
            fuzzyCompare(scene.box.y, 25, 0.1)
            scene.joint.minLength = 60
            scene.joint.maxLength = 60
            scene.world.step()
            fuzzyCompare(scene.box.y, 60, 0.1)
        }

        function test_releaseRigidJoint() {
            const scene = createTemporaryObject(distanceScene, root)
            scene.joint.minLength = 40
            for (let i = 0; i < 120; ++i)
                scene.world.step()
            fuzzyCompare(scene.box.y, 40, 0.1)

            scene.joint.maxLength = 80
            for (let i = 0; i < 120; ++i)
                scene.world.step()
            fuzzyCompare(scene.box.y, 80, 0.1)
        }

        function test_disableDistanceSpring() {
            const scene = createTemporaryObject(distanceScene, root)
            scene.joint.maxLength = 80
            scene.joint.length = 40
            scene.joint.stiffness = 500
            scene.joint.damping = 10
            for (let i = 0; i < 120; ++i)
                scene.world.step()
            fuzzyCompare(scene.box.y, 40, 0.1)

            scene.joint.stiffness = 0
            for (let i = 0; i < 120; ++i)
                scene.world.step()
            fuzzyCompare(scene.box.y, 80, 0.1)
        }

        function test_wheel() {
            const scene = createTemporaryObject(wheelScene, root)
            fuzzyCompare(scene.wheel.getJointSpeed(), -Math.PI / 2, 0.001)
            const omega = 2 * Math.PI
            fuzzyCompare(scene.wheel.stiffness, 2 * omega * omega, 0.001)
            fuzzyCompare(scene.wheel.damping, 2 * omega, 0.001)
        }

        function dynamicItems(scene) {
            const items = []
            for (const item of scene.children) {
                if (item.bodyType === Body.Dynamic)
                    items.push(item)
            }
            return items
        }

        function test_wheelRamp() {
            const component = Qt.createComponent("../examples/wheel/main.qml")
            compare(component.status, Component.Ready, component.errorString())
            const scene = createTemporaryObject(component, root)
            // Start the car on the ground just left of the ramp.
            const parts = dynamicItems(scene)
            for (const item of parts) {
                item.x -= 310
                item.y += 400
            }
            const car = parts.find(item => item.speed !== undefined)
            verify(car !== undefined)
            car.world.running = false
            car.k = 1
            car.speed = 540
            for (let i = 0; i < 120; ++i)
                car.world.step()

            const center = car.body.getWorldCenter()
            verify(center.x > 540)
            // The slope rises 120 pixels over a horizontal run of 210.
            verify(center.y < 560 - (center.x - 460) * 120 / 210)
        }

        function test_dragRod() {
            const component = Qt.createComponent("../examples/revoluteplotangle/Revolute.qml")
            const scene = createTemporaryObject(component, root)
            mousePress(scene, 490, 150)
            verify(scene.pressedBody !== null)
            const world = scene.pressedBody.world
            world.running = false
            const start = scene.getJointAngle()
            mouseMove(scene, 400, 240)
            for (let i = 0; i < 40; ++i)
                world.step()
            mouseRelease(scene, 400, 240)
            verify(Math.abs(scene.getJointAngle() - start) > 30)
        }

        function test_tubeWall() {
            const component = Qt.createComponent("../examples/contacts/main.qml")
            const scene = createTemporaryObject(component, root)
            const box = scene.createBox(710, 300)
            box.world.running = false
            box.linearVelocity = Qt.point(-5, 0)
            for (let i = 0; i < 30; ++i)
                box.world.step()
            // The box should hit the inner wall as it travels up the tube.
            verify(box.x >= 680)
            verify(box.x < 710)
            verify(box.y < 300)
        }

        function test_weld() {
            const component = Qt.createComponent("../examples/weld/main.qml")
            const scene = createTemporaryObject(component, root)
            const links = dynamicItems(scene)
            verify(links.length > 0)
            const world = links[0].world
            world.running = false
            for (let i = 0; i < 240; ++i)
                world.step()
            scene.crazy = true
            for (let i = 0; i < 600; ++i)
                world.step()
            // Without impacts the branches should settle instead of spinning up.
            for (const link of links)
                verify(Math.abs(link.angularVelocity) < 360)
        }
    }
}
