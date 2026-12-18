## QML Box2D plugin

The goal of the qml-box2d plugin is to expose the functionality of Box2D (C++)
as a QML plugin in order to make it easier to write physics based software in
QML.

This plugin is meant to be installed to your Qt/imports directory, or shipped
in a directory of which the parent is added as import path.

# Build Status
![Build Status](https://github.com/qml-box2d/qml-box2d/actions/workflows/compile.yml/badge.svg)

### Installing

    git submodule update --init external/box2d
    mkdir build
    cd build
    cmake ..
    cmake --build . (or "make")
    cmake --build . --target install (or "make install")

If you distribute the plugin with bundled Box2D, include
`external/box2d/LICENSE` with it.

Multiple CMake options exist:
* USE_QT6 (ON by default) to use Qt6 if it is installed. If set to OFF or Qt6 is not installed, it will look for Qt5 (5.12 minimal).
* USE_SYSTEM_BOX2D (OFF by default) to use an installed Box2D 2.x library (2.4.1 or later). You can skip the submodule step in this case.
* BUILD_EXAMPLES (ON by default) to build the examples along with the plugin. It will generate a binary `box2qml-examples` in the `bin` folder that you can run.
* BUILD_SHARED_LIBS (ON by default) to build either a STATIC or SHARED library.

### Updating to Box2D 2.4

* Rename `Body.active` to `Body.enabled`.
* Chains collide on one side. In QML coordinates, a chain running from right
  to left supports bodies above it. Reverse the vertices to change sides,
  or use an `Edge` for two-sided collisions.
* **`DistanceJoint.length` alone no longer holds bodies a fixed distance apart.**
  It sets the spring's rest length and has no effect at zero stiffness.
  For a rigid connection, set both `minLength` and `maxLength` to the
  desired distance in pixels.
* Replace `RopeJoint` with `DistanceJoint` and set only `maxLength` in pixels.
* Spring joints now take `stiffness` and `damping`. To convert a frequency
  and damping ratio using the connected bodies, use
  `onCreated: setLinearStiffness(5, 0.8)` on a mouse, distance or wheel
  joint. For a weld joint, use `setAngularStiffness` instead.

### Running the tests

After building the shared plugin, run the matching Qt version's test runner
from the repository root.

    qmltestrunner -import build/bin/plugins -input tests

### Installing on Debian

    debuild -uc -us -b
    sudo dpkg -i ../qml-box2d_*.deb

### Running the Examples

You can run the examples launcher from a Terminal/Cmd prompt with:

    qmlscene examples/ui.qml

(You need to be in the root folder of qml-box2d.)

### Deployment

The standard plugin (dynamically linked) runs well on Mac, Window and Linux.
The qml-box2d plugin can be linked statically to run on both iOS and Android.

### Using Qt Creator

For running you can use a "Custom Executable" configuration set to run
"qmlscene" with the right parameters.

When you have write permissions to Qt's import path, it can be convenient to
add a deployment step to your run settings:

 * Go to Projects -> box2d -> Run Settings
 * Choose Add Deploy Step -> Make
 * Enter "install" under "Make arguments"

This will make sure that before running, the version of the plugin is updated
in Qt's import path.

### Example Screenshots

(These screenshots have been done on an iPad Air)

<img src="./examples/screenshots/IMG_0645.PNG" width="800" height="600">

<img src="./examples/screenshots/IMG_0647.PNG" width="800" height="600">

<img src="./examples/screenshots/IMG_0648.PNG" width="800" height="600">

<img src="./examples/screenshots/IMG_0653.PNG" width="800" height="600">

<img src="./examples/screenshots/IMG_0656.PNG" width="800" height="600">

<img src="./examples/screenshots/IMG_0657.PNG" width="800" height="600">

<img src="./examples/screenshots/IMG_0658.PNG" width="800" height="600">

<img src="./examples/screenshots/IMG_0661.PNG" width="800" height="600">

<img src="./examples/screenshots/IMG_0666.PNG" width="800" height="600">

<img src="./examples/screenshots/IMG_0669.PNG" width="800" height="600">

<img src="./examples/screenshots/IMG_0675.PNG" width="800" height="600">
