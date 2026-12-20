import QtQuick
import QtQuick.Controls.Basic

Column {
    id: field
    required property string label
    property string unit
    property int decimals: 0
    property alias from: slider.from
    property alias to: slider.to
    property alias value: slider.value
    property alias stepSize: slider.stepSize
    signal moved(real value)
    width: parent.width
    opacity: enabled ? 1 : 0.5

    Item {
        width: field.width
        height: 22
        Text {
            text: field.label
            font.pixelSize: 14
            color: "#183650"
        }
        Text {
            anchors.right: parent.right
            text: slider.value.toFixed(field.decimals) + field.unit
            font.pixelSize: 14
            font.weight: Font.DemiBold
            color: "#14756b"
        }
    }

    Slider {
        id: slider
        Accessible.name: field.label
        width: field.width
        height: 28
        stepSize: 1
        snapMode: Slider.SnapAlways
        palette.highlight: "#14756b"
        onMoved: field.moved(value)
    }
}
