import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts 1.2

Window {
    id: app

    minimumHeight: 550
    minimumWidth: 500
    visible: true
    title: qsTr("COLOR LINES")

    Rectangle {
        id: header
        height: 50
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        color: "#FFAA40"

        RowLayout {
            id: title
            anchors.fill: header

            Label {
                id: score_title
                text: qsTr("Score")
                font.family: "Helvetica"
                font.pointSize: 20
                font.bold: true
                color: "#000"
                Layout.alignment: Qt.AlignVCenter
                Layout.leftMargin: 20
                background: Rectangle {
                    anchors.fill: score_title
                    color: "#FFAA40"
                }
            }
            TextField {
                id: score
                text: field.score
                font.pointSize: 11
                readOnly: true
                Layout.alignment: Qt.AlignHCenter
            }
            Button {
                background: Rectangle {
                    implicitWidth: 100
                    implicitHeight: 25
                    opacity: enabled ? 1 : 0.3
                    border.color: "#606060"
                    border.width: 1
                    radius: 2
                    color: "#CDCDCD"
                }

                text: "New game"
                font.pointSize: 10
                font.family: "Helvetica"
                Layout.alignment: Qt.AlignHCenter
                Layout.rightMargin: 20

                MouseArea {
                    id: mouseArea
                    anchors.fill: parent
                    hoverEnabled: true

                    onClicked: {

                    }
                }
            }
        }
    }

    Field {
        id: field
        anchors {
            top: header.bottom
            bottom: parent.bottom
            left: parent.left
            right: parent.right
        }
    }
}
