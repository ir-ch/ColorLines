#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include <PlayingField.h>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    qmlRegisterType<PlayingField>("ColorLines", 1, 0, "PlayingField");
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("ColorLines", "Main");

    return app.exec();
}
