## QML Box2D plugin

The goal of the qml-box2d plugin is to expose the functionality of Box2D (C++)
as a QML plugin in order to make it easier to write physics based software in
QML.

Install the `Box2D` directory under a QML import path, or add its parent
directory to your application's import paths.

# Build Status
![Build Status](https://github.com/qml-box2d/qml-box2d/actions/workflows/compile.yml/badge.svg)

### Installing

The CMake build requires Qt 6.5 or later, CMake 3.16 or later and a C++17 compiler.
CI tests the plugin on Qt 6.5 and 6.12. The QML import remains `Box2D 2.0`.

    git submodule update --init external/box2d
    qt-cmake -B build
    cmake --build build
    cmake --install build

If you distribute the plugin with bundled Box2D, include
`external/box2d/LICENSE` with it.

Multiple CMake options exist:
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

### Removing bodies in contact

The plugin delivers `beginContact` and `endContact` after the physics step.
Destroying a fixture or removing its body from the world can discard
pending events. If you need `endContact`, set `body.enabled = false` and
keep the body and its fixtures alive through the next physics step.
This also works from a `beginContact` handler. When the world is paused,
call `world.step()` outside the handler to deliver the events.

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

The accelerometer, cannon and revolute plot examples also need the Qt Sensors,
Qt Multimedia and Qt Charts QML modules, respectively.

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
