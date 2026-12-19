import QtQuick
import QtTest

Item {
    id: root
    width: 800
    height: 600

    TestCase {
        name: "Examples"
        when: windowShown

        function loadScene(path) {
            const component = Qt.createComponent("../examples/" + path + ".qml")
            compare(component.status, Component.Ready, component.errorString())
            const scene = createTemporaryObject(component, root)
            verify(scene !== null)
            scene.debugView.world.running = false
            return scene
        }

        function advance(scene, count) {
            for (let i = 0; i < count; ++i)
                scene.debugView.world.step()
        }

        function test_controller_data() {
            return [{tag: "dynamic", scene: "character"}, {tag: "kinematic", scene: "kinematic"}]
        }

        function test_controller(data) {
            const scene = loadScene(data.scene + "/main")
            advance(scene, 90)
            verify(scene.grounded)
            const ground = scene.characterY
            scene.jump()
            advance(scene, 24)
            verify(!scene.grounded)
            verify(scene.characterY < ground - 50)
            advance(scene, 85)
            verify(scene.grounded)
            scene.rightHeld = true
            advance(scene, 100)
            scene.rightHeld = false
            verify(scene.characterX > 355, String(scene.characterX))
            verify(scene.characterY < ground - 65, String(scene.characterY))
            advance(scene, 10)
            verify(scene.grounded)
            scene.jump()
            scene.rightHeld = true
            advance(scene, 48)
            scene.rightHeld = false
            advance(scene, 42)
            verify(scene.grounded, "land on the middle platform " + scene.characterX + " " + scene.characterY)
            scene.jump()
            scene.rightHeld = true
            advance(scene, 90)
            verify(scene.atFlag, "land at the flag " + scene.characterX + " " + scene.characterY)
        }

        function test_winch() {
            const scene = loadScene("distance/distance")
            advance(scene, 2)
            const start = scene.cableLength
            scene.direction = -1
            advance(scene, 60)
            verify(scene.cableLength < start - 60)
            scene.direction = 1
            advance(scene, 60)
            fuzzyCompare(scene.cableLength, start, 8)
        }

        function test_breakableWelds() {
            const scene = loadScene("weld/main")
            advance(scene, 30)
            compare(scene.broken, 0)
            scene.breakable = true
            advance(scene, 90)
            verify(scene.broken > 0)
        }

        function test_filtering() {
            const scene = loadScene("filtering/filtering")
            scene.center = Qt.point(400, 490)
            advance(scene, 150)
            const all = scene.hits.length
            verify(all > 0)
            scene.highOnly = true
            advance(scene, 1)
            verify(scene.hits.length < all)
            for (const fixture of scene.hits)
                compare(fixture.categoryBits, scene.highBit)
        }
    }
}
