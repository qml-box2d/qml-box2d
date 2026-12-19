#include <QApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QQmlApplicationEngine engine;
    engine.addImportPath(QCoreApplication::applicationDirPath() + "/plugins");
    engine.load(QUrl("qrc:/ui.qml"));
    if (engine.rootObjects().isEmpty())
        return 1;

    return app.exec();
}
