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
#include "box2dreplay.h"
#include "box2djoint.h"

#include <QElapsedTimer>
#include <QQmlInfo>
#include <QScopedValueRollback>
#include <limits>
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
    b2ContactId contactId = {};
    QPointF point = {};
    b2Vec2 normal = {};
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
        events.append({ContactEvent::Begin, e.shapeIdA, e.shapeIdB, e.contactId});
    }
    for (int i = 0; i < contacts.endCount; ++i) {
        const auto &e = contacts.endEvents[i];
        events.append({ContactEvent::End, e.shapeIdA, e.shapeIdB, e.contactId});
    }
    for (int i = 0; i < contacts.hitCount; ++i) {
        const auto &e = contacts.hitEvents[i];
        events.append({ContactEvent::Hit, e.shapeIdA, e.shapeIdB, e.contactId,
                       world.toPixels(e.point), e.normal, e.approachSpeed});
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

void deliver(Box2DWorld *world, const ContactEvent &event, bool reverse)
{
    // End events can refer to destroyed shapes. A handler can also replace
    // either fixture before the other participant receives the same event.
    auto *a = toBox2DFixture(reverse ? event.b : event.a);
    auto *b = toBox2DFixture(reverse ? event.a : event.b);
    if (!a || !b)
        return;

    const Box2DContact contact(world, event.contactId, reverse);
    switch (event.type) {
    case ContactEvent::Begin: emit a->beginContact(b, contact); break;
    case ContactEvent::End: emit a->endContact(b, contact); break;
    case ContactEvent::Hit: {
        const auto normal = invertY(event.normal);
        emit a->hit(b, event.point, reverse ? -normal : normal, event.speed, contact);
        break;
    }
    }
}
} // namespace

static QPointer<Box2DWorld> mDefaultWorld;

Box2DWorld::Box2DWorld(QObject *parent) :
    QObject(parent),
    mWorld(b2CreateWorld(&mWorldDef)),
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
    if (mRecording) {
        b2World_StopRecording(mWorld);
        b2DestroyRecording(mRecording);
    }
    for (Box2DBody *body : std::as_const(mBodies)) {
        if (body)
            body->nullifyBody();
    }
    if (B2_IS_NON_NULL(mWorld))
        b2DestroyWorld(mWorld);
}

void Box2DWorld::setEnableSleeping(bool value)
{
    if (B2_IS_NULL(mWorld) || enableSleeping() == value)
        return;
    mWorldDef.enableSleep = value;
    b2World_EnableSleeping(mWorld, value);
    emit enableSleepingChanged();
}

void Box2DWorld::setEnableContinuous(bool value)
{
    if (B2_IS_NULL(mWorld) || enableContinuous() == value)
        return;
    mWorldDef.enableContinuous = value;
    b2World_EnableContinuous(mWorld, value);
    emit enableContinuousChanged();
}

void Box2DWorld::setEnableRestitutionPropagation(bool value)
{
    if (B2_IS_NULL(mWorld) || enableRestitutionPropagation() == value)
        return;
    mWorldDef.enableRestitutionPropagation = value;
    b2World_EnableRestitutionPropagation(mWorld, value);
    emit enableRestitutionPropagationChanged();
}

void Box2DWorld::setRestitutionIterations(int value)
{
    if (B2_IS_NULL(mWorld) || value < 0 || value > B2_MAX_RESTITUTION_ITERATIONS || restitutionIterations() == value)
        return;
    mWorldDef.restitutionIterations = value;
    b2World_SetRestitutionIterations(mWorld, value);
    emit restitutionIterationsChanged();
}

void Box2DWorld::setRestitutionThreshold(float value)
{
    if (B2_IS_NULL(mWorld) || !qIsFinite(value) || value < 0 || restitutionThreshold() == value)
        return;
    mWorldDef.restitutionThreshold = value;
    b2World_SetRestitutionThreshold(mWorld, value);
    emit restitutionThresholdChanged();
}

void Box2DWorld::setHitEventThreshold(float value)
{
    if (B2_IS_NULL(mWorld) || !qIsFinite(value) || value < 0 || hitEventThreshold() == value)
        return;
    mWorldDef.hitEventThreshold = value;
    b2World_SetHitEventThreshold(mWorld, value);
    emit hitEventThresholdChanged();
}

void Box2DWorld::setMaxLinearSpeed(float value)
{
    if (B2_IS_NULL(mWorld) || !qIsFinite(value) || value <= 0 || maxLinearSpeed() == value)
        return;
    mWorldDef.maximumLinearSpeed = value;
    b2World_SetMaxLinearSpeed(mWorld, value);
    emit maxLinearSpeedChanged();
}

void Box2DWorld::setContactHertz(float value)
{
    if (B2_IS_NULL(mWorld) || !qIsFinite(value) || value < 0 || contactHertz() == value)
        return;
    mWorldDef.contactHertz = value;
    b2World_SetContactTuning(mWorld, mWorldDef.contactHertz, mWorldDef.contactDampingRatio,
                             mWorldDef.contactSpeed);
    emit contactHertzChanged();
}

void Box2DWorld::setContactDampingRatio(float value)
{
    if (B2_IS_NULL(mWorld) || !qIsFinite(value) || value < 0 || contactDampingRatio() == value)
        return;
    mWorldDef.contactDampingRatio = value;
    b2World_SetContactTuning(mWorld, mWorldDef.contactHertz, mWorldDef.contactDampingRatio,
                             mWorldDef.contactSpeed);
    emit contactDampingRatioChanged();
}

void Box2DWorld::setContactSpeed(float value)
{
    if (B2_IS_NULL(mWorld) || !qIsFinite(value) || value < 0 || contactSpeed() == value)
        return;
    mWorldDef.contactSpeed = value;
    b2World_SetContactTuning(mWorld, mWorldDef.contactHertz, mWorldDef.contactDampingRatio,
                             mWorldDef.contactSpeed);
    emit contactSpeedChanged();
}

void Box2DWorld::setEnableWarmStarting(bool value)
{
    if (B2_IS_NULL(mWorld) || enableWarmStarting() == value)
        return;
    b2World_EnableWarmStarting(mWorld, value);
    emit enableWarmStartingChanged();
}

void Box2DWorld::setContactRecycleDistance(float value)
{
    if (B2_IS_NULL(mWorld) || !qIsFinite(value) || value < 0 || contactRecycleDistance() == value)
        return;
    b2World_SetContactRecycleDistance(mWorld, value);
    emit contactRecycleDistanceChanged();
}

void Box2DWorld::setWorkerCount(int value)
{
    if (B2_IS_NULL(mWorld) || value < 1 || value > B2_MAX_WORKERS || workerCount() == value)
        return;
    if (!mBodies.isEmpty() || mStepping || mRecording) {
        qmlWarning(this) << "Set workerCount before recording or creating bodies";
        return;
    }

    // Box2D creates its built-in task scheduler only at world creation.
    const bool warmStarting = enableWarmStarting();
    const float recycleDistance = contactRecycleDistance();
    b2DestroyWorld(mWorld);
    mWorldDef.workerCount = value;
    mWorld = b2CreateWorld(&mWorldDef);
    b2World_EnableWarmStarting(mWorld, warmStarting);
    b2World_SetContactRecycleDistance(mWorld, recycleDistance);
    emit workerCountChanged();
}

QVariantMap Box2DWorld::getCounters() const
{
    if (B2_IS_NULL(mWorld))
        return {};
    const auto counts = b2World_GetCounters(mWorld);
    QVariantList colors;
    for (int count : counts.colorCounts)
        colors.append(count);
    return {
        {QStringLiteral("byteCount"), double(counts.byteCount)},
        {QStringLiteral("awakeBodyCount"), b2World_GetAwakeBodyCount(mWorld)},
        {QStringLiteral("bodyCount"), counts.bodyCount},
        {QStringLiteral("shapeCount"), counts.shapeCount},
        {QStringLiteral("contactCount"), counts.contactCount},
        {QStringLiteral("jointCount"), counts.jointCount},
        {QStringLiteral("islandCount"), counts.islandCount},
        {QStringLiteral("stackUsed"), counts.stackUsed},
        {QStringLiteral("staticTreeHeight"), counts.staticTreeHeight},
        {QStringLiteral("treeHeight"), counts.treeHeight},
        {QStringLiteral("taskCount"), counts.taskCount},
        {QStringLiteral("awakeContactCount"), counts.awakeContactCount},
        {QStringLiteral("recycledContactCount"), counts.recycledContactCount},
        {QStringLiteral("colorCounts"), colors}
    };
}

QString Box2DWorld::getStateHash() const
{
    return B2_IS_NON_NULL(mWorld) ? QString::number(b2World_GetStateHash(mWorld), 16) : QString();
}

QRectF Box2DWorld::getBounds() const
{
    if (B2_IS_NULL(mWorld) || mBodies.isEmpty())
        return {};
    const auto bounds = b2World_GetBounds(mWorld);
    return QRectF(toPixels(bounds.lowerBound), toPixels(bounds.upperBound)).normalized();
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

    mWorldDef.gravity = invertY(gravity);
    b2World_SetGravity(mWorld, mWorldDef.gravity);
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

void Box2DWorld::startRecording()
{
    if (mRecording || B2_IS_NULL(mWorld))
        return;
    mRecording = b2CreateRecording(0);
    if (mRecording) {
        b2World_StartRecording(mWorld, mRecording);
        emit recordingChanged();
    }
}

Box2DReplay *Box2DWorld::stopRecording()
{
    if (!mRecording)
        return nullptr;
    b2World_StopRecording(mWorld);
    QByteArray data(reinterpret_cast<const char *>(b2Recording_GetData(mRecording)),
                    b2Recording_GetSize(mRecording));
    b2DestroyRecording(std::exchange(mRecording, nullptr));
    auto *result = new Box2DReplay(*this, std::move(data), false);
    if (B2_IS_NULL(result->world())) {
        delete result;
        result = nullptr;
    }
    emit recordingChanged();
    return result;
}

Box2DReplay *Box2DWorld::snapshot() const
{
    if (B2_IS_NULL(mWorld))
        return nullptr;
    const int size = b2World_GetSnapshot(mWorld, nullptr, 0);
    QByteArray data(size, Qt::Uninitialized);
    if (!size || b2World_GetSnapshot(mWorld, reinterpret_cast<uint8_t *>(data.data()), size) != size)
        return nullptr;
    auto *result = new Box2DReplay(*this, std::move(data), true);
    if (B2_IS_NULL(result->world())) {
        delete result;
        return nullptr;
    }
    return result;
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
        deliver(this, event, false);
        if (mEnableContactEvents)
            deliver(this, event, true);
    }
    for (auto id : std::as_const(overloaded)) {
        if (b2Joint_IsValid(id))
            emit static_cast<Box2DJoint *>(b2Joint_GetUserData(id))->thresholdExceeded();
    }
    mProfile->mEmitSignals = timer.nsecsElapsed() / 1e6;
    emit mProfile->changed();
    emit stepped();
}

namespace {
b2QueryFilter queryFilter(const QVariantMap &options)
{
    auto filter = b2DefaultQueryFilter();
    // Accept hexadecimal strings so QML can address all 64 bits exactly.
    auto read = [&options](const QString &key, uint64_t &bits) {
        const auto it = options.constFind(key);
        if (it == options.cend())
            return;
        bool ok;
        bits = it->typeId() == QMetaType::QString ? it->toString().toULongLong(&ok, 0)
                                                  : it->toULongLong(&ok);
        if (!ok)
            bits = 0;
    };
    read(QStringLiteral("categoryBits"), filter.categoryBits);
    read(QStringLiteral("maskBits"), filter.maskBits);
    return filter;
}

bool collectFixture(b2ShapeId shape, void *context)
{
    auto &result = *static_cast<QList<Box2DFixture *> *>(context);
    auto *fixture = toBox2DFixture(shape);
    if (fixture && !result.contains(fixture))
        result.append(fixture);
    return true;
}

b2ShapeProxy makeProxy(const Box2DWorld &world, const QVariantList &points, float radius)
{
    if (points.isEmpty() || points.size() > B2_MAX_POLYGON_VERTICES || !qIsFinite(radius) || radius < 0)
        return {};
    b2Vec2 vertices[B2_MAX_POLYGON_VERTICES];
    for (int i = 0; i < points.size(); ++i) {
        if (!points.at(i).canConvert<QPointF>())
            return {};
        vertices[i] = world.toMeters(points.at(i).toPointF());
        if (!b2IsValidVec2(vertices[i]))
            return {};
    }
    return b2MakeProxy(vertices, points.size(), world.toMeters(radius));
}
} // namespace

void Box2DWorld::rayCast(Box2DRayCast *rayCast, const QPointF &point1, const QPointF &point2)
{
    if (B2_IS_NON_NULL(mWorld) && rayCast && point1 != point2
        && b2IsValidPos(toPosition(point1)) && b2IsValidVec2(toMeters(point2 - point1))) {
        rayCast->cast(*this, toPosition(point1), toMeters(point2 - point1), queryFilter(rayCast->filter));
    }
}

QVariantMap Box2DWorld::rayCastClosest(QPointF from, QPointF to, QVariantMap filter) const
{
    if (B2_IS_NULL(mWorld) || from == to || !b2IsValidPos(toPosition(from)) || !b2IsValidVec2(toMeters(to - from)))
        return {};
    const auto hit = b2World_CastRayClosest(mWorld, toPosition(from), toMeters(to - from), queryFilter(filter));
    if (!hit.hit)
        return {};
    return {
        {QStringLiteral("fixture"), QVariant::fromValue(toBox2DFixture(hit.shapeId))},
        {QStringLiteral("point"), toPixels(hit.point)},
        {QStringLiteral("normal"), invertY(hit.normal)},
        {QStringLiteral("fraction"), hit.fraction}
    };
}

void Box2DWorld::shapeCast(Box2DRayCast *cast, QPointF from, QPointF to,
                           const QVariantList &points, float radius)
{
    if (B2_IS_NULL(mWorld) || !cast || from == to
        || !b2IsValidPos(toPosition(from)) || !b2IsValidVec2(toMeters(to - from)))
        return;
    const auto proxy = makeProxy(*this, points, radius);
    if (proxy.count > 0)
        cast->cast(*this, toPosition(from), toMeters(to - from), queryFilter(cast->filter), &proxy);
}

QList<Box2DFixture *> Box2DWorld::overlapAABB(QRectF bounds, QVariantMap filter) const
{
    QList<Box2DFixture *> result;
    bounds = bounds.normalized();
    const auto origin = toPosition(bounds.center());
    const b2AABB box = {toMeters(bounds.bottomLeft() - bounds.center()),
                        toMeters(bounds.topRight() - bounds.center())};
    if (B2_IS_NON_NULL(mWorld) && b2IsValidPos(origin) && b2IsValidAABB(box))
        b2World_OverlapAABB(mWorld, origin, box, queryFilter(filter), collectFixture, &result);
    return result;
}

QList<Box2DFixture *> Box2DWorld::overlapShape(QPointF origin, const QVariantList &points,
                                              float radius, QVariantMap filter) const
{
    QList<Box2DFixture *> result;
    const auto proxy = makeProxy(*this, points, radius);
    if (B2_IS_NON_NULL(mWorld) && proxy.count > 0 && b2IsValidPos(toPosition(origin)))
        b2World_OverlapShape(mWorld, toPosition(origin), &proxy, queryFilter(filter), collectFixture, &result);
    return result;
}

float Box2DWorld::castMover(Box2DCapsule *capsule, QPointF position, QPointF delta, QVariantMap filter) const
{
    if (B2_IS_NULL(mWorld) || !capsule || toMeters(capsule->radius()) <= 2 * B2_LINEAR_SLOP
        || !b2IsValidPos(toPosition(position)) || !b2IsValidVec2(toMeters(delta)))
        return 0;
    const auto mover = capsule->geometry(*this);
    return b2World_CastMover(mWorld, toPosition(position), &mover, toMeters(delta), queryFilter(filter));
}

QVariantMap Box2DWorld::moveCapsule(Box2DCapsule *capsule, QPointF position, QPointF delta,
                                    QVariantMap filter) const
{
    if (B2_IS_NULL(mWorld) || !capsule || toMeters(capsule->radius()) <= 2 * B2_LINEAR_SLOP
        || !b2IsValidPos(toPosition(position)) || !b2IsValidVec2(toMeters(delta)))
        return {};

    const auto mover = capsule->geometry(*this);
    const auto query = queryFilter(filter);
    auto origin = toPosition(position);
    const auto target = b2OffsetPos(origin, toMeters(delta));
    struct Contacts {
        QVarLengthArray<b2CollisionPlane> planes;
        QList<Box2DFixture *> fixtures;
    } contacts;
    auto collect = [](b2ShapeId id, const b2PlaneResult *result, void *context) {
        auto &contacts = *static_cast<Contacts *>(context);
        contacts.planes.append({result->plane, std::numeric_limits<float>::max(), 0, true});
        return collectFixture(id, &contacts.fixtures);
    };

    // Solve the remaining displacement against each new surface, then
    // sweep the capsule again so it can slide around corners.
    for (int i = 0; i < 5; ++i) {
        contacts.planes.clear();
        b2World_CollideMover(mWorld, origin, &mover, query, collect, &contacts);
        const auto result = b2SolvePlanes(b2SubPos(target, origin), contacts.planes.data(), contacts.planes.size());
        const float fraction = b2World_CastMover(mWorld, origin, &mover, result.delta, query);
        const auto advance = b2MulSV(fraction, result.delta);
        origin = b2OffsetPos(origin, advance);
        if (b2LengthSquared(advance) < B2_LINEAR_SLOP * B2_LINEAR_SLOP)
            break;
    }
    const auto clipped = b2ClipVector(toMeters(delta), contacts.planes.data(), contacts.planes.size());
    return {
        {QStringLiteral("position"), toPixels(origin)},
        {QStringLiteral("clippedDelta"), toPixels(clipped)},
        {QStringLiteral("fixtures"), QVariant::fromValue(contacts.fixtures)}
    };
}

void Box2DWorld::explode(QPointF position, float radius, float impulsePerLength,
                         float falloff, QVariantMap filter)
{
    if (B2_IS_NULL(mWorld) || !b2IsValidPos(toPosition(position)) || !qIsFinite(radius) || radius < 0
        || !qIsFinite(impulsePerLength) || !qIsFinite(falloff) || falloff < 0)
        return;
    auto def = b2DefaultExplosionDef();
    def.position = toPosition(position);
    def.maskBits = queryFilter(filter).maskBits;
    def.radius = toMeters(radius);
    def.impulsePerLength = impulsePerLength;
    def.falloff = toMeters(falloff);
    b2World_Explode(mWorld, &def);
}

Box2DWorld *Box2DWorld::defaultWorld()
{
    return mDefaultWorld;
}
