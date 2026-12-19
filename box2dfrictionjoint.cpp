/*
 * box2dfrictionjoint.cpp
 * Copyright (c) 2011 Joonas Erkinheimo <joonas.erkinheimo@nokia.com>
 *
 * This file is part of the Box2D QML plugin.
 *
 * This software is provided 'as-is', without any express or implied warranty.
 * In no event will the authors be held liable for any damages arising from
 * the use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose,
 * including commercial applications, and to alter it and redistribute it
 * freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you must not
 *    claim that you wrote the original software. If you use this software in
 *    a product, an acknowledgment in the product documentation would be
 *    appreciated but is not required.
 *
 * 2. Altered source versions must be plainly marked as such, and must not be
 *    misrepresented as being the original software.
 *
 * 3. This notice may not be removed or altered from any source distribution.
 */

#include "box2dfrictionjoint.h"

#include "box2dbody.h"
#include "box2dworld.h"

Box2DFrictionJoint::Box2DFrictionJoint(QObject *parent)
    : Box2DAnchoredJoint(FrictionJoint, parent)
{
}

void Box2DFrictionJoint::setMaxForce(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxForce == value)
        return;
    mMaxForce = value;
    if (hasJoint()) {
        b2MotorJoint_SetMaxVelocityForce(joint(), value);
        wakeBodies();
    }
    emit maxForceChanged();
}

void Box2DFrictionJoint::setMaxTorque(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxTorque == value)
        return;
    mMaxTorque = value;
    if (hasJoint()) {
        b2MotorJoint_SetMaxVelocityTorque(joint(), value);
        wakeBodies();
    }
    emit maxTorqueChanged();
}

b2JointId Box2DFrictionJoint::createJoint()
{
    auto def = b2DefaultMotorJointDef();
    initializeFrames(def.base, Centers);
    // Oppose relative velocity without pulling the anchors together.
    def.maxVelocityForce = mMaxForce;
    def.maxVelocityTorque = mMaxTorque;
    return b2CreateMotorJoint(world()->world(), &def);
}
