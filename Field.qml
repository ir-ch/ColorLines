import QtQuick
import QtQuick.Controls

import QtQuick.Effects

import BoardGame 1.0

TableView {
    id: field

    property int score: fieldClass.score

    property var startCell: undefined
    property var targetCell: undefined
    property var way: []

    PlayingField {
        id: fieldClass
        /*Component.onCompleted: {
            fillRandomCells()
        }*/
    }

    model: fieldClass

    Rectangle {
        id: movedBall

        radius: 100
        z: 2

        Rectangle {
            anchors.fill: parent
            radius: movedBall.radius
            gradient: Gradient {
                orientation: Gradient.Horizontal
                GradientStop { position: 0.0; color: Qt.rgba(1, 1, 1, 0.0) }
                GradientStop { position: 0.6; color: Qt.rgba(1, 1, 1, 0.4) }
                GradientStop { position: 1.0; color: Qt.rgba(1, 1, 1, 0.0) }
            }
            rotation: 20
        }
    }

    ParallelAnimation {
        id: ballAnimation

        onRunningChanged: {
            if (running) {
                movedBall.visible = true
            } else if (stopped) {
                movedBall.visible = false
                fieldClass.insertBall(targetCell.row, targetCell.column, movedBall.color)
                targetCell = undefined
            }
        }

        XAnimator {
            id: an1
            target: movedBall
            duration: 300
        }
        YAnimator {
            id: an2
            target: movedBall
            duration: 300
        }
    }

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
                if (ballAnimation.running === true)
                {
                    return
                }

                if (!fieldClass.isEmptyCell(row, column)) {
                    startCell = {row, column}
                } else if (startCell !== undefined) {
                    way = fieldClass.findWay(startCell.row, startCell.column, row, column)
                    if (way.length > 0)
                    {
                        targetCell = {row, column}
                        let colorForNewBall = fieldClass.removeBall(startCell.row, startCell.column)
                        ballAnimation.animations[0].from = startCell.column*cell.width + (cell.width - ball.width)/2
                        ballAnimation.animations[0].to = column*cell.width + (cell.width - ball.width)/2
                        ballAnimation.animations[1].from = startCell.row*cell.height + (cell.height - ball.height)/2
                        ballAnimation.animations[1].to = row*cell.height + (cell.height - ball.height)/2
                        movedBall.width = ball.width
                        movedBall.height = ball.height
                        movedBall.color = colorForNewBall
                        movedBall.x = startCell.column*cell.width + (cell.width - ball.width)/2
                        movedBall.y = startCell.row*cell.height + (cell.height - ball.height)/2
                        ballAnimation.start()
                    }
                    startCell = undefined
                }
            }

            Rectangle {
                id: ball
                color: fieldClass.getColor(row, column)
                width: cell.width - 10
                height: cell.height - 10
                radius: 100
                anchors.centerIn: parent
                border.color: "transparent"
                visible: !fieldClass.isEmptyCell(row, column)

                Rectangle {
                    id: shine
                    anchors.fill: parent
                    radius: ball.radius
                    gradient: Gradient {
                        orientation: Gradient.Horizontal
                        GradientStop { position: 0.0; color: Qt.rgba(1, 1, 1, 0.0) }
                        GradientStop { position: 0.6; color: Qt.rgba(1, 1, 1, 0.4) }
                        GradientStop { position: 1.0; color: Qt.rgba(1, 1, 1, 0.0) }
                    }
                    rotation: 20
                }

                MouseArea {
                    id: ballArea
                    anchors.fill: parent
                    hoverEnabled: true
                    acceptedButtons: Qt.LeftButton
                    propagateComposedEvents: true
                }

                Connections {
                    target: field.model
                    function onDataChanged() {
                        ball.visible = !fieldClass.isEmptyCell(row, column)
                        ball.color = fieldClass.getColor(row, column)
                    }
                }
            }
        }
    }

    Component.onCompleted: {
        fieldClass.fillRandomCells()
    }
}
