/*
 * box2dbody.cpp
 * Copyright (c) 2010-2011 Thorbjørn Lindeijer <thorbjorn@lindeijer.nl>
 * Copyright (c) 2011 Daker Fernandes Pinheiro <daker.pinheiro@openbossa.org>
 * Copyright (c) 2011 Tan Miaoqing <miaoqing.tan@nokia.com>
 * Copyright (c) 2011 Antonio Aloisio <antonio.aloisio@nokia.com>
 * Copyright (c) 2011 Alessandro Portale <alessandro.portale@nokia.com>
 * Copyright (c) 2011 Joonas Erkinheimo <joonas.erkinheimo@nokia.com>
 * Copyright (c) 2011 Antti Krats <antti.krats@digia.com>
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

#include "box2dbody.h"

#include "box2dfixture.h"
#include "box2djoint.h"
#include "box2dworld.h"
#include <QQmlInfo>
#include <QScopedValueRollback>

#include <utility>

Box2DBody::Box2DBody(QObject *parent) :
    QObject(parent),
    mWorld(nullptr),
    mTarget(nullptr),
    mComponentComplete(false),
    mTransformDirty(false),
    mCreatePending(false)
{
    mBodyDef.userData = this;
    setWorld(Box2DWorld::defaultWorld());
}

Box2DBody::~Box2DBody()
{
    destroyBody();
}

void Box2DBody::destroyBody()
{
    if (B2_IS_NULL(mBody))
        return;

    mWorld->mBodies.removeOne(this);
    const auto id = mBody;
    nullifyBody();
    b2DestroyBody(id);
}

Box2DWorld *Box2DBody::world() const
{
    return mWorld;
}

void Box2DBody::setLinearDamping(float linearDamping)
{
    if (!qIsFinite(linearDamping) || linearDamping < 0 || mBodyDef.linearDamping == linearDamping)
        return;

    mBodyDef.linearDamping = linearDamping;
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetLinearDamping(mBody, linearDamping);

    emit linearDampingChanged();
}

void Box2DBody::setAngularDamping(float angularDamping)
{
    if (!qIsFinite(angularDamping) || angularDamping < 0 || mBodyDef.angularDamping == angularDamping)
        return;

    mBodyDef.angularDamping = angularDamping;
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetAngularDamping(mBody, angularDamping);

    emit angularDampingChanged();
}

void Box2DBody::setBodyType(BodyType bodyType)
{
    if (bodyType < Static || bodyType > Dynamic || this->bodyType() == bodyType)
        return;

    mBodyDef.type = static_cast<b2BodyType>(bodyType);
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetType(mBody, mBodyDef.type);

    emit bodyTypeChanged();
}

void Box2DBody::setBullet(bool bullet)
{
    if (mBodyDef.isBullet == bullet)
        return;

    mBodyDef.isBullet = bullet;
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetBullet(mBody, bullet);

    emit bulletChanged();
}

void Box2DBody::setSleepingAllowed(bool sleepingAllowed)
{
    if (mBodyDef.enableSleep == sleepingAllowed)
        return;

    mBodyDef.enableSleep = sleepingAllowed;
    if (B2_IS_NON_NULL(mBody))
        b2Body_EnableSleeping(mBody, sleepingAllowed);

    emit sleepingAllowedChanged();
}

void Box2DBody::setFixedX(bool value)
{
    if (fixedX() == value)
        return;
    mBodyDef.motionLocks.linearX = value;
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetMotionLocks(mBody, mBodyDef.motionLocks);
    emit fixedXChanged();
}

void Box2DBody::setFixedY(bool value)
{
    if (fixedY() == value)
        return;
    mBodyDef.motionLocks.linearY = value;
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetMotionLocks(mBody, mBodyDef.motionLocks);
    emit fixedYChanged();
}

void Box2DBody::setSleepThreshold(float value)
{
    if (!qIsFinite(value) || value < 0 || sleepThreshold() == value)
        return;
    mBodyDef.sleepThreshold = value;
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetSleepThreshold(mBody, value);
    emit sleepThresholdChanged();
}

void Box2DBody::setSafetyFactor(float value)
{
    if (!qIsFinite(value) || value < 0 || safetyFactor() == value)
        return;
    mBodyDef.safetyFactor = value;
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetSafetyFactor(mBody, value);
    emit safetyFactorChanged();
}

void Box2DBody::setEnableContactRecycling(bool value)
{
    if (enableContactRecycling() == value)
        return;
    mBodyDef.enableContactRecycling = value;
    if (B2_IS_NON_NULL(mBody))
        b2Body_EnableContactRecycling(mBody, value);
    emit enableContactRecyclingChanged();
}

void Box2DBody::setAllowFastRotation(bool value)
{
    if (allowFastRotation() == value)
        return;
    if (B2_IS_NON_NULL(mBody)) {
        qmlWarning(this) << "Set allowFastRotation before creating the body";
        return;
    }
    mBodyDef.allowFastRotation = value;
    emit allowFastRotationChanged();
}

void Box2DBody::applyLinearImpulseToCenter(QPointF impulse, bool wake)
{
    if (B2_IS_NON_NULL(mBody) && b2IsValidVec2(invertY(impulse)))
        b2Body_ApplyLinearImpulseToCenter(mBody, invertY(impulse), wake);
}

void Box2DBody::clearForces()
{
    if (B2_IS_NON_NULL(mBody))
        b2Body_ClearForces(mBody);
}

void Box2DBody::wakeTouching()
{
    if (B2_IS_NON_NULL(mBody))
        b2Body_WakeTouching(mBody);
}

void Box2DBody::setTargetTransform(QPointF position, float angle, float timeStep, bool wake)
{
    if (B2_IS_NULL(mBody) || !qIsFinite(angle) || !qIsFinite(timeStep) || timeStep <= 0)
        return;
    const b2WorldTransform target = {mWorld->toPosition(position), b2MakeRot(toRadians(angle))};
    if (b2IsValidWorldTransform(target))
        b2Body_SetTargetTransform(mBody, target, timeStep, wake);
}

QRectF Box2DBody::getBounds() const
{
    if (B2_IS_NULL(mBody))
        return {};
    const auto bounds = b2Body_ComputeBounds(mBody);
    return QRectF(mWorld->toPixels(bounds.lowerBound), mWorld->toPixels(bounds.upperBound)).normalized();
}

void Box2DBody::setMassData(float mass, QPointF center, float inertia)
{
    if (B2_IS_NULL(mBody) || !qIsFinite(mass) || mass < 0 || !qIsFinite(inertia) || inertia < 0)
        return;
    const auto localCenter = mWorld->toMeters(center);
    if (b2IsValidVec2(localCenter))
        b2Body_SetMassData(mBody, {mass, localCenter, inertia});
}

void Box2DBody::setFixedRotation(bool fixedRotation)
{
    if (mBodyDef.motionLocks.angularZ == fixedRotation)
        return;

    mBodyDef.motionLocks.angularZ = fixedRotation;
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetMotionLocks(mBody, mBodyDef.motionLocks);

    emit fixedRotationChanged();
}

void Box2DBody::setEnabled(bool enabled)
{
    if (mBodyDef.isEnabled == enabled)
        return;

    mBodyDef.isEnabled = enabled;
    if (B2_IS_NON_NULL(mBody)) {
        if (enabled)
            b2Body_Enable(mBody);
        else
            b2Body_Disable(mBody);
    }
}

bool Box2DBody::isAwake() const
{
    return B2_IS_NON_NULL(mBody) ? b2Body_IsAwake(mBody) : mBodyDef.isAwake;
}

void Box2DBody::setAwake(bool awake)
{
    mBodyDef.isAwake = awake;
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetAwake(mBody, awake);
}

QPointF Box2DBody::linearVelocity() const
{
    if (B2_IS_NON_NULL(mBody))
        return invertY(b2Body_GetLinearVelocity(mBody));
    return invertY(mBodyDef.linearVelocity);
}

void Box2DBody::setLinearVelocity(const QPointF &velocity)
{
    if (!b2IsValidVec2(invertY(velocity)) || linearVelocity() == velocity)
        return;

    mBodyDef.linearVelocity = invertY(velocity);
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetLinearVelocity(mBody, mBodyDef.linearVelocity);

    emit linearVelocityChanged();
}

float Box2DBody::angularVelocity() const
{
    if (B2_IS_NON_NULL(mBody))
        return toDegrees(b2Body_GetAngularVelocity(mBody));
    return toDegrees(mBodyDef.angularVelocity);
}

void Box2DBody::setAngularVelocity(float velocity)
{
    if (!qIsFinite(velocity) || angularVelocity() == velocity)
        return;

    mBodyDef.angularVelocity = toRadians(velocity);
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetAngularVelocity(mBody, mBodyDef.angularVelocity);

    emit angularVelocityChanged();
}

void Box2DBody::setGravityScale(float gravityScale)
{
    if (!qIsFinite(gravityScale) || mBodyDef.gravityScale == gravityScale)
        return;

    mBodyDef.gravityScale = gravityScale;
    if (B2_IS_NON_NULL(mBody))
        b2Body_SetGravityScale(mBody, gravityScale);

    emit gravityScaleChanged();
}

QQmlListProperty<Box2DFixture> Box2DBody::fixtures()
{
    return QQmlListProperty<Box2DFixture>(this, nullptr,
                                          &Box2DBody::append_fixture,
                                          &Box2DBody::count_fixture,
                                          &Box2DBody::at_fixture,
                                          nullptr);
}

void Box2DBody::append_fixture(QQmlListProperty<Box2DFixture> *list,
                               Box2DFixture *fixture)
{
    Box2DBody *body = static_cast<Box2DBody*>(list->object);
    body->addFixture(fixture);
}

QList<Box2DFixture*>::size_type Box2DBody::count_fixture(QQmlListProperty<Box2DFixture> *list)
{
    Box2DBody *body = static_cast<Box2DBody*>(list->object);
    return body->mFixtures.length();
}

Box2DFixture *Box2DBody::at_fixture(QQmlListProperty<Box2DFixture> *list, QList<Box2DFixture*>::size_type index)
{
    Box2DBody *body = static_cast<Box2DBody*>(list->object);
    return body->mFixtures.at(index);
}

QPointF Box2DBody::originOffset() const
{
    Q_ASSERT(mTarget);

    QPointF origin = -mTarget->transformOriginPoint();
    qreal c = mBodyDef.rotation.c;
    qreal s = -mBodyDef.rotation.s;

    return QPointF(origin.x() * c - origin.y() * s - origin.x(),
                   origin.x() * s + origin.y() * c - origin.y());
}

void Box2DBody::addFixture(Box2DFixture *fixture)
{
    if (!fixture || mFixtures.contains(fixture))
        return;
    if (fixture->getBody() && fixture->getBody() != this) {
        qWarning() << "A fixture can only belong to one body";
        return;
    }

    mFixtures.append(fixture);
    connect(fixture, &QObject::destroyed, this, [this] {
        mFixtures.removeAll(nullptr);
    });
    fixture->initialize(this);
}

void Box2DBody::nullifyBody()
{
    // Box2D destroys all attached joints and shapes with the body.
    QList<b2JointId> joints(b2Body_GetJointCount(mBody));
    const int count = b2Body_GetJoints(mBody, joints.data(), joints.size());
    for (int i = 0; i < count; ++i)
        static_cast<Box2DJoint *>(b2Joint_GetUserData(joints[i]))->nullifyJoint();

    mBody = {};
    for (Box2DFixture *fixture : std::as_const(mFixtures))
        fixture->nullifyFixture();
}

void Box2DBody::createBody()
{
    if (!mWorld || B2_IS_NULL(mWorld->world()))
        return;

    if (!mComponentComplete) {
        // When components are created dynamically, they get their parent
        // assigned before they have been completely initialized. In that case
        // we need to delay initialization.
        mCreatePending = true;
        return;
    }

    if (!mTarget)
        setTarget(qobject_cast<QQuickItem *>(parent()));
    if (!mWorld || B2_IS_NON_NULL(mBody))
        return;

    if (mTarget) {
        mBodyDef.rotation = b2MakeRot(toRadians(mTarget->rotation()));
        mBodyDef.position = mWorld->toPosition(
                    mTarget->transformOrigin() == QQuickItem::TopLeft ?
                        mTarget->position() :
                        mTarget->position() + originOffset());
    }

    mBody = b2CreateBody(mWorld->world(), &mBodyDef);
    if (B2_IS_NULL(mBody))
        return;

    mWorld->mBodies.append(this);
    mCreatePending = false;
    mTransformDirty = false;
    for (Box2DFixture *fixture : std::as_const(mFixtures))
        fixture->recreateFixture();
    emit bodyCreated();
}

/**
 * Synchronizes the state of this body with the internal Box2D state.
 */
void Box2DBody::synchronize(b2WorldTransform transform)
{
    // A previous move handler may already have teleported this item.
    if (transformDirty())
        return;

    const auto previous = mBodyDef.rotation;
    mBodyDef.rotation = transform.q;
    mBodyDef.position = transform.p;
    if (!mTarget)
        return;

    // Keep continuous QML rotations when Box2D crosses the angle wrap.
    QScopedValueRollback synchronizing(mSynchronizing, true);
    const auto id = mBody;
    const float delta = b2RelativeAngle(previous, transform.q);
    if (delta != 0)
        mTarget->setRotation(mTarget->rotation() + toDegrees(delta));

    if (!mTarget || !B2_ID_EQUALS(id, mBody))
        return;

    const QPointF position = mWorld->toPixels(transform.p) - originOffset();
    if (position != mTarget->position()) {
        mTarget->setPosition(position);
        mSynchronizing = false;
        emit positionChanged();
    }
}

void Box2DBody::classBegin()
{
}

void Box2DBody::componentComplete()
{
    mComponentComplete = true;

    if (mCreatePending)
        createBody();
}

void Box2DBody::setWorld(Box2DWorld *world)
{
    if (mWorld == world)
        return;

    if (mWorld)
        disconnect(mWorld, &Box2DWorld::pixelsPerMeterChanged, this, &Box2DBody::onWorldPixelsPerMeterChanged);
    if (world)
        connect(world, &Box2DWorld::pixelsPerMeterChanged, this, &Box2DBody::onWorldPixelsPerMeterChanged);

    destroyBody();
    mWorld = world;
    createBody();
    emit worldChanged();
}

void Box2DBody::setTarget(QQuickItem *target)
{
    if (mTarget == target)
        return;

    if (mTarget) {
        disconnect(mTarget, &QQuickItem::xChanged, this, &Box2DBody::markTransformDirty);
        disconnect(mTarget, &QQuickItem::yChanged, this, &Box2DBody::markTransformDirty);
        disconnect(mTarget, &QQuickItem::rotationChanged, this, &Box2DBody::markTransformDirty);
    }

    mTarget = target;
    mTransformDirty = target != nullptr;

    if (target) {
        connect(target, &QQuickItem::xChanged, this, &Box2DBody::markTransformDirty);
        connect(target, &QQuickItem::yChanged, this, &Box2DBody::markTransformDirty);
        connect(target, &QQuickItem::rotationChanged, this, &Box2DBody::markTransformDirty);
    }

    emit targetChanged();
}

void Box2DBody::updateTransform()
{
    Q_ASSERT(mTarget);
    Q_ASSERT(B2_IS_NON_NULL(mBody));
    Q_ASSERT(mTransformDirty);

    mBodyDef.rotation = b2MakeRot(toRadians(mTarget->rotation()));
    mBodyDef.position = mWorld->toPosition(
                mTarget->transformOrigin() == QQuickItem::TopLeft ?
                    mTarget->position() :
                    mTarget->position() + originOffset());

    b2Body_SetTransform(mBody, mBodyDef.position, mBodyDef.rotation);
    mTransformDirty = false;
}

void Box2DBody::applyLinearImpulse(const QPointF &impulse,
                                   const QPointF &point)
{
    if (B2_IS_NON_NULL(mBody))
        b2Body_ApplyLinearImpulse(mBody, invertY(impulse), mWorld->toPosition(point), true);
}

void Box2DBody::applyAngularImpulse(qreal impulse)
{
    if (B2_IS_NON_NULL(mBody))
        b2Body_ApplyAngularImpulse(mBody, impulse, true);
}

void Box2DBody::applyTorque(qreal torque)
{
    if (B2_IS_NON_NULL(mBody))
        b2Body_ApplyTorque(mBody, torque, true);
}

QPointF Box2DBody::getWorldCenter() const
{
    if (B2_IS_NON_NULL(mBody))
        return mWorld->toPixels(b2Body_GetWorldCenter(mBody));
    return QPointF();
}

QPointF Box2DBody::getLocalCenter() const
{
    if (B2_IS_NON_NULL(mBody))
        return mWorld->toPixels(b2Body_GetLocalCenter(mBody));
    return QPointF();
}

void Box2DBody::applyForce(const QPointF &force, const QPointF &point)
{
    if (B2_IS_NON_NULL(mBody))
        b2Body_ApplyForce(mBody, invertY(force), mWorld->toPosition(point), true);
}

void Box2DBody::applyForceToCenter(const QPointF &force)
{
    if (B2_IS_NON_NULL(mBody))
        b2Body_ApplyForceToCenter(mBody, invertY(force), true);
}

float Box2DBody::getMass() const
{
    return B2_IS_NON_NULL(mBody) ? b2Body_GetMass(mBody) : 0.0;
}

void Box2DBody::resetMassData()
{
    if (B2_IS_NON_NULL(mBody))
        b2Body_UpdateMassFromShapes(mBody);
}

float Box2DBody::getInertia() const
{
    return B2_IS_NON_NULL(mBody) ? b2Body_GetRotationalInertia(mBody) : 0.0;
}

QPointF Box2DBody::toWorldPoint(const QPointF &localPoint) const
{
    if (B2_IS_NON_NULL(mBody))
        return mWorld->toPixels(b2Body_GetWorldPoint(mBody, mWorld->toMeters(localPoint)));
    return QPointF();
}

QPointF Box2DBody::toWorldVector(const QPointF &localVector) const
{
    if (B2_IS_NON_NULL(mBody))
        return mWorld->toPixels(b2Body_GetWorldVector(mBody, mWorld->toMeters(localVector)));
    return QPointF();
}

QPointF Box2DBody::toLocalPoint(const QPointF &worldPoint) const
{
    if (B2_IS_NON_NULL(mBody))
        return mWorld->toPixels(b2Body_GetLocalPoint(mBody, mWorld->toPosition(worldPoint)));
    return QPointF();
}

QPointF Box2DBody::toLocalVector(const QPointF &worldVector) const
{
    if (B2_IS_NON_NULL(mBody))
        return mWorld->toPixels(b2Body_GetLocalVector(mBody, mWorld->toMeters(worldVector)));
    return QPointF();
}

QPointF Box2DBody::getLinearVelocityFromWorldPoint(const QPointF &point) const
{
    if (B2_IS_NON_NULL(mBody))
        return invertY(b2Body_GetWorldPointVelocity(mBody, mWorld->toPosition(point)));
    return QPointF();
}

QPointF Box2DBody::getLinearVelocityFromLocalPoint(const QPointF &point) const
{
    if (B2_IS_NON_NULL(mBody))
        return invertY(b2Body_GetLocalPointVelocity(mBody, mWorld->toMeters(point)));
    return QPointF();
}

void Box2DBody::markTransformDirty()
{
    if (!mSynchronizing)
        mTransformDirty = true;
}

void Box2DBody::onWorldPixelsPerMeterChanged()
{
    if (B2_IS_NON_NULL(mBody)) {
        for (Box2DFixture *fixture : std::as_const(mFixtures))
            fixture->recreateFixture();
        if (mTarget) {
            mTransformDirty = true;
            updateTransform();
        }
    }
}

#include "moc_box2dbody.cpp"
