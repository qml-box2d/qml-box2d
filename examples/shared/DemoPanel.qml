import QtQuick

Column {
    id: panel

    property string description
    width: 202
    spacing: 14

    Text {
        width: panel.width
        text: panel.description
        visible: text.length > 0
        color: "#496377"
        font.pixelSize: 14
        lineHeight: 1.2
        wrapMode: Text.WordWrap
    }
}
