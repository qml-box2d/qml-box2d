/*
 * box2ddistancejoint.cpp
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

#include "box2ddistancejoint.h"

#include "box2dbody.h"
#include "box2dworld.h"

Box2DDistanceJoint::Box2DDistanceJoint(QObject *parent)
    : Box2DAnchoredJoint(DistanceJoint, parent)
{
}

void Box2DDistanceJoint::setLength(float value)
{
    if (!qIsFinite(value) || value < 0 || (!mDefaultLength && mLength == value))
        return;
    mDefaultLength = false;
    mLength = value;
    updateLength();
    emit lengthChanged();
}

void Box2DDistanceJoint::setMinLength(float value)
{
    if (!qIsFinite(value) || value < 0 || mMinLength == value)
        return;
    mMinLength = value;
    updateLength();
    emit minLengthChanged();
}

void Box2DDistanceJoint::setMaxLength(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxLength == value)
        return;
    mMaxLength = value;
    updateLength();
    emit maxLengthChanged();
}

void Box2DDistanceJoint::setEnableSpring(bool value)
{
    if (mEnableSpring == value)
        return;
    mEnableSpring = value;
    updateLength();
    emit enableSpringChanged();
}

void Box2DDistanceJoint::setEnableLimit(bool value)
{
    if (mEnableLimit == value)
        return;
    mEnableLimit = value;
    updateLength();
    emit enableLimitChanged();
}

void Box2DDistanceJoint::setHertz(float value)
{
    if (!qIsFinite(value) || value < 0 || mHertz == value)
        return;
    mHertz = value;
    updateLength();
    emit hertzChanged();
}

void Box2DDistanceJoint::setDampingRatio(float value)
{
    if (!qIsFinite(value) || value < 0 || mDampingRatio == value)
        return;
    mDampingRatio = value;
    if (hasJoint()) {
        b2DistanceJoint_SetSpringDampingRatio(joint(), value);
        wakeBodies();
    }
    emit dampingRatioChanged();
}

void Box2DDistanceJoint::configureLength(b2DistanceJointDef &def) const
{
    def.minLength = qMax(B2_LINEAR_SLOP, world()->toMeters(mMinLength));
    def.maxLength = qMax(def.minLength, world()->toMeters(mMaxLength));
    def.enableSpring = mEnableSpring;
    def.enableLimit = mEnableLimit;
    def.hertz = mHertz;
    // Equal limits use the rigid solver, which reads the rest length.
    def.length = mEnableSpring && mEnableLimit && def.minLength == def.maxLength
            ? def.minLength : qMax(B2_LINEAR_SLOP, world()->toMeters(mLength));
}

void Box2DDistanceJoint::updateLength()
{
    if (!hasJoint())
        return;
    auto def = b2DefaultDistanceJointDef();
    configureLength(def);
    b2DistanceJoint_SetRestLength(joint(), def.length);
    b2DistanceJoint_SetLimits(joint(), def.minLength, def.maxLength);
    b2DistanceJoint_EnableLimit(joint(), def.enableLimit);
    b2DistanceJoint_EnableSpring(joint(), def.enableSpring);
    b2DistanceJoint_SetSpringHertz(joint(), def.hertz);
    wakeBodies();
}

b2JointId Box2DDistanceJoint::createJoint()
{
    auto def = b2DefaultDistanceJointDef();
    initializeFrames(def.base, Centers);
    if (mDefaultLength) {
        const auto a = b2Body_GetWorldPoint(def.base.bodyIdA, def.base.localFrameA.p);
        const auto b = b2Body_GetWorldPoint(def.base.bodyIdB, def.base.localFrameB.p);
        mLength = world()->toPixels(b2Distance(a, b));
    }
    configureLength(def);
    def.dampingRatio = mDampingRatio;
    return b2CreateDistanceJoint(world()->world(), &def);
}
