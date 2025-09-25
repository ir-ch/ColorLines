import QtQuick
import QtQuick.Controls

TableView {
    id: field

    property int score: PlayingField.score

    model: PlayingField

    delegate: Rectangle {
        id: cell
        implicitWidth: field.width / 9
        implicitHeight: field.height / 9
        border.width: 0.5
        border.color: "#FFAA40"
        color: "#7B72D8"
        MouseArea {
            id: cellArea
            anchors.fill: parent
            hoverEnabled: true
            acceptedButtons: Qt.LeftButton

            onClicked: {
            }

            Rectangle {
                id: ball
                color: PlayingField.getColor(row, column)
                width: cell.width - 10
                height: cell.height - 10
                radius: 100
                anchors.centerIn: parent
                border.color: "transparent"
                visible: !PlayingField.isEmptyCell(row, column)

                MouseArea {
                    id: ballArea
                    anchors.fill: parent
                    hoverEnabled: true
                    acceptedButtons: Qt.LeftButton
                    propagateComposedEvents: true
                }
            }
        }
    }
}
