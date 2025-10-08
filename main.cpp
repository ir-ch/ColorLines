#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include <PlayingField.h>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    qmlRegisterType<PlayingField>("BoardGame", 1, 0, "PlayingField");
    /*PlayingField* aPlayingField = new PlayingField();
    aPlayingField->fillRandomCells();
    engine.rootContext()->setContextProperty("PlayingField", aPlayingField);*/
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("ColorLines", "Main");

    return app.exec();
}
