// SPDX-License-Identifier: Zlib

#include "box2dmoverjoint.h"

#include "box2dbody.h"
#include "box2dworld.h"

Box2DMoverJoint::Box2DMoverJoint(QObject *parent)
    : Box2DJoint(MoverJoint, parent)
{
}

void Box2DMoverJoint::setLinearVelocity(QPointF value)
{
    if (!b2IsValidVec2(invertY(value)) || mLinearVelocity == value)
        return;
    mLinearVelocity = value;
    if (hasJoint()) {
        b2MoverJoint_SetLinearVelocity(joint(), invertY(value));
        wakeBodies();
    }
    emit linearVelocityChanged();
}

void Box2DMoverJoint::setMaxVelocityForce(QPointF value)
{
    if (value.x() < 0 || value.y() < 0 || !b2IsValidVec2(invertY(value)) || mMaxVelocityForce == value)
        return;
    mMaxVelocityForce = value;
    if (hasJoint()) {
        b2MoverJoint_SetMaxVelocityForce(joint(), {float(value.x()), float(value.y())});
        wakeBodies();
    }
    emit maxVelocityForceChanged();
}

b2JointId Box2DMoverJoint::createJoint()
{
    auto def = b2DefaultMoverJointDef();
    initializeJointDef(def.base);
    def.linearVelocity = invertY(mLinearVelocity);
    def.maxVelocityForce = {float(mMaxVelocityForce.x()), float(mMaxVelocityForce.y())};
    return b2CreateMoverJoint(world()->world(), &def);
}
