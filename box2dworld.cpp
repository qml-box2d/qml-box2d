/*
 * box2dworld.cpp
 * Copyright (c) 2010-2011 Thorbjørn Lindeijer <thorbjorn@lindeijer.nl>
 * Copyright (c) 2011 Joonas Erkinheimo <joonas.erkinheimo@nokia.com>
 * Copyright (c) 2012 Adriano Rezende <atdrez@gmail.com>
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

#include "box2dworld.h"

#include "box2dbody.h"
#include "box2dfixture.h"
#include "box2draycast.h"
#include "box2djoint.h"

#include <QElapsedTimer>
#include <QScopedValueRollback>
#include <utility>

StepDriver::StepDriver(Box2DWorld *world)
    : QAbstractAnimation(world)
    , mWorld(world)
{
    setLoopCount(-1); // loop forever
}

int StepDriver::duration() const
{
    return 1000;
}

void StepDriver::updateCurrentTime(int)
{
    mWorld->step();
}

namespace {
struct ContactEvent
{
    enum Type { Begin, End, Hit };
    Type type;
    b2ShapeId a;
    b2ShapeId b;
    QPointF point = {};
    QPointF normal = {};
    float speed = 0;
};

QList<ContactEvent> contactEvents(const Box2DWorld &world)
{
    QList<ContactEvent> events;
    const auto contacts = b2World_GetContactEvents(world.world());
    const auto sensors = b2World_GetSensorEvents(world.world());
    events.reserve(contacts.beginCount + contacts.endCount + contacts.hitCount
                   + sensors.beginCount + sensors.endCount);
    for (int i = 0; i < contacts.beginCount; ++i) {
        const auto &e = contacts.beginEvents[i];
        events.append({ContactEvent::Begin, e.shapeIdA, e.shapeIdB});
    }
    for (int i = 0; i < contacts.endCount; ++i) {
        const auto &e = contacts.endEvents[i];
        events.append({ContactEvent::End, e.shapeIdA, e.shapeIdB});
    }
    for (int i = 0; i < contacts.hitCount; ++i) {
        const auto &e = contacts.hitEvents[i];
        events.append({ContactEvent::Hit, e.shapeIdA, e.shapeIdB,
                       world.toPixels(e.point), invertY(e.normal), e.approachSpeed});
    }
    for (int i = 0; i < sensors.beginCount; ++i) {
        const auto &e = sensors.beginEvents[i];
        events.append({ContactEvent::Begin, e.sensorShapeId, e.visitorShapeId});
    }
    for (int i = 0; i < sensors.endCount; ++i) {
        const auto &e = sensors.endEvents[i];
        events.append({ContactEvent::End, e.sensorShapeId, e.visitorShapeId});
    }
    return events;
}

void deliver(const ContactEvent &event, bool reverse)
{
    // End events can refer to destroyed shapes. A handler can also replace
    // either fixture before the other participant receives the same event.
    auto *a = toBox2DFixture(reverse ? event.b : event.a);
    auto *b = toBox2DFixture(reverse ? event.a : event.b);
    if (!a || !b)
        return;

    switch (event.type) {
    case ContactEvent::Begin: emit a->beginContact(b); break;
    case ContactEvent::End: emit a->endContact(b); break;
    case ContactEvent::Hit:
        emit a->hit(b, event.point, reverse ? -event.normal : event.normal, event.speed);
        break;
    }
}

b2WorldId createWorld()
{
    auto def = b2DefaultWorldDef();
    def.gravity = {0, -10};
    return b2CreateWorld(&def);
}
} // namespace

static QPointer<Box2DWorld> mDefaultWorld;

Box2DWorld::Box2DWorld(QObject *parent) :
    QObject(parent),
    mWorld(createWorld()),
    mTimeStep(1.0f / 60.0f),
    mSubStepCount(4),
    mComponentComplete(false),
    mIsRunning(true),
    mStepDriver(new StepDriver(this)),
    mProfile(new Box2DProfile(this)),
    mEnableContactEvents(true),
    mPixelsPerMeter(32.0f)
{
    if (B2_IS_NULL(mWorld)) {
        mIsRunning = false;
        qWarning() << "World: Box2D world limit reached";
        return;
    }
    if (!mDefaultWorld)
        mDefaultWorld = this;
}

Box2DWorld::~Box2DWorld()
{
    for (Box2DBody *body : std::as_const(mBodies)) {
        if (body)
            body->nullifyBody();
    }
    if (B2_IS_NON_NULL(mWorld))
        b2DestroyWorld(mWorld);
}

void Box2DWorld::setTimeStep(float timeStep)
{
    if (timeStep > 0 && qIsFinite(timeStep) && mTimeStep != timeStep) {
        mTimeStep = timeStep;
        emit timeStepChanged();
    }
}

void Box2DWorld::setRunning(bool running)
{
    if (B2_IS_NULL(mWorld) || mIsRunning == running)
        return;

    mIsRunning = running;
    emit runningChanged();

    if (mComponentComplete) {
        if (running)
            mStepDriver->start();
        else
            mStepDriver->stop();
    }
}

void Box2DWorld::setSubStepCount(int count)
{
    if (count > 0 && mSubStepCount != count) {
        mSubStepCount = count;
        emit subStepCountChanged();
    }
}

QPointF Box2DWorld::gravity() const
{
    return B2_IS_NON_NULL(mWorld) ? invertY(b2World_GetGravity(mWorld)) : QPointF();
}

void Box2DWorld::setGravity(const QPointF &gravity)
{
    if (B2_IS_NULL(mWorld) || !b2IsValidVec2(invertY(gravity)) || this->gravity() == gravity)
        return;

    b2World_SetGravity(mWorld, invertY(gravity));
    emit gravityChanged();
}

void Box2DWorld::setEnableContactEvents(bool enableContactEvents)
{
    if (enableContactEvents == mEnableContactEvents)
        return;
    mEnableContactEvents = enableContactEvents;

    emit enableContactEventsChanged();
}

void Box2DWorld::setPixelsPerMeter(float pixelsPerMeter)
{
    if (!qIsFinite(pixelsPerMeter) || pixelsPerMeter <= 0.0f) {
        qWarning("World: pixelsPerMeter must be > 0.0f");
        return;
    }

    if (mPixelsPerMeter != pixelsPerMeter) {
        mPixelsPerMeter = pixelsPerMeter;
        emit pixelsPerMeterChanged();
    }
}

void Box2DWorld::classBegin()
{
}

void Box2DWorld::componentComplete()
{
    mComponentComplete = true;

    if (mIsRunning)
        mStepDriver->start();
}

void Box2DWorld::step()
{
    if (mStepping || B2_IS_NULL(mWorld))
        return;
    QScopedValueRollback stepping(mStepping, true);
    for (Box2DBody *body : std::as_const(mBodies)) {
        if (body && body->transformDirty() && body->isEnabled())
            body->updateTransform();
    }
    b2World_Step(mWorld, mTimeStep, mSubStepCount);
    mProfile->mProfile = b2World_GetProfile(mWorld);

    // All Box2D event arrays are transient. Snapshot them before calling QML.
    QElapsedTimer timer;
    timer.start();
    const auto events = mEnableContactEvents ? contactEvents(*this) : QList<ContactEvent>();
    const auto joints = b2World_GetJointEvents(mWorld);
    QList<b2JointId> overloaded;
    overloaded.reserve(joints.count);
    for (int i = 0; i < joints.count; ++i)
        overloaded.append(joints.jointEvents[i].jointId);

    const auto bodies = b2World_GetBodyEvents(mWorld);
    QList<b2BodyMoveEvent> moves;
    moves.reserve(bodies.moveCount);
    for (int i = 0; i < bodies.moveCount; ++i)
        moves.append(bodies.moveEvents[i]);

    for (const auto &move : std::as_const(moves)) {
        if (b2Body_IsValid(move.bodyId))
            static_cast<Box2DBody *>(move.userData)->synchronize(move.transform);
    }
    mProfile->mSynchronize = timer.nsecsElapsed() / 1e6;
    timer.restart();
    for (const auto &event : events) {
        if (!mEnableContactEvents)
            break;
        deliver(event, false);
        if (mEnableContactEvents)
            deliver(event, true);
    }
    for (auto id : std::as_const(overloaded)) {
        if (b2Joint_IsValid(id))
            emit static_cast<Box2DJoint *>(b2Joint_GetUserData(id))->thresholdExceeded();
    }
    mProfile->mEmitSignals = timer.nsecsElapsed() / 1e6;
    emit mProfile->changed();
    emit stepped();
}

void Box2DWorld::rayCast(Box2DRayCast *rayCast,
                         const QPointF &point1,
                         const QPointF &point2)
{
    if (B2_IS_NON_NULL(mWorld) && rayCast && point1 != point2)
        rayCast->cast(*this, toMeters(point1), toMeters(point2 - point1));
}

Box2DWorld *Box2DWorld::defaultWorld()
{
    return mDefaultWorld;
}
