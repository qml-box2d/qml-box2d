import QtQuick
import Box2D 3.0
import "../shared"

Rectangle {
    id: screen
    width: 800
    height: 600
    color: "#173347"
    property alias debugView: debugDraw
    property alias world: physicsWorld
    property Replay recordingReplay
    property Replay saved
    property Replay playback
    property int recorded: 0
    property bool playing: true

    function record() {
        playback = null
        recorded = 0
        physicsWorld.startRecording()
        playing = true
    }

    function finish() {
        playing = false
        recordingReplay = physicsWorld.stopRecording()
        playback = recordingReplay
    }

    function capture() {
        playing = false
        saved = physicsWorld.snapshot()
        playback = saved
    }

    function advance() {
        if (playback) {
            if (!playback.step() || (!playback.snapshot && playback.frame === playback.frameCount))
                playing = false
        } else {
            physicsWorld.step()
            if (physicsWorld.recording && ++recorded >= 300)
                finish()
        }
    }

    Component.onCompleted: record()
    Timer { interval: 16; repeat: true; running: screen.playing; onTriggered: screen.advance() }
    World { id: physicsWorld; running: false }

    property Item controls: DemoPanel {
        description: "Recording starts automatically. Tap the live scene to scatter blocks. Stop to scrub through the physics replay."
        DemoButton {
            width: parent.width
            text: physicsWorld.recording ? "Stop recording" : "Record live world"
            enabled: !physicsWorld.recording || screen.recorded > 0
            onClicked: physicsWorld.recording ? screen.finish() : screen.record()
        }
        Row {
            spacing: 6
            DemoButton {
                width: 98
                text: screen.playing ? "Pause" : "Play"
                onClicked: {
                    if (screen.playback && !screen.playback.snapshot && screen.playback.frame === screen.playback.frameCount)
                        screen.playback.restart()
                    screen.playing = !screen.playing
                }
            }
            DemoButton {
                width: 98
                text: "Step"
                enabled: !screen.playing && (!screen.playback || screen.playback.snapshot || screen.playback.frame < screen.playback.frameCount)
                onClicked: screen.advance()
            }
        }
        ParameterSlider {
            label: "Frame"
            visible: !!screen.playback && !screen.playback.snapshot
            to: screen.recordingReplay ? screen.recordingReplay.frameCount : 1
            value: screen.recordingReplay ? screen.recordingReplay.frame : 0
            onMoved: value => {
                screen.playing = false
                screen.recordingReplay.seekFrame(value)
            }
        }
        DemoButton {
            width: parent.width
            text: "Rewind"
            enabled: !!screen.playback
            onClicked: {
                screen.playing = false
                screen.playback.restart()
            }
        }
        DemoButton {
            width: parent.width
            text: "Snapshot live world"
            enabled: !physicsWorld.recording && !screen.playback
            onClicked: screen.capture()
        }
        Text {
            width: parent.width
            wrapMode: Text.WordWrap
            font.pixelSize: 14
            color: "#496377"
            text: "Play a snapshot to advance a separate world. The live scene stays where you left it."
        }
        Repeater {
            model: ["Live", "Recording", "Snapshot"]
            DemoButton {
                required property int index
                required property string modelData
                readonly property Replay view: index === 1 ? screen.recordingReplay : index === 2 ? screen.saved : null
                text: modelData
                width: parent.width
                checked: enabled && screen.playback === view
                enabled: !physicsWorld.recording && (index === 0 || !!view)
                onClicked: {
                    screen.playing = false
                    screen.playback = view
                }
            }
        }
    }

    Item {
        anchors.fill: parent
        visible: !screen.playback
        RectangleBoxBody {
            world: physicsWorld
            width: screen.width; height: 36
            y: 564
            color: "#6bbcae"
        }
        ScreenBoundaries {}
        Repeater {
            model: 36
            delegate: RectangleBoxBody {
                required property int index
                world: physicsWorld
                x: 245 + (index % 6) * 52
                y: 140 + Math.floor(index / 6) * 52
                width: 48; height: 48
                bodyType: Body.Dynamic
                density: 1
                color: ["#6cd4bd", "#7bbfe2", "#fcad61"][index % 3]
                radius: 4
                fixture.radius: radius
            }
        }
        TapHandler {
            onTapped: point => physicsWorld.explode(point.position, 130, 9, 60)
        }
    }

    DebugDraw {
        world: physicsWorld
        replay: screen.playback
        visible: !!screen.playback
        flags: DebugDraw.Shape
    }
    DebugDraw {
        id: debugDraw
        world: physicsWorld
        replay: screen.playback
        flags: DebugDraw.AABB | DebugDraw.Pair | DebugDraw.ContactNormals
        visible: false
    }
    Text {
        x: 24; y: 24
        font.pixelSize: 19
        font.bold: true
        color: "white"
        text: physicsWorld.recording ? "Recording   " + screen.recorded + " / 300"
              : !screen.playback ? "Live world"
              : (screen.playback.snapshot ? "Snapshot" : "Replay") + "   " + screen.playback.frame
    }
}
