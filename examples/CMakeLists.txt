#
# examples/CMakeLists.txt
# Copyright (c) 2019 Serein Pfeiffer <serein.pfeiffer@gmail.com>
#
# This file is part of the Box2D QML plugin.
#
# This software is provided 'as-is', without any express or implied warranty.
# In no event will the authors be held liable for any damages arising from
# the use of this software.
#
# Permission is granted to anyone to use this software for any purpose,
# including commercial applications, and to alter it and redistribute it
# freely, subject to the following restrictions:
#
# 1. The origin of this software must not be misrepresented; you must not
#    claim that you wrote the original software. If you use this software in
#    a product, an acknowledgment in the product documentation would be
#    appreciated but is not required.
# 2. Altered source versions must be plainly marked as such, and must not be
#    misrepresented as being the original software.
# 3. This notice may not be removed or altered from any source distribution.
#
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(box2qml-examples main.cpp example.qrc)

set(scene_files
    accelerometer/WoodenBox.qml
    accelerometer/accelerometer.qml

    angletracking/Line.qml
    angletracking/angleTracking.qml

    boxes/Wall.qml
    boxes/WoodenBox.qml
    boxes/boxes.qml

    cannon/Wall.qml
    cannon/main.qml

    character/main.qml

    contacts/Wall.qml
    contacts/main.qml

    demolition/Building.qml
    demolition/Wall.qml
    demolition/WoodenBox.qml
    demolition/demolition.qml

    distance/Ball.qml
    distance/Square.qml
    distance/distance.qml

    filtering/filtering.qml

    fixtures/Wall.qml
    fixtures/main.qml

    friction/Wall.qml
    friction/main.qml

    impulse/Ball.qml
    impulse/impulse.qml

    kinematic/main.qml

    monera/SpeciesInfo.qml
    monera/SpeciesModel.qml
    monera/monera.qml

    motorjoint/boat.qml

    mouse/Wall.qml
    mouse/main.qml

    movingBox/MovableBox.qml
    movingBox/Wall.qml
    movingBox/WoodenBox.qml
    movingBox/movingBox.qml

    polygons/Trapezoid.qml
    polygons/polygons.qml

    prismatic/Square.qml
    prismatic/prismatic.qml

    raycast/Wall.qml
    raycast/main.qml

    replay/main.qml

    revolute/revolute.qml

    revoluteplotangle/Revolute.qml
    revoluteplotangle/revolutePlotAngle.qml

    rope/Wall.qml
    rope/main.qml

    shared/BoxBody.qml
    shared/ChainBody.qml
    shared/CharacterCourse.qml
    shared/CircleBody.qml
    shared/DemoButton.qml
    shared/DemoPanel.qml
    shared/EdgeBody.qml
    shared/ImageBoxBody.qml
    shared/ParameterSlider.qml
    shared/PhysicsItem.qml
    shared/PolygonBody.qml
    shared/RectangleBoxBody.qml
    shared/ScreenBoundaries.qml

    weld/Wall.qml
    weld/main.qml

    wheel/Wall.qml
    wheel/main.qml

    wind/main.qml
)

# Scene-local types such as Wall and WoodenBox can have the same name.
set_source_files_properties(${scene_files} PROPERTIES QT_QML_SKIP_QMLDIR_ENTRY TRUE)
if(Qt6_VERSION VERSION_GREATER_EQUAL 6.8)
    # Keep implicit imports local to each scene directory.
    set(scene_options NO_GENERATE_EXTRA_QMLDIRS)
endif()

qt_add_qml_module(box2qml-examples
    URI Box2DExamples
    VERSION 1.0
    ${scene_options}
    QML_FILES Main.qml ${scene_files}
)

target_link_libraries(box2qml-examples PRIVATE Qt6::Quick Qt6::Widgets)

if(BUILD_SHARED_LIBS)
    add_dependencies(box2qml-examples qmlbox2d)
else()
    target_link_libraries(box2qml-examples PRIVATE qmlbox2d)
endif()
