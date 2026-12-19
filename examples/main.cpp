#include <QApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QQmlApplicationEngine engine;
    engine.addImportPath(QCoreApplication::applicationDirPath() + "/plugins");
    engine.loadFromModule("Box2DExamples", "Main");
    if (engine.rootObjects().isEmpty())
        return 1;

    return app.exec();
}
