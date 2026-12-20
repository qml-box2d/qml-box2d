/*
 * box2dprismaticjoint.cpp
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

#include "box2dprismaticjoint.h"

#include "box2dbody.h"
#include "box2dworld.h"

Box2DPrismaticJoint::Box2DPrismaticJoint(QObject *parent)
    : Box2DAnchoredJoint(PrismaticJoint, parent)
{
}

void Box2DPrismaticJoint::setLocalAxisA(QPointF value)
{
    if (value.isNull() || mLocalAxisA == value)
        return;
    mLocalAxisA = value;
    initialize();
    emit localAxisAChanged();
}

void Box2DPrismaticJoint::setReferenceAngle(float value)
{
    if (!qIsFinite(value) || (!mDefaultReferenceAngle && mReferenceAngle == value))
        return;
    mDefaultReferenceAngle = false;
    mReferenceAngle = value;
    initialize();
    emit referenceAngleChanged();
}

void Box2DPrismaticJoint::setEnableLimit(bool value)
{
    if (mEnableLimit == value)
        return;
    mEnableLimit = value;
    if (hasJoint()) {
        b2PrismaticJoint_EnableLimit(joint(), value);
        wakeBodies();
    }
    emit enableLimitChanged();
}

void Box2DPrismaticJoint::setLowerTranslation(float value)
{
    if (!qIsFinite(value) || mLowerTranslation == value)
        return;
    mLowerTranslation = value;
    if (hasJoint()) {
        b2PrismaticJoint_SetLimits(joint(), world()->toMeters(qMin(mLowerTranslation, mUpperTranslation)),
                                  world()->toMeters(qMax(mLowerTranslation, mUpperTranslation)));
        wakeBodies();
    }
    emit lowerTranslationChanged();
}

void Box2DPrismaticJoint::setUpperTranslation(float value)
{
    if (!qIsFinite(value) || mUpperTranslation == value)
        return;
    mUpperTranslation = value;
    if (hasJoint()) {
        b2PrismaticJoint_SetLimits(joint(), world()->toMeters(qMin(mLowerTranslation, mUpperTranslation)),
                                  world()->toMeters(qMax(mLowerTranslation, mUpperTranslation)));
        wakeBodies();
    }
    emit upperTranslationChanged();
}

void Box2DPrismaticJoint::setEnableMotor(bool value)
{
    if (mEnableMotor == value)
        return;
    mEnableMotor = value;
    if (hasJoint()) {
        b2PrismaticJoint_EnableMotor(joint(), value);
        wakeBodies();
    }
    emit enableMotorChanged();
}

void Box2DPrismaticJoint::setMotorSpeed(float value)
{
    if (!qIsFinite(value) || mMotorSpeed == value)
        return;
    mMotorSpeed = value;
    if (hasJoint()) {
        b2PrismaticJoint_SetTargetMotorSpeed(joint(), world()->toMeters(value));
        wakeBodies();
    }
    emit motorSpeedChanged();
}

void Box2DPrismaticJoint::setMaxMotorForce(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxMotorForce == value)
        return;
    mMaxMotorForce = value;
    if (hasJoint()) {
        b2PrismaticJoint_SetMaxMotorForce(joint(), value);
        wakeBodies();
    }
    emit maxMotorForceChanged();
}

float Box2DPrismaticJoint::getJointTranslation() const
{
    return hasJoint() ? world()->toPixels(b2PrismaticJoint_GetCurrentTranslation(joint())) : 0;
}

float Box2DPrismaticJoint::getJointSpeed() const
{
    return hasJoint() ? b2PrismaticJoint_GetCurrentSpeed(joint()) : 0;
}

void Box2DPrismaticJoint::setEnableSpring(bool value)
{
    if (mEnableSpring == value)
        return;
    mEnableSpring = value;
    if (hasJoint()) {
        b2PrismaticJoint_EnableSpring(joint(), value);
        wakeBodies();
    }
    emit enableSpringChanged();
}

void Box2DPrismaticJoint::setHertz(float value)
{
    if (!qIsFinite(value) || value < 0 || mHertz == value)
        return;
    mHertz = value;
    if (hasJoint()) {
        b2PrismaticJoint_SetSpringHertz(joint(), value);
        wakeBodies();
    }
    emit hertzChanged();
}

void Box2DPrismaticJoint::setDampingRatio(float value)
{
    if (!qIsFinite(value) || value < 0 || mDampingRatio == value)
        return;
    mDampingRatio = value;
    if (hasJoint()) {
        b2PrismaticJoint_SetSpringDampingRatio(joint(), value);
        wakeBodies();
    }
    emit dampingRatioChanged();
}

void Box2DPrismaticJoint::setTargetTranslation(float value)
{
    if (!qIsFinite(value) || mTargetTranslation == value)
        return;
    mTargetTranslation = value;
    if (hasJoint()) {
        b2PrismaticJoint_SetTargetTranslation(joint(), world()->toMeters(value));
        wakeBodies();
    }
    emit targetTranslationChanged();
}

float Box2DPrismaticJoint::getMotorForce() const
{
    return hasJoint() ? b2PrismaticJoint_GetCurrentMotorForce(joint()) : 0;
}

b2JointId Box2DPrismaticJoint::createJoint()
{
    auto def = b2DefaultPrismaticJointDef();
    initializeFrames(def.base);
    def.base.localFrameA.q = b2MakeRotFromUnitVector(b2Normalize(invertY(mLocalAxisA)));
    setReference(def.base, mDefaultReferenceAngle, mReferenceAngle);
    def.enableSpring = mEnableSpring;
    def.hertz = mHertz;
    def.dampingRatio = mDampingRatio;
    def.targetTranslation = world()->toMeters(mTargetTranslation);
    def.enableLimit = mEnableLimit;
    def.lowerTranslation = world()->toMeters(qMin(mLowerTranslation, mUpperTranslation));
    def.upperTranslation = world()->toMeters(qMax(mLowerTranslation, mUpperTranslation));
    def.enableMotor = mEnableMotor;
    def.motorSpeed = world()->toMeters(mMotorSpeed);
    def.maxMotorForce = mMaxMotorForce;
    return b2CreatePrismaticJoint(world()->world(), &def);
}
