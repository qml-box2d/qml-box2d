// SPDX-License-Identifier: Zlib

#include "box2dpogojoint.h"

#include "box2dbody.h"
#include "box2dworld.h"

Box2DPogoJoint::Box2DPogoJoint(QObject *parent)
    : Box2DAnchoredJoint(PogoJoint, parent)
{
}

void Box2DPogoJoint::setNormal(QPointF value)
{
    if (value.isNull() || !b2IsValidVec2(invertY(value)) || mNormal == value)
        return;
    mNormal = value;
    initialize();
    emit normalChanged();
}

void Box2DPogoJoint::setLocalAngleB(float value)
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

void Box2DPogoJoint::setHertz(float value)
{
    if (!qIsFinite(value) || value < 0 || mHertz == value)
        return;
    mHertz = value;
    if (hasJoint()) {
        b2PogoJoint_SetSpringHertz(joint(), value);
        wakeBodies();
    }
    emit hertzChanged();
}

void Box2DPogoJoint::setDampingRatio(float value)
{
    if (!qIsFinite(value) || value < 0 || mDampingRatio == value)
        return;
    mDampingRatio = value;
    if (hasJoint()) {
        b2PogoJoint_SetSpringDampingRatio(joint(), value);
        wakeBodies();
    }
    emit dampingRatioChanged();
}

void Box2DPogoJoint::setRestLength(float value)
{
    if (!qIsFinite(value) || value < 0 || mRestLength == value)
        return;
    mRestLength = value;
    if (hasJoint()) {
        b2PogoJoint_SetRestLength(joint(), world()->toMeters(value));
        wakeBodies();
    }
    emit restLengthChanged();
}

void Box2DPogoJoint::setMaxTensionForce(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxTensionForce == value)
        return;
    mMaxTensionForce = value;
    initialize();
    emit maxTensionForceChanged();
}

void Box2DPogoJoint::setMaxCompressionForce(float value)
{
    if (!qIsFinite(value) || value < 0 || mMaxCompressionForce == value)
        return;
    mMaxCompressionForce = value;
    initialize();
    emit maxCompressionForceChanged();
}

void Box2DPogoJoint::setInitialImpulse(float value)
{
    if (!qIsFinite(value) || mInitialImpulse == value)
        return;
    mInitialImpulse = value;
    initialize();
    emit initialImpulseChanged();
}

void Box2DPogoJoint::setInitialVelocity(float value)
{
    if (!qIsFinite(value) || mInitialVelocity == value)
        return;
    mInitialVelocity = value;
    initialize();
    emit initialVelocityChanged();
}

float Box2DPogoJoint::getCurrentLength() const
{
    return hasJoint() ? world()->toPixels(b2PogoJoint_GetCurrentLength(joint())) : 0;
}

float Box2DPogoJoint::getCurrentSpeed() const
{
    return hasJoint() ? b2PogoJoint_GetCurrentSpeed(joint()) : 0;
}

float Box2DPogoJoint::getImpulse() const
{
    return hasJoint() ? b2PogoJoint_GetImpulse(joint()) : 0;
}

b2JointId Box2DPogoJoint::createJoint()
{
    auto def = b2DefaultPogoJointDef();
    initializeFrames(def.base, Origins);
    def.base.localFrameB.q = b2MakeRot(toRadians(mLocalAngleB));
    def.normal = b2Normalize(invertY(mNormal));
    def.hertz = mHertz;
    def.dampingRatio = mDampingRatio;
    def.restLength = world()->toMeters(mRestLength);
    def.maxTensionForce = mMaxTensionForce;
    def.maxCompressionForce = mMaxCompressionForce;
    def.impulse = mInitialImpulse;
    def.velocity = mInitialVelocity;
    return b2CreatePogoJoint(world()->world(), &def);
}
