// SPDX-License-Identifier: Zlib

#include "box2dfilterjoint.h"

#include "box2dbody.h"
#include "box2dworld.h"

Box2DFilterJoint::Box2DFilterJoint(QObject *parent)
    : Box2DJoint(FilterJoint, parent)
{
}

b2JointId Box2DFilterJoint::createJoint()
{
    auto def = b2DefaultFilterJointDef();
    initializeJointDef(def.base);
    return b2CreateFilterJoint(world()->world(), &def);
}
