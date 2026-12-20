## QML Box2D plugin

The goal of the qml-box2d plugin is to expose the functionality of Box2D (C++)
as a QML plugin in order to make it easier to write physics based software in
QML.

Install the `Box2D` directory under a QML import path, or add its parent
directory to your application's import paths.

# Build Status
![Build Status](https://github.com/qml-box2d/qml-box2d/actions/workflows/compile.yml/badge.svg)

### Installing

The plugin requires Qt 6.5 or later, CMake 3.22 or later and a C++17
compiler. Building the bundled Box2D 3.2.0 also requires a C17 compiler.
CI tests Qt 6.5 and 6.12. Use `import Box2D 3.0` in QML.

    git submodule update --init external/box2d
    qt-cmake -B build
    cmake --build build
    cmake --install build

If you distribute the plugin with bundled Box2D, include
`external/box2d/LICENSE` with it.

Multiple CMake options exist:
* USE_SYSTEM_BOX2D (OFF by default) to use an installed Box2D 3.x library (3.2.0 or later). You can skip the submodule step in this case.
* BOX2D_DOUBLE_PRECISION (OFF by default) to keep world positions in double precision with bundled Box2D. System builds use the precision of the installed library.
* BUILD_EXAMPLES (ON by default) to build the examples along with the plugin. It will generate a binary `box2qml-examples` in the `bin` folder that you can run.
* BUILD_SHARED_LIBS (ON by default) to build either a STATIC or SHARED library.

### Updating to Box2D 3.2

See the [migration guide](docs/box2d-3.2.md) for the new QML import,
physics settings, joints, shape queries and replay. Gear and pulley joints
are no longer available.

### Running the tests

After building the shared plugin, run the matching Qt version's test runner
from the repository root.

    qmltestrunner -import build/bin/plugins -input tests

### Installing on Debian

    debuild -uc -us -b
    sudo dpkg -i ../qml6-module-box2d_*.deb

### Running the Examples

Run the built example launcher from the repository root.

    ./build/bin/box2qml-examples

The launcher uses Qt Quick Controls. The accelerometer, cannon and revolute
plot examples also need the Qt Sensors, Qt Multimedia and Qt Charts QML
modules, respectively.

Select a scene from the list. **Debug view** shows its physics geometry,
and **Reset** reloads the scene with its original settings.

* **Motor joint** switches the boat between spring and velocity control.
* **Contacts** shows the contact points and normals as boxes move along
  the conveyor. Select **Drop a box** to add another one.
* **Cannon** detonates explosive shells at the point of contact.
* **Character** and **Kinematic** use the same course. Walk with the left
  and right arrow keys and jump with Space or the on-screen controls.
* **Filtering** lets you toggle a pair's collisions and drag a query circle
  over the falling pieces. Select **Query green only** to test bit 64.
* **Wind tunnel** compares a circle, capsule and box under the same wind.
* **Replay** records automatically. Tap the blocks, stop recording and
  drag the frame slider. Select **Live** and then **Snapshot live world**
  to step an independent copy.

### Deployment

The standard plugin (dynamically linked) runs well on Mac, Window and Linux.
The qml-box2d plugin can be linked statically to run on both iOS and Android.

### Using Qt Creator

Select the `box2qml-examples` run target in a Qt 6.5 or newer kit.
The launcher finds the plugin in the build tree. No installation is needed.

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
