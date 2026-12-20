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

For a Git checkout, fetch the bundled Box2D sources first. Skip this step if
you extracted a release tarball that already contains them.

    git submodule update --init external/box2d

Build and install from the source directory.

    qt-cmake -B build
    cmake --build build
    cmake --install build

Include the installed `COPYING` file when distributing the plugin. For
bundled builds, also include the installed `external/box2d/LICENSE` file.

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

### Running the tests

After building the shared plugin, run the matching Qt version's test runner
from the repository root.

    qmltestrunner -import build/bin/plugins -input tests

### Creating a release archive

Check out the release tag, initialize the Box2D submodule and run
`python3 scripts/source-archive.py` with Python 3.9 or later. Attach the resulting
`qml-box2d-<version>.tar.bz2` to the release. The script packages the
committed source and the pinned Box2D revision. GitHub's automatic source
archives omit submodule contents.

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
