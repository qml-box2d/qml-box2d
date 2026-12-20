import QtQuick
import QtQuick.Window
import QtTest
import Box2D 3.0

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
                enableSpring: true
                enableLimit: true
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
            property alias world: physicsWorld
            World { id: physicsWorld; running: false; pixelsPerMeter: 50 }
            Body { id: anchor; world: physicsWorld }
            Item {
                Body {
                    id: rotor
                    world: physicsWorld
                    bodyType: Body.Dynamic
                    angularVelocity: 90
                    Box { width: 50; height: 50; density: 2 }
                }
            }
            WheelJoint {
                id: wheel
                bodyA: anchor
                bodyB: rotor
                hertz: 1
                dampingRatio: 0.5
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

    Component {
        id: chainSensor
        Chain {
            sensor: true
            vertices: [Qt.point(190, 60), Qt.point(60, 60), Qt.point(30, 40)]
        }
    }
    Component {
        id: extraPolygon
        Polygon {
            density: 1
            vertices: [Qt.point(0, 0), Qt.point(10, 0), Qt.point(20, 0)]
        }
    }
    Component { id: debugScene; DebugDraw { width: 300; height: 150; flags: DebugDraw.Everything } }
    Component { id: moverJoint; MoverJoint {} }
    Component { id: filterJoint; FilterJoint {} }
    Component { id: pogoJoint; PogoJoint {} }
    Component { id: prismaticJoint; PrismaticJoint {} }
    Component { id: revoluteJoint; RevoluteJoint {} }
    Component {
        id: capsuleFixture
        Capsule {
            point1: Qt.point(0, 0)
            point2: Qt.point(0, 30)
            radius: 5
            density: 1
        }
    }

    Component { id: motorJoint; MotorJoint {} }
    Component { id: extraWorld; World { running: false } }
    Component { id: extraBox; Box { width: 10; height: 10; density: 1 } }
    Component { id: extraTarget; Item {} }

    Component {
        id: queryScene
        Item {
            id: parentScene
            property alias world: physicsWorld
            property alias item: item
            property alias anchor: obstacle
            property alias wall: wall
            property alias body: body
            property alias box: box
            property alias ray: ray
            property int begins: 0
            property int ends: 0
            property int hits: 0
            property point hitPoint
            property point normal

            World { id: physicsWorld; gravity: Qt.point(0, 0); running: false }
            Item {
                id: item
                x: 100
                y: 50
                width: 20
                height: 20
                Body {
                    id: body
                    target: item
                    world: physicsWorld
                    bodyType: Body.Dynamic
                    Box {
                        id: box
                        width: 20
                        height: 20
                        density: 1
                        onBeginContact: parentScene.begins++
                        onEndContact: parentScene.ends++
                    }
                }
            }
            Body {
                id: obstacle
                world: physicsWorld
                Box { id: wall; x: 200; y: 50; width: 20; height: 20 }
            }
            RayCast {
                id: ray
                onFixtureReported: (fixture, point, normal, fraction) => {
                    parentScene.hits++
                    parentScene.hitPoint = point
                    parentScene.normal = normal
                    maxFraction = 0
                }
            }
        }
    }

    TestCase {
        name: "Box2D"
        when: windowShown

        function comparePoint(actual, expected, tolerance) {
            fuzzyCompare(actual.x, expected.x, tolerance)
            fuzzyCompare(actual.y, expected.y, tolerance)
        }

        function test_recording() {
            const scene = createTemporaryObject(queryScene, root)
            const world = scene.world
            world.startRecording()
            verify(world.recording)
            scene.body.linearVelocity = Qt.point(2, 1)
            world.step()
            world.rayCastClosest(Qt.point(0, 60), Qt.point(300, 60))
            const first = world.getStateHash()
            world.step()
            const last = world.getStateHash()
            const replay = world.stopRecording()
            verify(!world.recording)
            verify(!replay.snapshot)
            compare(replay.frameCount, 2)
            verify(replay.step())
            compare(replay.frame, 1)
            compare(replay.queryCount, 1)
            compare(replay.getStateHash(), first)
            verify(replay.step())
            compare(replay.getStateHash(), last)
            verify(!replay.step())
            replay.seekFrame(1)
            compare(replay.getStateHash(), first)
            replay.restart()
            compare(replay.frame, 0)
            compare(world.getStateHash(), last)
        }

        function test_snapshot() {
            const scene = createTemporaryObject(queryScene, root)
            scene.body.linearVelocity = Qt.point(-1, 0)
            scene.world.step()
            const initial = scene.world.getStateHash()
            const copy = scene.world.snapshot()
            verify(copy.snapshot)
            compare(copy.getStateHash(), initial)
            copy.step()
            compare(scene.world.getStateHash(), initial)
            scene.world.step()
            compare(copy.getStateHash(), scene.world.getStateHash())
            copy.restart()
            compare(copy.getStateHash(), initial)
        }

        function test_worldSettings() {
            const world = createTemporaryObject(extraWorld, root) as World
            world.enableWarmStarting = false
            world.gravity = Qt.point(2, 3)
            world.contactRecycleDistance = 0.02
            world.workerCount = 2
            compare(world.workerCount, 2)
            compare(world.gravity, Qt.point(2, 3))
            compare(world.enableWarmStarting, false)
            fuzzyCompare(world.contactRecycleDistance, 0.02, 0.0001)
            world.restitutionIterations = 3
            world.enableRestitutionPropagation = true
            const scene = createTemporaryObject(queryScene, root)
            scene.body.world = world
            world.maxLinearSpeed = 2
            scene.body.linearVelocity = Qt.point(10, 0)
            const hash = world.getStateHash()
            world.step()
            fuzzyCompare(scene.body.linearVelocity.x, 2, 0.01)
            verify(hash !== world.getStateHash())
            compare(world.getCounters().bodyCount, 1)
            compare(world.getCounters().shapeCount, 1)
            verify(world.getBounds().width >= 20)
        }

        function test_queries() {
            const scene = createTemporaryObject(queryScene, root)
            const world = scene.world
            const origin = Qt.point(0, 0)
            const from = Qt.point(0, 60)
            const to = Qt.point(260, 60)
            const high = "0x8000000000000000"
            scene.box.categoryBits = high
            compare(scene.box.categoryBits, high)
            compare(world.overlapAABB(Qt.rect(95, 55, 10, 10))[0], scene.box)
            compare(world.overlapShape(Qt.point(94, 60), [origin], 5).length, 0)
            compare(world.overlapShape(Qt.point(94, 60), [origin], 7)[0], scene.box)
            compare(world.overlapShape(Qt.point(110, 60), [origin], 1, {maskBits: 1}).length, 0)
            compare(world.rayCastClosest(from, to).fixture, scene.box)
            comparePoint(world.rayCastClosest(from, to, {maskBits: 1}).point, Qt.point(200, 60), 0.1)
            scene.ray.filter = {maskBits: high}
            world.shapeCast(scene.ray, Qt.point(0, 45), Qt.point(250, 45), [origin], 10)
            compare(scene.hits, 1)
            fuzzyCompare(scene.hitPoint.y, 50, 0.5)
            world.rayCast(scene.ray, from, to)
            compare(scene.hits, 2)
            comparePoint(scene.hitPoint, Qt.point(100, 60), 0.1)
            scene.box.categories = Fixture.Category2
            compare(scene.box.categoryBits, "0x2")
        }

        function test_explode() {
            const scene = createTemporaryObject(queryScene, root)
            scene.world.explode(Qt.point(90, 60), 50, 1, 0, {maskBits: 2})
            comparePoint(scene.body.linearVelocity, Qt.point(0, 0), 0.001)
            scene.world.explode(Qt.point(90, 60), 50, 1)
            verify(scene.body.linearVelocity.x > 0)
        }

        function test_moveCapsule() {
            const scene = createTemporaryObject(queryScene, root)
            const capsule = createTemporaryObject(capsuleFixture, scene) as Capsule
            const position = Qt.point(70, 40)
            const delta = Qt.point(50, 10)
            const fraction = scene.world.castMover(capsule, position, delta)
            fuzzyCompare(fraction, 0.5, 0.01)
            const result = scene.world.moveCapsule(capsule, position, delta)
            comparePoint(result.position, Qt.point(95, 50), 0.5)
            comparePoint(result.clippedDelta, Qt.point(0, 10), 0.1)
            compare(result.fixtures[0], scene.box)
            compare(scene.world.castMover(capsule, position, delta, {maskBits: 0}), 1)
        }

        function test_capsule() {
            const scene = createTemporaryObject(queryScene, root)
            const capsule = createTemporaryObject(capsuleFixture, scene) as Capsule
            scene.body.addFixture(capsule)
            verify(capsule.contains(Qt.point(100, 46)))
            verify(!capsule.contains(Qt.point(100, 44)))
            comparePoint(capsule.closestPoint(Qt.point(100, 90)), Qt.point(100, 85), 0.01)
            capsule.point2 = Qt.point(0, 50)
            verify(capsule.contains(Qt.point(100, 90)))
            scene.box.radius = 8
            verify(!scene.box.contains(Qt.point(101, 51)))
            verify(scene.box.contains(Qt.point(101, 60)))
        }

        function test_sensorOverlaps() {
            const scene = createTemporaryObject(queryScene, root)
            scene.box.sensor = true
            scene.item.x = 185
            scene.world.step()
            const visitors = scene.box.sensorOverlaps()
            compare(visitors.length, 1)
            compare(visitors[0].getBody(), scene.anchor)
            scene.item.x = 100
            scene.world.step()
            compare(scene.box.sensorOverlaps().length, 0)
        }

        function test_windWake() {
            const scene = createTemporaryObject(queryScene, root)
            scene.body.enabled = false
            scene.box.applyWind(Qt.point(10, 0), 1, 0)
            scene.body.enabled = true
            scene.body.awake = false
            scene.box.applyWind(Qt.point(10, 0), 1, 0, false)
            verify(!scene.body.awake)
            scene.box.applyWind(Qt.point(10, 0), 1, 0)
            verify(scene.body.awake)
            scene.world.step()
            verify(scene.body.linearVelocity.x > 0)
        }

        function test_motionLocks() {
            const scene = createTemporaryObject(queryScene, root)
            const body = scene.body
            body.fixedX = true
            body.applyLinearImpulseToCenter(Qt.point(1, 1))
            scene.world.step()
            fuzzyCompare(scene.item.x, 100, 0.01)
            verify(scene.item.y > 50)
            body.fixedX = false
            body.fixedY = true
            body.linearVelocity = Qt.point(0, 0)
            const y = scene.item.y
            scene.box.applyWind(Qt.point(10, 0), 1, 0)
            scene.world.step()
            verify(scene.item.x > 100)
            fuzzyCompare(scene.item.y, y, 0.01)
            verify(body.getBounds().width >= 20)
        }

        function test_targetTransform() {
            const scene = createTemporaryObject(queryScene, root)
            scene.body.bodyType = Body.Kinematic
            scene.body.setTargetTransform(Qt.point(115, 40), 0, scene.world.timeStep)
            scene.world.step()
            comparePoint(scene.body.toWorldPoint(Qt.point(0, 0)), Qt.point(115, 40), 0.01)
        }

        function test_positionPrecision() {
            const scene = createTemporaryObject(queryScene, root)
            const x = scene.world.doublePrecision ? 1000000000.25 : 1000.25
            scene.item.x = x
            scene.world.step()
            comparePoint(scene.body.getWorldCenter(), Qt.point(x + 10, 60), 0.001)
            verify(scene.box.contains(Qt.point(x + 1, 60)))
            verify(!scene.box.contains(Qt.point(x - 1, 60)))
            const hit = scene.world.rayCastClosest(Qt.point(x - 10, 60), Qt.point(x + 10, 60))
            comparePoint(hit.point, Qt.point(x, 60), 0.01)
        }

        function test_coordinates() {
            const scene = createTemporaryObject(queryScene, root)
            for (const scale of [32, 50]) {
                scene.world.pixelsPerMeter = scale
                scene.item.rotation = 90
                scene.world.step()
                const p = Qt.point(3, 5)
                const body = scene.body
                comparePoint(body.toWorldPoint(p), Qt.point(115, 53), 0.01)
                comparePoint(body.toLocalPoint(body.toWorldPoint(p)), p, 0.01)
                comparePoint(body.toLocalVector(body.toWorldVector(p)), p, 0.01)
            }
            scene.body.awake = false
            scene.item.x = 150
            scene.world.step()
            comparePoint(scene.body.getWorldCenter(), Qt.point(160, 60), 0.01)
        }

        function test_pairs_data() {
            return [{tag: "contact", sensor: false}, {tag: "sensor", sensor: true}]
        }

        function test_pairs(data) {
            const scene = createTemporaryObject(queryScene, root)
            let begin, end
            scene.box.beginContact.connect((other, contact) => { begin = contact })
            scene.box.endContact.connect((other, contact) => { end = contact })
            scene.box.sensor = data.sensor
            scene.box.collidesWith = Fixture.None
            scene.item.x = 185
            scene.world.step()
            compare(scene.begins, 0)
            scene.box.collidesWith = Fixture.All
            for (let i = 0; i < 3; ++i)
                scene.world.step()
            compare(scene.begins, 1)
            if (data.sensor)
                compare(begin.manifold(), null)
            else
                verify(begin.manifold() !== null)
            scene.item.x = 100
            scene.world.step()
            compare(scene.ends, 1)
            compare(begin.manifold(), null)
            compare(end.manifold(), null)
        }

        function test_manifold() {
            const scene = createTemporaryObject(queryScene, root)
            let moving, fixed
            scene.box.beginContact.connect((other, contact) => { moving = contact })
            scene.wall.beginContact.connect((other, contact) => { fixed = contact })
            scene.item.x = 200
            scene.item.y = 30
            scene.world.step()
            const a = moving.manifold()
            const b = fixed.manifold()
            comparePoint(a.normal, Qt.point(0, 1), 0.001)
            comparePoint(b.normal, Qt.point(0, -1), 0.001)
            compare(a.points.length, 2)
            compare(b.points.length, 2)
            for (let i = 0; i < 2; ++i) {
                const p = a.points[i]
                comparePoint(p.position, b.points[i].position, 0.001)
                comparePoint(p.anchor, b.points[i].otherAnchor, 0.001)
                fuzzyCompare(p.position.y, 50, 0.01)
                fuzzyCompare(p.separation, 0, 0.01)
                compare(p.persisted, false)
            }
            fuzzyCompare(Math.abs(a.points[0].position.x - a.points[1].position.x), 20, 0.01)
            scene.world.step()
            verify(moving.manifold().points[0].persisted)
            compare(a.points[0].persisted, false)
            scene.body.world = null
            compare(moving.manifold(), null)
            compare(fixed.manifold(), null)
        }

        function test_contactOutlivesWorld() {
            const scene = createTemporaryObject(queryScene, root)
            let saved
            scene.box.beginContact.connect((other, contact) => { saved = contact })
            scene.item.x = 185
            scene.world.step()
            verify(saved.manifold() !== null)
            scene.destroy()
            tryVerify(() => saved.manifold() === null)

            // A new world can reuse both the world slot and the contact ID.
            const next = createTemporaryObject(queryScene, root)
            next.item.x = 185
            next.world.step()
            compare(next.begins, 1)
            compare(saved.manifold(), null)
        }

        function test_contactOutlivesWorkerChange() {
            const scene = createTemporaryObject(queryScene, root)
            let latest
            scene.box.beginContact.connect((other, contact) => { latest = contact })
            scene.item.x = 185
            scene.world.step()
            const first = latest
            verify(first.manifold() !== null)
            scene.body.world = null
            scene.anchor.world = null
            scene.world.workerCount = 2
            scene.body.world = scene.world
            scene.anchor.world = scene.world
            scene.world.step()
            compare(scene.begins, 2)
            verify(latest.manifold() !== null)
            compare(first.manifold(), null)
        }

        function test_rayClipping() {
            const scene = createTemporaryObject(queryScene, root)
            scene.world.rayCast(scene.ray, Qt.point(0, 60), Qt.point(300, 60))
            compare(scene.hits, 1)
            verify(Math.abs(scene.hitPoint.x - 100) < 0.01 || Math.abs(scene.hitPoint.x - 200) < 0.01)
            comparePoint(scene.normal, Qt.point(-1, 0), 0.001)
        }

        function test_chainSensor_data() {
            return [{tag: "chain", loose: false}, {tag: "loose segments", loose: true}]
        }

        function test_chainSensor(data) {
            const scene = createTemporaryObject(queryScene, root)
            const chain = createTemporaryObject(chainSensor, scene) as Chain
            scene.anchor.addFixture(chain)
            scene.world.step()
            compare(scene.begins, 1)
            chain.collidesWith = Fixture.None
            scene.world.step()
            compare(scene.ends, 1)
            chain.loose = data.loose
            chain.sensor = false
            chain.collidesWith = Fixture.All
            scene.item.y = 25
            scene.body.linearVelocity = Qt.point(0, 3)
            for (let i = 0; i < 30; ++i)
                scene.world.step()
            verify(scene.item.y <= 40.1)
            compare(scene.begins, 2)
        }

        function test_rigidDistance() {
            const scene = createTemporaryObject(distanceScene, root)
            scene.joint.length = 30
            scene.joint.enableSpring = false
            for (let i = 0; i < 60; ++i)
                scene.world.step()
            fuzzyCompare(scene.box.y, 30, 0.1)
            scene.joint.enableSpring = true
            for (let i = 0; i < 60; ++i)
                scene.world.step()
            fuzzyCompare(scene.box.y, 40, 0.1)
        }

        function test_continuousRotation() {
            const scene = createTemporaryObject(queryScene, root)
            scene.body.angularVelocity = 180
            for (let i = 0; i < 240; ++i)
                scene.world.step()
            fuzzyCompare(scene.item.rotation, 720, 0.2)
            scene.body.fixedRotation = true
            scene.body.angularVelocity = 90
            scene.world.step()
            fuzzyCompare(scene.body.angularVelocity, 0, 0.01)
        }

        function test_invalidPolygon() {
            const scene = createTemporaryObject(queryScene, root)
            const polygon = createTemporaryObject(extraPolygon, scene) as Polygon
            const mass = scene.body.getMass()
            ignoreWarning("Polygon: cannot form a convex hull")
            scene.body.addFixture(polygon)
            compare(scene.body.getMass(), mass)
            polygon.vertices = [Qt.point(0, 0), Qt.point(10, 0), Qt.point(0, 10)]
            verify(scene.body.getMass() > mass)
        }

        function test_contactReentry() {
            const scene = createTemporaryObject(queryScene, root)
            let steps = 0
            scene.world.stepped.connect(() => steps++)
            scene.box.beginContact.connect(() => {
                scene.world.step()
                scene.body.world = null
            })
            scene.item.x = 185
            scene.world.step()
            compare(steps, 1)
            compare(scene.begins, 1)
            compare(scene.body.world, null)
            scene.body.world = scene.world
            scene.world.step()
            compare(steps, 2)
            compare(scene.begins, 2)
        }

        function test_hit() {
            const scene = createTemporaryObject(queryScene, root)
            let speed = 0
            let impact
            scene.box.hit.connect((other, point, normal, approachSpeed, contact) => {
                speed = approachSpeed
                impact = contact.manifold()
                comparePoint(normal, Qt.point(1, 0), 0.01)
                fuzzyCompare(point.x, 200, 1)
            })
            scene.body.linearVelocity = Qt.point(5, 0)
            for (let i = 0; i < 60; ++i)
                scene.world.step()
            fuzzyCompare(speed, 5, 0.1)
            comparePoint(impact.normal, Qt.point(1, 0), 0.01)
            verify(impact.points.some(p => p.totalNormalImpulse > 0))
        }

        function test_conveyor() {
            const component = Qt.createComponent("../examples/contacts/main.qml")
            const scene = createTemporaryObject(component, root)
            const box = scene.createBox(200, 475)
            box.world.running = false
            for (let i = 0; i < 90; ++i)
                box.world.step()
            verify(box.x > 260)
            verify(scene.beltPoints.length > 0)
            const point = scene.beltPoints[0]
            fuzzyCompare(point.position.y, 500, 1)
            comparePoint(point.normal, Qt.point(0, -1), 0.01)
            box.bodyEnabled = false
            box.world.step()
            compare(scene.beltPoints.length, 0)
        }

        function test_jointReattachment() {
            const scene = createTemporaryObject(distanceScene, root)
            const body = scene.joint.bodyB
            const world = extraWorld.createObject(scene) as World
            scene.joint.bodyA.world = null
            body.world = world
            scene.joint.bodyA.world = world
            for (let i = 0; i < 120; ++i)
                world.step()
            fuzzyCompare(scene.box.y, 40, 0.1)

            world.destroy()
            tryVerify(() => body.world === null)
            scene.joint.maxLength = 30
            scene.joint.bodyA.world = scene.world
            body.world = scene.world
            for (let i = 0; i < 120; ++i)
                scene.world.step()
            fuzzyCompare(scene.box.y, 30, 0.1)
        }

        function test_mover() {
            const scene = createTemporaryObject(queryScene, root)
            const joint = createTemporaryObject(moverJoint, scene, {
                bodyA: scene.anchor, bodyB: scene.body,
                linearVelocity: Qt.point(1, -2), maxVelocityForce: Qt.point(100, 0)
            }) as MoverJoint
            scene.world.step()
            comparePoint(scene.body.linearVelocity, Qt.point(1, 0), 0.001)
            joint.maxVelocityForce = Qt.point(0, 100)
            scene.world.step()
            comparePoint(scene.body.linearVelocity, Qt.point(1, -2), 0.001)
        }

        function test_filter() {
            const scene = createTemporaryObject(queryScene, root)
            const joint = createTemporaryObject(filterJoint, scene, {
                bodyA: scene.anchor, bodyB: scene.body
            }) as FilterJoint
            scene.item.x = 185
            scene.world.step()
            compare(scene.begins, 0)
            joint.collideConnected = true
            for (let i = 0; i < 3; ++i)
                scene.world.step()
            compare(scene.begins, 1)
        }

        function test_pogo() {
            const scene = createTemporaryObject(queryScene, root)
            const joint = createTemporaryObject(pogoJoint, scene, {
                bodyA: scene.anchor, bodyB: scene.body,
                localAnchorA: Qt.point(110, 100), localAnchorB: Qt.point(10, 10),
                restLength: 40, hertz: 5, dampingRatio: 1,
                maxCompressionForce: 100, maxTensionForce: 100
            }) as PogoJoint
            fuzzyCompare(joint.getCurrentLength(), 40, 0.01)
            joint.restLength = 60
            scene.world.step()
            verify(joint.getCurrentSpeed() > 0)
            verify(joint.getCurrentLength() > 40)
        }

        function test_jointThreshold() {
            const scene = createTemporaryObject(queryScene, root)
            const joint = createTemporaryObject(motorJoint, scene, {
                bodyA: scene.anchor, bodyB: scene.body,
                linearVelocity: Qt.point(1, 0), maxVelocityForce: 100
            }) as MotorJoint
            joint.forceThreshold = 0.1
            joint.thresholdExceeded.connect(() => { joint.bodyB = null })
            scene.world.step()
            compare(joint.bodyB, null)
        }

        function test_distanceMotor() {
            const scene = createTemporaryObject(distanceScene, root)
            scene.world.gravity = Qt.point(0, 0)
            scene.joint.maxMotorForce = 50
            scene.joint.motorSpeed = 30
            scene.joint.enableMotor = true
            for (let i = 0; i < 30; ++i)
                scene.world.step()
            fuzzyCompare(scene.joint.getCurrentLength(), 25, 0.1)
        }

        function test_springTargets() {
            const scene = createTemporaryObject(queryScene, root)
            const slider = createTemporaryObject(prismaticJoint, scene, {
                bodyA: scene.anchor, bodyB: scene.body, localAxisA: Qt.point(1, 0),
                localAnchorA: Qt.point(110, 60), localAnchorB: Qt.point(10, 10),
                enableSpring: true, hertz: 5, dampingRatio: 1
            }) as PrismaticJoint
            slider.targetTranslation = 20
            for (let i = 0; i < 60; ++i)
                scene.world.step()
            fuzzyCompare(slider.getJointTranslation(), 20, 0.1)
            slider.bodyB = null
            const hinge = createTemporaryObject(revoluteJoint, scene, {
                localAnchorA: Qt.point(130, 60), localAnchorB: Qt.point(10, 10),
                bodyA: scene.anchor, bodyB: scene.body,
                enableSpring: true, hertz: 5, dampingRatio: 1
            }) as RevoluteJoint
            hinge.targetAngle = -45
            for (let i = 0; i < 60; ++i)
                scene.world.step()
            fuzzyCompare(hinge.getJointAngle(), -45, 0.1)
        }

        function test_friction() {
            const scene = createTemporaryObject(queryScene, root)
            const joint = createTemporaryObject(motorJoint, scene, {
                bodyA: scene.anchor, bodyB: scene.body,
                localAnchorB: Qt.point(10, 10),
                maxVelocityForce: 1, maxVelocityTorque: 1
            })
            scene.body.linearVelocity = Qt.point(1, 0)
            scene.body.angularVelocity = 90
            for (let i = 0; i < 60; ++i)
                scene.world.step()
            fuzzyCompare(scene.body.linearVelocity.x, 0, 0.01)
            fuzzyCompare(scene.body.angularVelocity, 0, 0.01)
            verify(scene.item.x > 100 && scene.item.x < 130)
        }

        function test_velocityMotor() {
            const scene = createTemporaryObject(queryScene, root)
            const joint = createTemporaryObject(motorJoint, scene, {
                bodyA: scene.anchor, bodyB: scene.body,
                localAnchorB: Qt.point(10, 10),
                linearVelocity: Qt.point(1, -2), angularVelocity: 90
            }) as MotorJoint
            scene.world.step()
            comparePoint(scene.body.linearVelocity, Qt.point(0, 0), 0.001)
            compare(scene.body.angularVelocity, 0)
            joint.maxVelocityForce = 100
            joint.maxVelocityTorque = 100
            scene.world.step()
            comparePoint(scene.body.linearVelocity, Qt.point(1, -2), 0.001)
            fuzzyCompare(scene.body.angularVelocity, 90, 0.01)
            joint.linearVelocity = Qt.point(-1, 2)
            joint.angularVelocity = -30
            scene.world.step()
            scene.world.step()
            comparePoint(scene.body.linearVelocity, Qt.point(-1, 2), 0.001)
            fuzzyCompare(scene.body.angularVelocity, -30, 0.01)
        }

        function test_motor() {
            const scene = createTemporaryObject(queryScene, root)
            const joint = createTemporaryObject(motorJoint, scene, {
                bodyA: scene.anchor, bodyB: scene.body,
                linearHertz: 10, linearDampingRatio: 1, maxSpringForce: 100,
                angularHertz: 10, angularDampingRatio: 1, maxSpringTorque: 100
            })
            joint.localAnchorA = Qt.point(145, 75)
            joint.localAngleA = 90
            joint.localAngleB = 45
            for (let i = 0; i < 90; ++i)
                scene.world.step()
            comparePoint(scene.body.toWorldPoint(Qt.point(0, 0)), Qt.point(145, 75), 0.1)
            fuzzyCompare(scene.item.rotation, 45, 0.1)
        }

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

        function test_characterDebugDraw() {
            const scene = createTemporaryObject(queryScene, root)
            const draw = createTemporaryObject(debugScene, scene, {world: scene.world}) as DebugDraw
            const mover = createTemporaryObject(moverJoint, scene, {
                bodyA: scene.anchor, bodyB: scene.body
            }) as MoverJoint
            const pogo = createTemporaryObject(pogoJoint, scene, {
                bodyA: scene.anchor, bodyB: scene.body
            }) as PogoJoint
            scene.world.step()
            compare(mover.getReactionTorque(), 0)
            compare(pogo.getReactionTorque(), 0)
            verify(waitForRendering(draw))
            mover.bodyB = null
            pogo.bodyB = null
            scene.world.step()
            verify(waitForRendering(draw))
        }

        function test_debugReplay() {
            const scene = createTemporaryObject(edgeScene, root)
            const world = scene.draw.world
            world.startRecording()
            world.step()
            world.rayCastClosest(Qt.point(40, 0), Qt.point(40, 80))
            const replay = world.stopRecording()
            scene.draw.replay = replay
            scene.draw.flags = DebugDraw.Shape | DebugDraw.Queries
            verify(replay.step())
            verify(waitForRendering(scene))
            const image = grabImage(scene)
            const scale = scene.Screen.devicePixelRatio
            verify(image.green(Math.floor(20.5 * scale), Math.floor(40.5 * scale)) > 200)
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
            verify(scene.box.y < 40)
            for (let i = 0; i < 6; ++i)
                scene.world.step()
            fuzzyCompare(scene.box.y, 25, 0.1)
            scene.joint.minLength = 60
            scene.joint.maxLength = 60
            scene.world.step()
            verify(scene.box.y > 25)
            for (let i = 0; i < 6; ++i)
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
            scene.joint.hertz = 12
            scene.joint.dampingRatio = 0.5
            for (let i = 0; i < 120; ++i)
                scene.world.step()
            fuzzyCompare(scene.box.y, 40, 0.1)

            scene.joint.hertz = 0
            for (let i = 0; i < 120; ++i)
                scene.world.step()
            fuzzyCompare(scene.box.y, 80, 0.1)
        }

        function test_wheelLimits() {
            const scene = createTemporaryObject(wheelScene, root)
            scene.world.gravity = Qt.point(10, 0)
            scene.wheel.bodyB.angularVelocity = 0
            scene.wheel.localAnchorA = Qt.point(25, 25)
            scene.wheel.localAnchorB = Qt.point(25, 25)
            scene.wheel.enableSpring = false
            scene.wheel.lowerTranslation = -10
            scene.wheel.upperTranslation = 20
            scene.wheel.enableLimit = true
            for (let i = 0; i < 60; ++i)
                scene.world.step()
            fuzzyCompare(scene.wheel.getJointTranslation(), 20, 0.1)
        }

        function test_wheel() {
            const scene = createTemporaryObject(wheelScene, root)
            fuzzyCompare(scene.wheel.getJointSpeed(), -Math.PI / 2, 0.001)
            compare(scene.wheel.hertz, 1)
            compare(scene.wheel.dampingRatio, 0.5)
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
