/*
 * box2dweldjoint.cpp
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

#include "box2dweldjoint.h"

#include "box2dbody.h"
#include "box2dworld.h"

Box2DWeldJoint::Box2DWeldJoint(QObject *parent)
    : Box2DAnchoredJoint(WeldJoint, parent)
{
}

void Box2DWeldJoint::setReferenceAngle(float value)
{
    if (!qIsFinite(value) || (!mDefaultReferenceAngle && mReferenceAngle == value))
        return;
    mDefaultReferenceAngle = false;
    mReferenceAngle = value;
    initialize();
    emit referenceAngleChanged();
}

void Box2DWeldJoint::setLinearHertz(float value)
{
    if (!qIsFinite(value) || value < 0 || mLinearHertz == value)
        return;
    mLinearHertz = value;
    if (hasJoint()) {
        b2WeldJoint_SetLinearHertz(joint(), value);
        wakeBodies();
    }
    emit linearHertzChanged();
}

void Box2DWeldJoint::setLinearDampingRatio(float value)
{
    if (!qIsFinite(value) || value < 0 || mLinearDampingRatio == value)
        return;
    mLinearDampingRatio = value;
    if (hasJoint()) {
        b2WeldJoint_SetLinearDampingRatio(joint(), value);
        wakeBodies();
    }
    emit linearDampingRatioChanged();
}

void Box2DWeldJoint::setAngularHertz(float value)
{
    if (!qIsFinite(value) || value < 0 || mAngularHertz == value)
        return;
    mAngularHertz = value;
    if (hasJoint()) {
        b2WeldJoint_SetAngularHertz(joint(), value);
        wakeBodies();
    }
    emit angularHertzChanged();
}

void Box2DWeldJoint::setAngularDampingRatio(float value)
{
    if (!qIsFinite(value) || value < 0 || mAngularDampingRatio == value)
        return;
    mAngularDampingRatio = value;
    if (hasJoint()) {
        b2WeldJoint_SetAngularDampingRatio(joint(), value);
        wakeBodies();
    }
    emit angularDampingRatioChanged();
}

b2JointId Box2DWeldJoint::createJoint()
{
    auto def = b2DefaultWeldJointDef();
    initializeFrames(def.base);
    setReference(def.base, mDefaultReferenceAngle, mReferenceAngle);
    def.linearHertz = mLinearHertz;
    def.linearDampingRatio = mLinearDampingRatio;
    def.angularHertz = mAngularHertz;
    def.angularDampingRatio = mAngularDampingRatio;
    return b2CreateWeldJoint(world()->world(), &def);
}
