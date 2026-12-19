/*
 * box2dmotorjoint.cpp
 * Copyright (c) 2011 Joonas Erkinheimo <joonas.erkinheimo@nokia.com>
 * Copyright (c) 2011 Markus Kivioja <markus.kivioja@digia.com>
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

#include "box2dmotorjoint.h"

#include "box2dbody.h"
#include "box2dworld.h"

Box2DMotorJoint::Box2DMotorJoint(QObject *parent)
    : Box2DJoint(MotorJoint, parent)
{
}

void Box2DMotorJoint::setLinearOffset(QPointF value)
{
    if (!mDefaultLinearOffset && mLinearOffset == value)
        return;
    mDefaultLinearOffset = false;
    mLinearOffset = value;
    if (hasJoint()) {
        auto frame = b2Joint_GetLocalFrameA(joint());
        frame.p = world()->toMeters(value);
        b2Joint_SetLocalFrameA(joint(), frame);
        wakeBodies();
    }
    emit linearOffsetChanged();
}

void Box2DMotorJoint::setAngularOffset(float value)
{
    if (!qIsFinite(value) || (!mDefaultAngularOffset && mAngularOffset == value))
        return;
    mDefaultAngularOffset = false;
    mAngularOffset = value;
    if (hasJoint()) {
        auto frame = b2Joint_GetLocalFrameA(joint());
        frame.q = b2MakeRot(toRadians(value));
        b2Joint_SetLocalFrameA(joint(), frame);
        wakeBodies();
    }
    emit angularOffsetChanged();
}

void Box2DMotorJoint::setMaxForce(float value)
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

void Box2DMotorJoint::setMaxTorque(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxTorque == value)
        return;
    mMaxTorque = value;
    if (hasJoint()) {
        b2MotorJoint_SetMaxSpringTorque(joint(), value);
        wakeBodies();
    }
    emit maxTorqueChanged();
}

void Box2DMotorJoint::setLinearHertz(float value)
{
    if (!qIsFinite(value) || value < 0 || mLinearHertz == value)
        return;
    mLinearHertz = value;
    if (hasJoint()) {
        b2MotorJoint_SetLinearHertz(joint(), value);
        wakeBodies();
    }
    emit linearHertzChanged();
}

void Box2DMotorJoint::setLinearDampingRatio(float value)
{
    if (!qIsFinite(value) || value < 0 || mLinearDampingRatio == value)
        return;
    mLinearDampingRatio = value;
    if (hasJoint()) {
        b2MotorJoint_SetLinearDampingRatio(joint(), value);
        wakeBodies();
    }
    emit linearDampingRatioChanged();
}

void Box2DMotorJoint::setAngularHertz(float value)
{
    if (!qIsFinite(value) || value < 0 || mAngularHertz == value)
        return;
    mAngularHertz = value;
    if (hasJoint()) {
        b2MotorJoint_SetAngularHertz(joint(), value);
        wakeBodies();
    }
    emit angularHertzChanged();
}

void Box2DMotorJoint::setAngularDampingRatio(float value)
{
    if (!qIsFinite(value) || value < 0 || mAngularDampingRatio == value)
        return;
    mAngularDampingRatio = value;
    if (hasJoint()) {
        b2MotorJoint_SetAngularDampingRatio(joint(), value);
        wakeBodies();
    }
    emit angularDampingRatioChanged();
}

b2JointId Box2DMotorJoint::createJoint()
{
    auto def = b2DefaultMotorJointDef();
    initializeJointDef(def.base);
    const auto a = def.base.bodyIdA;
    const auto b = def.base.bodyIdB;
    def.base.localFrameA.p = mDefaultLinearOffset
            ? b2Body_GetLocalPoint(a, b2Body_GetPosition(b)) : world()->toMeters(mLinearOffset);
    def.base.localFrameA.q = mDefaultAngularOffset
            ? b2InvMulRot(b2Body_GetRotation(a), b2Body_GetRotation(b)) : b2MakeRot(toRadians(mAngularOffset));
    def.maxSpringForce = mMaxForce;
    def.maxSpringTorque = mMaxTorque;
    def.linearHertz = mLinearHertz;
    def.linearDampingRatio = mLinearDampingRatio;
    def.angularHertz = mAngularHertz;
    def.angularDampingRatio = mAngularDampingRatio;
    return b2CreateMotorJoint(world()->world(), &def);
}
