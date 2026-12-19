import qbs
import "../box2d.qbs" as Box2D

Project {
    name: "Example";

    Box2D { }

    Application {
        files: ["main.cpp", "*.qml", "*/*.qml", "*.qrc", "*.js", "*/*.js"];
        name: "Example";

        Depends { name: "cpp"; }
        Depends { name: "Qt"; versionAtLeast: "6.5"; submodules: ["core", "qml", "quick", "widgets"]; }
        Depends { name: "box2d_lib"; cpp.link: false }

        Group { qbs.install: true; qbs.installDir: "bin"; fileTagsFilter: product.type; }
    }
}

