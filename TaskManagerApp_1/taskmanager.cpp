#include "taskmanager.h"
#include <utility>

TaskManager::TaskManager(QObject *parent) : QObject(parent) {}

void TaskManager::addTask(const QString &task) {
    if (!task.isEmpty()) {
        m_tasks.append(task);
        emit tasksUpdated();
    }
}

void TaskManager::removeTask(int index) {
    if (index >= 0 && index < m_tasks.size()) {
        m_tasks.removeAt(index);
        emit tasksUpdated();
    }
}

QStringList TaskManager::getTasks() {
    return m_tasks;
}

QString TaskManager::tasksToJson() {
    QJsonArray array;
    for (const QString &t : std::as_const(m_tasks)) {
        QJsonObject obj;
        obj["title"] = t;
        array.append(obj);
    }

    QJsonDocument doc(array);
    return QString(doc.toJson(QJsonDocument::Compact));
}

void TaskManager::loadFromJson(const QString &jsonStr) {
    m_tasks.clear();
    QJsonDocument doc = QJsonDocument::fromJson(jsonStr.toUtf8());

    if (doc.isArray()) {
        QJsonArray array = doc.array();

        for (const QJsonValue &val : std::as_const(array)) {
            if (val.isObject()) {
                m_tasks.append(val.toObject().value("title").toString());
            }
        }
    }

    emit tasksUpdated();
}
