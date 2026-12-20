import QtQuick
import QtQuick.Controls.Basic

Button {
    id: control
    focusPolicy: Qt.NoFocus
    implicitWidth: Math.max(70, implicitContentWidth + 26)
    implicitHeight: 34
    hoverEnabled: true

    contentItem: Text {
        text: control.text
        font.pixelSize: 14
        font.weight: Font.Medium
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        color: control.checked || control.down ? "white" : "#163950"
    }
    background: Rectangle {
        radius: 6
        color: control.down ? "#105b57" : control.checked ? "#14756b"
                             : control.hovered ? "#dcedef" : "#eef3f6"
        border.color: control.checked || control.down ? "transparent" : "#d7e1e7"
    }
    opacity: enabled ? 1 : 0.45
}
