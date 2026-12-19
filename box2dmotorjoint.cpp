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
    : Box2DAnchoredJoint(MotorJoint, parent)
{
}

void Box2DMotorJoint::setLocalAngleA(float value)
{
    if (!qIsFinite(value) || mLocalAngleA == value)
        return;
    mLocalAngleA = value;
    if (hasJoint()) {
        auto frame = b2Joint_GetLocalFrameA(joint());
        frame.q = b2MakeRot(toRadians(value));
        b2Joint_SetLocalFrameA(joint(), frame);
        wakeBodies();
    }
    emit localAngleAChanged();
}

void Box2DMotorJoint::setLocalAngleB(float value)
{
    if (!qIsFinite(value) || mLocalAngleB == value)
        return;
    mLocalAngleB = value;
    if (hasJoint()) {
        auto frame = b2Joint_GetLocalFrameB(joint());
        frame.q = b2MakeRot(toRadians(value));
        b2Joint_SetLocalFrameB(joint(), frame);
        wakeBodies();
    }
    emit localAngleBChanged();
}

void Box2DMotorJoint::setLinearVelocity(QPointF value)
{
    if (!b2IsValidVec2(invertY(value)) || mLinearVelocity == value)
        return;
    mLinearVelocity = value;
    if (hasJoint()) {
        b2MotorJoint_SetLinearVelocity(joint(), invertY(value));
        wakeBodies();
    }
    emit linearVelocityChanged();
}

void Box2DMotorJoint::setAngularVelocity(float value)
{
    if (!qIsFinite(value) || mAngularVelocity == value)
        return;
    mAngularVelocity = value;
    if (hasJoint()) {
        b2MotorJoint_SetAngularVelocity(joint(), toRadians(value));
        wakeBodies();
    }
    emit angularVelocityChanged();
}

void Box2DMotorJoint::setMaxVelocityForce(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxVelocityForce == value)
        return;
    mMaxVelocityForce = value;
    if (hasJoint()) {
        b2MotorJoint_SetMaxVelocityForce(joint(), value);
        wakeBodies();
    }
    emit maxVelocityForceChanged();
}

void Box2DMotorJoint::setMaxVelocityTorque(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxVelocityTorque == value)
        return;
    mMaxVelocityTorque = value;
    if (hasJoint()) {
        b2MotorJoint_SetMaxVelocityTorque(joint(), value);
        wakeBodies();
    }
    emit maxVelocityTorqueChanged();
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

void Box2DMotorJoint::setMaxSpringForce(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxSpringForce == value)
        return;
    mMaxSpringForce = value;
    if (hasJoint()) {
        b2MotorJoint_SetMaxSpringForce(joint(), value);
        wakeBodies();
    }
    emit maxSpringForceChanged();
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

void Box2DMotorJoint::setMaxSpringTorque(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxSpringTorque == value)
        return;
    mMaxSpringTorque = value;
    if (hasJoint()) {
        b2MotorJoint_SetMaxSpringTorque(joint(), value);
        wakeBodies();
    }
    emit maxSpringTorqueChanged();
}

b2JointId Box2DMotorJoint::createJoint()
{
    auto def = b2DefaultMotorJointDef();
    initializeFrames(def.base, Origins);
    def.base.localFrameA.q = b2MakeRot(toRadians(mLocalAngleA));
    def.base.localFrameB.q = b2MakeRot(toRadians(mLocalAngleB));
    def.linearVelocity = invertY(mLinearVelocity);
    def.angularVelocity = toRadians(mAngularVelocity);
    def.maxVelocityForce = mMaxVelocityForce;
    def.maxVelocityTorque = mMaxVelocityTorque;
    def.linearHertz = mLinearHertz;
    def.linearDampingRatio = mLinearDampingRatio;
    def.maxSpringForce = mMaxSpringForce;
    def.angularHertz = mAngularHertz;
    def.angularDampingRatio = mAngularDampingRatio;
    def.maxSpringTorque = mMaxSpringTorque;
    return b2CreateMotorJoint(world()->world(), &def);
}
