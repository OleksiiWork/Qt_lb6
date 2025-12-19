#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <QObject>
#include <QStringList>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

class TaskManager : public QObject
{
    Q_OBJECT
public:
    explicit TaskManager(QObject *parent = nullptr);

    // Додати завдання
    Q_INVOKABLE void addTask(const QString &task);

    // Видалити завдання за індексом
    Q_INVOKABLE void removeTask(int index);

    // Отримати список завдань (для побудови UI)
    Q_INVOKABLE QStringList getTasks();

    // Конвертація поточного списку в JSON-рядок (для FileIO)
    Q_INVOKABLE QString tasksToJson();

    // Завантаження списку з JSON-рядка (від FileIO)
    Q_INVOKABLE void loadFromJson(const QString &jsonStr);

signals:
    void tasksUpdated(); // Сигнал, щоб QML знав, що треба перемалювати список

private:
    QStringList m_tasks;
};

#endif // TASKMANAGER_H
