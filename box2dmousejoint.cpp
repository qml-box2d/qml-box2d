/*
 * box2dmousejoint.cpp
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

#include "box2dmousejoint.h"

#include "box2dbody.h"
#include "box2dworld.h"

Box2DMouseJoint::Box2DMouseJoint(QObject *parent)
    : Box2DJoint(MouseJoint, parent)
{
}

void Box2DMouseJoint::setTarget(QPointF value)
{
    if (mTarget == value)
        return;
    mTarget = value;
    if (hasJoint()) {
        auto frame = b2Joint_GetLocalFrameA(joint());
        frame.p = b2Body_GetLocalPoint(bodyA()->body(), world()->toMeters(value));
        b2Joint_SetLocalFrameA(joint(), frame);
        wakeBodies();
    }
    emit targetChanged();
}

void Box2DMouseJoint::setMaxForce(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxForce == value)
        return;
    mMaxForce = value;
    if (hasJoint()) {
        b2MotorJoint_SetMaxSpringForce(joint(), value);
        wakeBodies();
    }
    emit maxForceChanged();
}

void Box2DMouseJoint::setHertz(float value)
{
    if (!qIsFinite(value) || value < 0 || mHertz == value)
        return;
    mHertz = value;
    if (hasJoint()) {
        b2MotorJoint_SetLinearHertz(joint(), value);
        wakeBodies();
    }
    emit hertzChanged();
}

void Box2DMouseJoint::setDampingRatio(float value)
{
    if (!qIsFinite(value) || value < 0 || mDampingRatio == value)
        return;
    mDampingRatio = value;
    if (hasJoint()) {
        b2MotorJoint_SetLinearDampingRatio(joint(), value);
        wakeBodies();
    }
    emit dampingRatioChanged();
}

b2JointId Box2DMouseJoint::createJoint()
{
    auto def = b2DefaultMotorJointDef();
    initializeJointDef(def.base);
    const auto point = world()->toMeters(mTarget);
    def.base.localFrameA.p = b2Body_GetLocalPoint(def.base.bodyIdA, point);
    def.base.localFrameB.p = b2Body_GetLocalPoint(def.base.bodyIdB, point);
    def.linearHertz = mHertz;
    def.linearDampingRatio = mDampingRatio;
    def.maxSpringForce = mMaxForce;
    return b2CreateMotorJoint(world()->world(), &def);
}
