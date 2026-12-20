import QtQuick
import QtTest

Item {
    width: 800
    height: 600

    Loader {
        id: loader
        anchors.fill: parent
    }

    TestCase {
        name: "Scenes"
        when: windowShown

        function test_switchDemolition() {
            for (let i = 0; i < 10; ++i) {
                loader.source = "../examples/demolition/demolition.qml"
                compare(loader.status, Loader.Ready)
                const draw = findChild(loader.item, "debugDraw")
                verify(draw !== null)
                mouseClick(loader.item, 300, 100)
                verify(draw.visible)
                if (i % 2 === 0)
                    verify(waitForRendering(loader.item))

                loader.source = "../examples/boxes/boxes.qml"
                compare(loader.status, Loader.Ready)
                verify(waitForRendering(loader.item))
            }
            loader.source = ""
        }
    }
}
