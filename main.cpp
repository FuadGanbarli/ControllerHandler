#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "controllerhandler.h"
int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    qmlRegisterType<controllerhandler>("ControllerHandler", 1,0,"ControllerHandler");

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("ControllerHandler", "Main");

    return QGuiApplication::exec();
}
