import QtQuick
import QtTest
import Box2D 2.0

Item {
    id: root

    Component {
        id: scene
        Item {
            id: field
            property alias world: physicsWorld
            property alias body: moving
            property bool observedAwake: moving.awake
            property bool observedEnabled: moving.enabled
            property int awakeChanges: 0
            property int enabledChanges: 0
            property bool detachOnSleep: false

            World { id: physicsWorld; running: false; gravity: Qt.point(0, 0) }
            Body {
                id: moving
                world: physicsWorld
                bodyType: Body.Dynamic
                Box { width: 10; height: 10; density: 1 }

                onEnabledChanged: field.enabledChanges++
                onAwakeChanged: {
                    field.awakeChanges++
                    if (field.detachOnSleep && !awake)
                        world = null
                }
            }
        }
    }

    TestCase {
        name: "BodyState"
        when: windowShown

        function test_explicitChanges() {
            const field = createTemporaryObject(scene, root)
            const body = field.body
            verify(field.observedEnabled)
            verify(field.observedAwake)
            body.awake = false
            body.awake = false
            compare(field.observedAwake, false)
            compare(field.awakeChanges, 1)
            body.enabled = false
            body.enabled = false
            compare(field.observedEnabled, false)
            compare(field.enabledChanges, 1)
            body.enabled = true
            body.awake = true
            field.world.step()
            verify(field.observedAwake)
            verify(field.observedEnabled)
            compare(field.awakeChanges, 2)
            compare(field.enabledChanges, 2)
        }

        function test_sleepAndWake() {
            const field = createTemporaryObject(scene, root)
            field.body.target = null
            for (let i = 0; i < 120; ++i)
                field.world.step()
            compare(field.observedAwake, false)
            compare(field.awakeChanges, 1)
            field.body.applyLinearImpulse(Qt.point(0.1, 0), field.body.getWorldCenter())
            verify(field.observedAwake)
            field.world.step()
            compare(field.awakeChanges, 2)
        }

        function test_detachOnSleep() {
            const field = createTemporaryObject(scene, root)
            field.detachOnSleep = true
            for (let i = 0; i < 120; ++i)
                field.world.step()
            compare(field.body.world, null)
            compare(field.observedAwake, field.body.awake)
        }
    }
}
