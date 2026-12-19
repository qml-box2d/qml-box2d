import qbs

Project {
    name: "box2d";

    StaticLibrary {
        name: "box2d"
        files: ["external/box2d/include/box2d/*.h", "external/box2d/src/*.c", "compat/box2d-snapshot.c"]
        excludeFiles: ["external/box2d/src/snapshot.c"]
        Depends { name: "cpp" }
        cpp.cLanguageVersion: "c17"
        cpp.cFlags: qbs.toolchain.contains("gcc") ? ["-ffp-contract=off", "-Wno-unused-value"] : []
        cpp.includePaths: ["external/box2d/include", "external/box2d/src"]

        Group { qbs.install: true; fileTagsFilter: product.type;}
        Group {
            files: ["external/box2d/LICENSE"]
            qbs.install: true
            qbs.installDir: "share/licenses/qmlbox2d/box2d"
        }
    }

    DynamicLibrary {
        name: "box2d_lib"
        targetName: "qmlbox2d"
        install: true
        installDir: "bin/plugins/Box2D"
        files: ["*.h", "*.cpp"]
        Depends { name: "cpp" }
        Depends { name: "box2d" }
        Depends { name: "Qt"; versionAtLeast: "6.5"; submodules: ["core", "qml", "quick"]; }
        Qt.qml.importName: "Box2D"
        Qt.qml.importVersion: "3.0"
        Qt.qml.typesInstallDir: installDir
        Qt.qml.typesFileName: "qmlbox2d.qmltypes"
        cpp.includePaths: ["external/box2d/include", "."]

        Group {
            files: ["qbs/qmldir"]
            qbs.install: true
            qbs.installDir: product.installDir
        }
    }
}
