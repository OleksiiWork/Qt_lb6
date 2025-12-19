import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs
import Lab6 1.0

ApplicationWindow {
    id: window
    visible: true
    width: 500
    height: 700
    title: "Менеджер завдань (Lab 6)"

    minimumWidth: 400
    minimumHeight: 500

    //ШАБЛОН КАРТКИ
    property var cardComponent;
    TaskManager {
        id: taskManager
        onTasksUpdated: rebuildList()
    }
    FileIO {
        id: fileIO
        source: "tasks.json"
        onErrorOccurred: (msg) => console.log("FileIO Error:", msg)
    }
    MessageDialog {
        id: confirmLoadDialog
        title: "Увага!"
        text: "Не збережений список буде видалено. Продовжити?"
        buttons: MessageDialog.Yes | MessageDialog.No

        onButtonClicked: function(button, role) {
            if (button === MessageDialog.Yes) {
                if (fileIO.read()) {
                    taskManager.loadFromJson(fileIO.text)
                }
            }
        }
    }
    Item {
        width: Math.min(window.width * 0.9, 600)
        height: window.height * 0.9
        anchors.centerIn: parent

        ColumnLayout {
            anchors.fill: parent
            spacing: 15

            Text {
                text: "Мої завдання"
                font.pixelSize: 24
                font.bold: true
                color: "#333"
                Layout.alignment: Qt.AlignHCenter
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignHCenter
                spacing: 10

                Button {
                    text: "Зберегти"
                    Layout.fillWidth: true
                    onClicked: {
                        fileIO.text = taskManager.tasksToJson()
                        if(fileIO.write()) console.log("Збережено!")
                    }
                }

                Button {
                    text: "Завантажити"
                    Layout.fillWidth: true
                    onClicked: confirmLoadDialog.open()
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10

                TextField {
                    id: inputField
                    Layout.fillWidth: true
                    placeholderText: "Введіть нове завдання..."
                    onAccepted: btnAdd.clicked()
                }

                Button {
                    id: btnAdd
                    text: "Додати"
                    highlighted: true
                    onClicked: {
                        if (inputField.text.trim() !== "") {
                            taskManager.addTask(inputField.text)
                            inputField.text = ""
                        }
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                height: 1
                color: "#ccc"
            }

            ScrollView {
                id: scrollView
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true

                Column {
                    id: container
                    width: scrollView.availableWidth
                    spacing: 8
                }
            }
        }
    }

    //ФУНКЦІЯ ПЕРЕБУДОВИ
    function rebuildList() {
        // Очищення старих карток
        for(var i = container.children.length - 1; i >= 0; i--) {
            container.children[i].destroy()
        }
        var tasks = taskManager.getTasks()
        // Перевіряємо, чи компонент готовий
        if (cardComponent && cardComponent.status === Component.Ready) {
            for (var j = 0; j < tasks.length; j++) {
                // Створюємо картку з готового шаблону
                var obj = cardComponent.createObject(container, {
                    "taskTitle": tasks[j],
                    "index": j,
                    "width": container.width
                })

                if (obj === null) {
                    console.log("Помилка створення об'єкта!")
                    continue;
                }

                obj.deleteRequested.connect(function(idx) {
                    taskManager.removeTask(idx)
                })
            }
        } else {
            console.log("Помилка: Компонент картки не завантажено!")
        }
    }

    //АВАНТАЖЕННЯ
    Component.onCompleted: {
        // КРОК 1: Створюємо шаблон картки ОДИН РАЗ
        cardComponent = Qt.createComponent("ItemCard.qml");

        if (cardComponent.status !== Component.Ready) {
            console.log("Помилка шаблону:", cardComponent.errorString());
        }
        if(fileIO.read()) {
            taskManager.loadFromJson(fileIO.text)
        }
    }
}
