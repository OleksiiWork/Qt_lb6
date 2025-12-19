#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "fileio.h"
#include "taskmanager.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // Реєстрація типів C++ у QML
    qmlRegisterType<FileIO>("Lab6", 1, 0, "FileIO");
    qmlRegisterType<TaskManager>("Lab6", 1, 0, "TaskManager");

    QQmlApplicationEngine engine;

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule("TaskManagerApp", "Main");

    return app.exec();
}
