import QtQuick
import Box2D 3.0

Rectangle {
    id: course
    width: 800
    height: 600
    focus: true
    color: "#e5f3f5"

    property alias world: physicsWorld
    property alias debugView: debugDraw
    property bool dynamic: false
    property bool grounded: false
    property bool leftHeld: false
    property bool rightHeld: false
    property real characterX: 0
    property real characterY: 0
    readonly property real walkSpeed: ((rightHeld || right.pressed) - (leftHeld || left.pressed)) * speed.value
    readonly property real jumpSpeed: jumpStrength.value
    readonly property real springHertz: frequency.value
    readonly property bool atFlag: characterX >= 715 && characterY < 370
    signal jump()

    Keys.onPressed: event => {
        switch (event.key) {
        case Qt.Key_Left: leftHeld = true; break
        case Qt.Key_Right: rightHeld = true; break
        case Qt.Key_Space:
        case Qt.Key_Up: if (!event.isAutoRepeat) jump(); break
        default: return
        }
        event.accepted = true
    }
    Keys.onReleased: event => {
        if (event.isAutoRepeat)
            return
        if (event.key === Qt.Key_Left)
            leftHeld = false
        if (event.key === Qt.Key_Right)
            rightHeld = false
    }
    onActiveFocusChanged: {
        if (!activeFocus)
            leftHeld = rightHeld = false
    }

    property Item controls: DemoPanel {
        description: "Reach the flag. Hold the arrow keys to walk and press Space to jump. The buttons work with touch, too."
        Row {
            spacing: 6
            DemoButton { id: left; width: 98; text: "Left" }
            DemoButton { id: right; width: 98; text: "Right" }
        }
        DemoButton { width: parent.width; text: "Jump"; enabled: course.grounded; onPressed: course.jump() }
        ParameterSlider { id: speed; label: "Walk speed"; from: 2; to: 10; value: 6; unit: " m/s" }
        ParameterSlider { id: jumpStrength; label: "Jump speed"; from: 5; to: 12; value: 9; unit: " m/s" }
        ParameterSlider { id: frequency; label: "Pogo spring"; from: 2; to: 12; value: 6; unit: " Hz"; visible: course.dynamic }
        Text {
            text: course.atFlag ? "Flag reached!" : course.grounded ? "Grounded" : "In the air"
            font.bold: true
            color: "#14756b"
        }
    }

    World { id: physicsWorld; gravity: Qt.point(0, 14) }

    Text {
        x: 34; y: 34
        color: "#214358"
        font.pixelSize: 20
        font.bold: true
        text: course.dynamic ? "MoverJoint + PogoJoint" : "Capsule sweep"
    }
    Text {
        x: 34; y: 66
        color: "#406078"
        font.pixelSize: 15
        text: course.dynamic ? "The spring follows the ground under the capsule."
                             : "The capsule slides along surfaces without a body."
    }

    Rectangle { x: 608; y: 114; width: 96; height: 96; radius: 48; color: "#ffcf74" }
    Rectangle { y: 512; width: parent.width; height: 88; color: "#82cbd1" }

    Body {
        world: physicsWorld
        Box { x: -40; y: -200; width: 40; height: 800 }
        Box { x: 800; y: -200; width: 40; height: 800 }
        Polygon {
            vertices: [Qt.point(185, 500), Qt.point(353, 416), Qt.point(353, 500)]
        }
    }
    Canvas {
        x: 185; y: 416; width: 168; height: 84
        onPaint: {
            const ctx = getContext("2d")
            ctx.beginPath()
            ctx.moveTo(0, height)
            ctx.lineTo(width, 0)
            ctx.lineTo(width, height)
            ctx.closePath()
            ctx.fillStyle = "#29475e"
            ctx.fill()
        }
    }

    component Platform: RectangleBoxBody {
        world: physicsWorld
        color: "#29475e"
        Rectangle { width: parent.width; height: 5; color: "#3eb49b" }
    }
    Platform { y: 500; width: 353; height: 100 }
    Platform { x: 353; y: 416; width: 92; height: 184 }
    Platform {
        id: ferry
        x: 496; y: 393
        width: 100; height: 18
        bodyType: Body.Kinematic
        color: "#df7646"
        linearVelocity: Qt.point(course.dynamic ? 1.5 : 0, 0)
        onXChanged: {
            if (x > 545)
                linearVelocity = Qt.point(-1.5, 0)
            else if (x < 455)
                linearVelocity = Qt.point(1.5, 0)
        }
    }
    Platform { x: 655; y: 360; width: 145; height: 240 }
    Rectangle { x: 742; y: 276; width: 4; height: 84; color: "#29475e" }
    Rectangle { x: 746; y: 276; width: 36; height: 23; color: course.atFlag ? "#14756b" : "#f17744" }

    Rectangle {
        x: course.characterX - 14
        y: course.characterY - 30
        width: 28; height: 60; radius: 14
        color: course.dynamic ? "#14756b" : "#6450aa"
        Rectangle {
            x: 4; y: 8; width: 20; height: 14; radius: 7
            color: "white"
            Rectangle {
                x: course.walkSpeed < 0 ? 3 : 10
                y: 3; width: 8; height: 8; radius: 4; color: "#163950"
            }
        }
        Rectangle { x: 6; y: 39; width: 16; height: 3; radius: 1; color: "#bdf7df" }
    }
    DebugDraw { id: debugDraw; world: physicsWorld; visible: false; opacity: 0.65; z: 5 }
}
