import QtQuick
import QtQuick.Controls

Rectangle {
    id: card
    width: 360
    height: 50
    color: "#f0f0f0"
    radius: 5
    border.color: "#ccc"

    // Властивості, які ми будемо задавати при створенні
    property string taskTitle: ""
    property int index: -1

    // Сигнал, який ми надсилаємо нагору, коли треба видалити цю картку
    signal deleteRequested(int idx)

    Row {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 10

        Text {
            text: card.taskTitle
            font.pixelSize: 16
            width: parent.width - 50 // Залишаємо місце для кнопки
            elide: Text.ElideRight
            anchors.verticalCenter: parent.verticalCenter
        }

        Button {
            text: "X"
            width: 30
            height: 30
            anchors.verticalCenter: parent.verticalCenter
            background: Rectangle {
                color: parent.down ? "#ffcccc" : "white"
                border.color: "red"
                radius: 4
            }
            onClicked: {
                // Викликаємо сигнал видалення
                card.deleteRequested(card.index)
            }
        }
    }
}
