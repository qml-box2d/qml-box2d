/*
 * box2dwheeljoint.cpp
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

#include "box2dwheeljoint.h"

#include "box2dbody.h"
#include "box2dworld.h"

Box2DWheelJoint::Box2DWheelJoint(QObject *parent)
    : Box2DAnchoredJoint(WheelJoint, parent)
{
}

void Box2DWheelJoint::setLocalAxisA(QPointF value)
{
    if (value.isNull() || mLocalAxisA == value)
        return;
    mLocalAxisA = value;
    initialize();
    emit localAxisAChanged();
}

void Box2DWheelJoint::setEnableSpring(bool value)
{
    if (mEnableSpring == value)
        return;
    mEnableSpring = value;
    if (hasJoint()) {
        b2WheelJoint_EnableSpring(joint(), value);
        wakeBodies();
    }
    emit enableSpringChanged();
}

void Box2DWheelJoint::setHertz(float value)
{
    if (!qIsFinite(value) || value < 0 || mHertz == value)
        return;
    mHertz = value;
    if (hasJoint()) {
        b2WheelJoint_SetSpringHertz(joint(), value);
        wakeBodies();
    }
    emit hertzChanged();
}

void Box2DWheelJoint::setDampingRatio(float value)
{
    if (!qIsFinite(value) || value < 0 || mDampingRatio == value)
        return;
    mDampingRatio = value;
    if (hasJoint()) {
        b2WheelJoint_SetSpringDampingRatio(joint(), value);
        wakeBodies();
    }
    emit dampingRatioChanged();
}

void Box2DWheelJoint::setEnableMotor(bool value)
{
    if (mEnableMotor == value)
        return;
    mEnableMotor = value;
    if (hasJoint()) {
        b2WheelJoint_EnableMotor(joint(), value);
        wakeBodies();
    }
    emit enableMotorChanged();
}

void Box2DWheelJoint::setMotorSpeed(float value)
{
    if (!qIsFinite(value) || mMotorSpeed == value)
        return;
    mMotorSpeed = value;
    if (hasJoint()) {
        b2WheelJoint_SetTargetMotorSpeed(joint(), toRadians(value));
        wakeBodies();
    }
    emit motorSpeedChanged();
}

void Box2DWheelJoint::setMaxMotorTorque(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxMotorTorque == value)
        return;
    mMaxMotorTorque = value;
    if (hasJoint()) {
        b2WheelJoint_SetMaxMotorTorque(joint(), value);
        wakeBodies();
    }
    emit maxMotorTorqueChanged();
}

float Box2DWheelJoint::getJointTranslation() const
{
    if (!hasJoint())
        return 0;
    const auto a = b2Joint_GetLocalFrameA(joint());
    const auto b = b2Joint_GetLocalFrameB(joint());
    const auto axis = b2Body_GetWorldVector(bodyA()->body(), b2Rot_GetXAxis(a.q));
    const auto separation = b2SubPos(b2Body_GetWorldPoint(bodyB()->body(), b.p),
                                  b2Body_GetWorldPoint(bodyA()->body(), a.p));
    return world()->toPixels(b2Dot(axis, separation));
}

float Box2DWheelJoint::getJointSpeed() const
{
    if (!hasJoint())
        return 0;
    return b2Body_GetAngularVelocity(bodyB()->body()) - b2Body_GetAngularVelocity(bodyA()->body());
}

void Box2DWheelJoint::setEnableLimit(bool value)
{
    if (mEnableLimit == value)
        return;
    mEnableLimit = value;
    if (hasJoint()) {
        b2WheelJoint_EnableLimit(joint(), value);
        wakeBodies();
    }
    emit enableLimitChanged();
}

void Box2DWheelJoint::setLowerTranslation(float value)
{
    if (!qIsFinite(value) || mLowerTranslation == value)
        return;
    mLowerTranslation = value;
    if (hasJoint()) {
        b2WheelJoint_SetLimits(joint(), world()->toMeters(qMin(mLowerTranslation, mUpperTranslation)),
                               world()->toMeters(qMax(mLowerTranslation, mUpperTranslation)));
        wakeBodies();
    }
    emit lowerTranslationChanged();
}

void Box2DWheelJoint::setUpperTranslation(float value)
{
    if (!qIsFinite(value) || mUpperTranslation == value)
        return;
    mUpperTranslation = value;
    if (hasJoint()) {
        b2WheelJoint_SetLimits(joint(), world()->toMeters(qMin(mLowerTranslation, mUpperTranslation)),
                               world()->toMeters(qMax(mLowerTranslation, mUpperTranslation)));
        wakeBodies();
    }
    emit upperTranslationChanged();
}

float Box2DWheelJoint::getMotorTorque() const
{
    return hasJoint() ? b2WheelJoint_GetCurrentMotorTorque(joint()) : 0;
}

b2JointId Box2DWheelJoint::createJoint()
{
    auto def = b2DefaultWheelJointDef();
    initializeFrames(def.base);
    def.base.localFrameA.q = b2MakeRotFromUnitVector(b2Normalize(invertY(mLocalAxisA)));
    def.enableSpring = mEnableSpring;
    def.hertz = mHertz;
    def.dampingRatio = mDampingRatio;
    def.enableLimit = mEnableLimit;
    def.lowerTranslation = world()->toMeters(qMin(mLowerTranslation, mUpperTranslation));
    def.upperTranslation = world()->toMeters(qMax(mLowerTranslation, mUpperTranslation));
    def.enableMotor = mEnableMotor;
    def.motorSpeed = toRadians(mMotorSpeed);
    def.maxMotorTorque = mMaxMotorTorque;
    return b2CreateWheelJoint(world()->world(), &def);
}
