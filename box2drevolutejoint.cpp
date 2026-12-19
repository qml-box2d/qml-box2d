/*
 * box2drevolutejoint.cpp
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

#include "box2drevolutejoint.h"

#include "box2dbody.h"
#include "box2dworld.h"

Box2DRevoluteJoint::Box2DRevoluteJoint(QObject *parent)
    : Box2DAnchoredJoint(RevoluteJoint, parent)
{
}

void Box2DRevoluteJoint::setReferenceAngle(float value)
{
    if (!qIsFinite(value) || (!mDefaultReferenceAngle && mReferenceAngle == value))
        return;
    mDefaultReferenceAngle = false;
    mReferenceAngle = value;
    initialize();
    emit referenceAngleChanged();
}

void Box2DRevoluteJoint::setEnableLimit(bool value)
{
    if (mEnableLimit == value)
        return;
    mEnableLimit = value;
    if (hasJoint()) {
        b2RevoluteJoint_EnableLimit(joint(), value);
        wakeBodies();
    }
    emit enableLimitChanged();
}

void Box2DRevoluteJoint::setLowerAngle(float value)
{
    if (!qIsFinite(value) || mLowerAngle == value)
        return;
    mLowerAngle = value;
    if (hasJoint()) {
        b2RevoluteJoint_SetLimits(joint(), toRadians(qMax(mLowerAngle, mUpperAngle)),
                                 toRadians(qMin(mLowerAngle, mUpperAngle)));
        wakeBodies();
    }
    emit lowerAngleChanged();
}

void Box2DRevoluteJoint::setUpperAngle(float value)
{
    if (!qIsFinite(value) || mUpperAngle == value)
        return;
    mUpperAngle = value;
    if (hasJoint()) {
        b2RevoluteJoint_SetLimits(joint(), toRadians(qMax(mLowerAngle, mUpperAngle)),
                                 toRadians(qMin(mLowerAngle, mUpperAngle)));
        wakeBodies();
    }
    emit upperAngleChanged();
}

void Box2DRevoluteJoint::setEnableMotor(bool value)
{
    if (mEnableMotor == value)
        return;
    mEnableMotor = value;
    if (hasJoint()) {
        b2RevoluteJoint_EnableMotor(joint(), value);
        wakeBodies();
    }
    emit enableMotorChanged();
}

void Box2DRevoluteJoint::setMotorSpeed(float value)
{
    if (!qIsFinite(value) || mMotorSpeed == value)
        return;
    mMotorSpeed = value;
    if (hasJoint()) {
        b2RevoluteJoint_SetTargetMotorSpeed(joint(), toRadians(value));
        wakeBodies();
    }
    emit motorSpeedChanged();
}

void Box2DRevoluteJoint::setMaxMotorTorque(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxMotorTorque == value)
        return;
    mMaxMotorTorque = value;
    if (hasJoint()) {
        b2RevoluteJoint_SetMaxMotorTorque(joint(), value);
        wakeBodies();
    }
    emit maxMotorTorqueChanged();
}

float Box2DRevoluteJoint::getJointAngle() const
{
    return hasJoint() ? toDegrees(b2RevoluteJoint_GetCurrentAngle(joint())) : 0;
}

float Box2DRevoluteJoint::getJointSpeed() const
{
    return hasJoint() ? b2RevoluteJoint_GetCurrentSpeed(joint()) : 0;
}

void Box2DRevoluteJoint::setEnableSpring(bool value)
{
    if (mEnableSpring == value)
        return;
    mEnableSpring = value;
    if (hasJoint()) {
        b2RevoluteJoint_EnableSpring(joint(), value);
        wakeBodies();
    }
    emit enableSpringChanged();
}

void Box2DRevoluteJoint::setHertz(float value)
{
    if (!qIsFinite(value) || value < 0 || mHertz == value)
        return;
    mHertz = value;
    if (hasJoint()) {
        b2RevoluteJoint_SetSpringHertz(joint(), value);
        wakeBodies();
    }
    emit hertzChanged();
}

void Box2DRevoluteJoint::setDampingRatio(float value)
{
    if (!qIsFinite(value) || value < 0 || mDampingRatio == value)
        return;
    mDampingRatio = value;
    if (hasJoint()) {
        b2RevoluteJoint_SetSpringDampingRatio(joint(), value);
        wakeBodies();
    }
    emit dampingRatioChanged();
}

void Box2DRevoluteJoint::setTargetAngle(float value)
{
    if (!qIsFinite(value) || mTargetAngle == value)
        return;
    mTargetAngle = value;
    if (hasJoint()) {
        b2RevoluteJoint_SetTargetAngle(joint(), toRadians(value));
        wakeBodies();
    }
    emit targetAngleChanged();
}

float Box2DRevoluteJoint::getMotorTorque() const
{
    return hasJoint() ? b2RevoluteJoint_GetCurrentMotorTorque(joint()) : 0;
}

b2JointId Box2DRevoluteJoint::createJoint()
{
    auto def = b2DefaultRevoluteJointDef();
    initializeFrames(def.base);
    setReference(def.base, mDefaultReferenceAngle, mReferenceAngle);
    def.enableSpring = mEnableSpring;
    def.hertz = mHertz;
    def.dampingRatio = mDampingRatio;
    def.targetAngle = toRadians(mTargetAngle);
    def.enableLimit = mEnableLimit;
    def.lowerAngle = toRadians(qMax(mLowerAngle, mUpperAngle));
    def.upperAngle = toRadians(qMin(mLowerAngle, mUpperAngle));
    def.enableMotor = mEnableMotor;
    def.motorSpeed = toRadians(mMotorSpeed);
    def.maxMotorTorque = mMaxMotorTorque;
    return b2CreateRevoluteJoint(world()->world(), &def);
}
