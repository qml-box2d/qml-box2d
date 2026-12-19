import qbs
import "../box2d.qbs" as Box2D

Project {
    name: "Example";

    Box2D { }

    Application {
        files: ["main.cpp", "example.qrc"]
        name: "Example";

        Depends { name: "cpp"; }
        Depends { name: "Qt"; versionAtLeast: "6.5"; submodules: ["core", "qml", "quick", "widgets"]; }
        Depends { name: "box2d_lib"; cpp.link: false }

        Group {
            files: ["qmldir", "Main.qml", "*/*.qml"]
            fileTags: ["qt.core.resource_data"]
            Qt.core.resourcePrefix: "/qt/qml/Box2DExamples"
            Qt.core.resourceSourceBase: product.sourceDirectory
        }

        Group { qbs.install: true; qbs.installDir: "bin"; fileTagsFilter: product.type; }
    }
}

