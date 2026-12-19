/*
 * box2djoint.cpp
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

#include "box2djoint.h"

#include "box2dworld.h"
#include "box2dbody.h"

#include <QDebug>

Box2DJoint::Box2DJoint(JointType jointType, QObject *parent) :
    QObject(parent),
    mJointType(jointType),
    mCollideConnected(false),
    mComponentComplete(false),
    mBodyA(nullptr),
    mBodyB(nullptr),
    mWorld(nullptr)
{
}

Box2DJoint::~Box2DJoint()
{
    if (hasJoint())
        b2DestroyJoint(mJoint);
}

Box2DBody *Box2DJoint::bodyA() const
{
    return mBodyA;
}

Box2DBody *Box2DJoint::bodyB() const
{
    return mBodyB;
}

Box2DWorld *Box2DJoint::world() const
{
    return mWorld;
}

void Box2DJoint::setCollideConnected(bool collideConnected)
{
    if (mCollideConnected == collideConnected)
        return;

    mCollideConnected = collideConnected;

    if (hasJoint())
        b2Joint_SetCollideConnected(mJoint, collideConnected);
    emit collideConnectedChanged();
}

void Box2DJoint::setBodyA(Box2DBody *bodyA)
{
    if (mBodyA == bodyA)
        return;

    disconnect(mBodyACreated);
    mBodyA = bodyA;

    if (bodyA)
        mBodyACreated = connect(bodyA, &Box2DBody::bodyCreated, this, &Box2DJoint::initialize);
    initialize();
    emit bodyAChanged();
}

void Box2DJoint::setBodyB(Box2DBody *bodyB)
{
    if (mBodyB == bodyB)
        return;

    disconnect(mBodyBCreated);
    mBodyB = bodyB;

    if (bodyB)
        mBodyBCreated = connect(bodyB, &Box2DBody::bodyCreated, this, &Box2DJoint::initialize);
    initialize();
    emit bodyBChanged();
}

void Box2DJoint::initialize()
{
    if (!mComponentComplete)
        return;

    if (hasJoint()) {
        b2DestroyJoint(mJoint);
        nullifyJoint();
    }
    if (!mBodyA || !mBodyB)
        return;
    if (B2_IS_NULL(mBodyA->body()) || B2_IS_NULL(mBodyB->body()))
        return;

    if (mBodyA->world() != mBodyB->world()) {
        qWarning() << "Joint: bodyA and bodyB are not from the same world";
        return;
    }

    if (mBodyA == mBodyB) {
        qWarning() << "Joint: bodyA and bodyB cannot be the same body";
        return;
    }

    mWorld = mBodyA->world();
    mJoint = createJoint();
    if (hasJoint()) {
        wakeBodies();
        emit created();
    }
}

void Box2DJoint::componentComplete()
{
    mComponentComplete = true;
    initialize();
}

void Box2DJoint::nullifyJoint()
{
    mJoint = {};
    mWorld = nullptr;
}

void Box2DJoint::initializeJointDef(b2JointDef &def)
{
    def.userData = this;
    def.bodyIdA = bodyA()->body();
    def.bodyIdB = bodyB()->body();
    def.collideConnected = mCollideConnected;
}

void Box2DJoint::wakeBodies() const
{
    if (hasJoint())
        b2Joint_WakeBodies(mJoint);
}

QPointF Box2DJoint::getReactionForce() const
{
    return hasJoint() ? invertY(b2Joint_GetConstraintForce(mJoint)) : QPointF();
}

float Box2DJoint::getReactionTorque() const
{
    return hasJoint() ? b2Joint_GetConstraintTorque(mJoint) : 0;
}

void Box2DAnchoredJoint::setLocalAnchorA(QPointF point)
{
    if (!mDefaultAnchorA && mAnchorA == point)
        return;
    mDefaultAnchorA = false;
    mAnchorA = point;
    if (hasJoint()) {
        auto frame = b2Joint_GetLocalFrameA(joint());
        frame.p = world()->toMeters(point);
        b2Joint_SetLocalFrameA(joint(), frame);
        wakeBodies();
    }
    emit localAnchorAChanged();
}

void Box2DAnchoredJoint::setLocalAnchorB(QPointF point)
{
    if (!mDefaultAnchorB && mAnchorB == point)
        return;
    mDefaultAnchorB = false;
    mAnchorB = point;
    if (hasJoint()) {
        auto frame = b2Joint_GetLocalFrameB(joint());
        frame.p = world()->toMeters(point);
        b2Joint_SetLocalFrameB(joint(), frame);
        wakeBodies();
    }
    emit localAnchorBChanged();
}

void Box2DAnchoredJoint::initializeFrames(b2JointDef &def, AnchorMode mode)
{
    initializeJointDef(def);
    if (mode == Origins) {
        def.localFrameA.p = world()->toMeters(mAnchorA);
        def.localFrameB.p = world()->toMeters(mAnchorB);
        return;
    }
    def.localFrameA.p = mDefaultAnchorA ? b2Body_GetLocalCenter(def.bodyIdA)
                                       : world()->toMeters(mAnchorA);
    if (!mDefaultAnchorB)
        def.localFrameB.p = world()->toMeters(mAnchorB);
    else if (mode == Centers)
        def.localFrameB.p = b2Body_GetLocalCenter(def.bodyIdB);
    else
        def.localFrameB.p = b2Body_GetLocalPoint(def.bodyIdB,
                                                 b2Body_GetWorldPoint(def.bodyIdA, def.localFrameA.p));
}

void Box2DAnchoredJoint::setReference(b2JointDef &def, bool automatic, float degrees) const
{
    // At the reference angle the two frames have the same world rotation.
    const auto offset = automatic ? b2InvMulRot(b2Body_GetRotation(def.bodyIdB),
                                                b2Body_GetRotation(def.bodyIdA))
                                  : b2MakeRot(-toRadians(degrees));
    def.localFrameB.q = b2MulRot(offset, def.localFrameA.q);
}

#include "moc_box2djoint.cpp"
