/*
 * box2dworld.h
 * Copyright (c) 2010 Thorbjørn Lindeijer <thorbjorn@lindeijer.nl>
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

#ifndef BOX2DWORLD_H
#define BOX2DWORLD_H

#include <QtQml/qqmlregistration.h>
#include <QAbstractAnimation>
#include <QPointer>
#include <QPointF>
#include <QList>
#include <QRectF>
#include <QVariantMap>
#include <QQmlParserStatus>

#include <box2d/box2d.h>

class Box2DBody;
class Box2DWorld;
class Box2DRayCast;
class Box2DReplay;
class Box2DFixture;
class Box2DCapsule;

Q_MOC_INCLUDE("box2dreplay.h")
Q_MOC_INCLUDE("box2dfixture.h")
Q_MOC_INCLUDE("box2draycast.h")

/**
 * Small utility class to synchronize the stepping with the framerate.
 */
class StepDriver : public QAbstractAnimation
{
    Q_OBJECT

public:
    explicit StepDriver(Box2DWorld *world);

    int duration() const override;

protected:
    void updateCurrentTime(int) override;

private:
    Box2DWorld *mWorld;
};

/**
 * A property group for getting profiling data.
 */
class Box2DProfile : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Profile)
    QML_UNCREATABLE("Property group of World")

    Q_PROPERTY(float step READ step NOTIFY changed)
    Q_PROPERTY(float collide READ collide NOTIFY changed)
    Q_PROPERTY(float solve READ solve NOTIFY changed)
    Q_PROPERTY(float pairs READ pairs NOTIFY changed)
    Q_PROPERTY(float sensors READ sensors NOTIFY changed)
    Q_PROPERTY(float solverSetup READ solverSetup NOTIFY changed)
    Q_PROPERTY(float constraints READ constraints NOTIFY changed)
    Q_PROPERTY(float prepareConstraints READ prepareConstraints NOTIFY changed)
    Q_PROPERTY(float integrateVelocities READ integrateVelocities NOTIFY changed)
    Q_PROPERTY(float warmStart READ warmStart NOTIFY changed)
    Q_PROPERTY(float solveImpulses READ solveImpulses NOTIFY changed)
    Q_PROPERTY(float integratePositions READ integratePositions NOTIFY changed)
    Q_PROPERTY(float relaxImpulses READ relaxImpulses NOTIFY changed)
    Q_PROPERTY(float restitution READ restitution NOTIFY changed)
    Q_PROPERTY(float storeImpulses READ storeImpulses NOTIFY changed)
    Q_PROPERTY(float splitIslands READ splitIslands NOTIFY changed)
    Q_PROPERTY(float transforms READ transforms NOTIFY changed)
    Q_PROPERTY(float sensorHits READ sensorHits NOTIFY changed)
    Q_PROPERTY(float jointEvents READ jointEvents NOTIFY changed)
    Q_PROPERTY(float hitEvents READ hitEvents NOTIFY changed)
    Q_PROPERTY(float refit READ refit NOTIFY changed)
    Q_PROPERTY(float bullets READ bullets NOTIFY changed)
    Q_PROPERTY(float sleepIslands READ sleepIslands NOTIFY changed)
    Q_PROPERTY(float synchronize READ synchronize NOTIFY changed)
    Q_PROPERTY(float emitSignals READ emitSignals NOTIFY changed)

public:
    using QObject::QObject;

    float step() const { return mProfile.step; }
    float collide() const { return mProfile.collide; }
    float solve() const { return mProfile.solve; }
    float pairs() const { return mProfile.pairs; }
    float sensors() const { return mProfile.sensors; }
    float solverSetup() const { return mProfile.solverSetup; }
    float constraints() const { return mProfile.constraints; }
    float prepareConstraints() const { return mProfile.prepareConstraints; }
    float integrateVelocities() const { return mProfile.integrateVelocities; }
    float warmStart() const { return mProfile.warmStart; }
    float solveImpulses() const { return mProfile.solveImpulses; }
    float integratePositions() const { return mProfile.integratePositions; }
    float relaxImpulses() const { return mProfile.relaxImpulses; }
    float restitution() const { return mProfile.restitution; }
    float storeImpulses() const { return mProfile.storeImpulses; }
    float splitIslands() const { return mProfile.splitIslands; }
    float transforms() const { return mProfile.transforms; }
    float sensorHits() const { return mProfile.sensorHits; }
    float jointEvents() const { return mProfile.jointEvents; }
    float hitEvents() const { return mProfile.hitEvents; }
    float refit() const { return mProfile.refit; }
    float bullets() const { return mProfile.bullets; }
    float sleepIslands() const { return mProfile.sleepIslands; }
    float synchronize() const { return mSynchronize; }
    float emitSignals() const { return mEmitSignals; }

signals:
    void changed();

private:
    friend class Box2DWorld;
    b2Profile mProfile = {};
    float mSynchronize = 0;
    float mEmitSignals = 0;
};

class Box2DWorld : public QObject, public QQmlParserStatus
{
    Q_OBJECT
    QML_NAMED_ELEMENT(World)

    Q_PROPERTY(bool recording READ recording NOTIFY recordingChanged)
    Q_PROPERTY(bool doublePrecision READ doublePrecision CONSTANT)
    Q_PROPERTY(bool running READ isRunning WRITE setRunning NOTIFY runningChanged)
    Q_PROPERTY(float timeStep READ timeStep WRITE setTimeStep NOTIFY timeStepChanged)
    Q_PROPERTY(int subStepCount READ subStepCount WRITE setSubStepCount NOTIFY subStepCountChanged)
    Q_PROPERTY(QPointF gravity READ gravity WRITE setGravity NOTIFY gravityChanged)
    Q_PROPERTY(Box2DProfile *profile READ profile NOTIFY stepped)
    Q_PROPERTY(float pixelsPerMeter READ pixelsPerMeter WRITE setPixelsPerMeter NOTIFY pixelsPerMeterChanged)
    Q_PROPERTY(bool enableContactEvents READ enableContactEvents WRITE setEnableContactEvents NOTIFY enableContactEventsChanged)

    Q_INTERFACES(QQmlParserStatus)

    Q_PROPERTY(bool enableSleeping READ enableSleeping WRITE setEnableSleeping NOTIFY enableSleepingChanged)
    Q_PROPERTY(bool enableContinuous READ enableContinuous WRITE setEnableContinuous NOTIFY enableContinuousChanged)
    Q_PROPERTY(bool enableRestitutionPropagation READ enableRestitutionPropagation WRITE setEnableRestitutionPropagation NOTIFY enableRestitutionPropagationChanged)
    Q_PROPERTY(int restitutionIterations READ restitutionIterations WRITE setRestitutionIterations NOTIFY restitutionIterationsChanged)
    Q_PROPERTY(float restitutionThreshold READ restitutionThreshold WRITE setRestitutionThreshold NOTIFY restitutionThresholdChanged)
    Q_PROPERTY(float hitEventThreshold READ hitEventThreshold WRITE setHitEventThreshold NOTIFY hitEventThresholdChanged)
    Q_PROPERTY(float maxLinearSpeed READ maxLinearSpeed WRITE setMaxLinearSpeed NOTIFY maxLinearSpeedChanged)
    Q_PROPERTY(float contactHertz READ contactHertz WRITE setContactHertz NOTIFY contactHertzChanged)
    Q_PROPERTY(float contactDampingRatio READ contactDampingRatio WRITE setContactDampingRatio NOTIFY contactDampingRatioChanged)
    Q_PROPERTY(float contactSpeed READ contactSpeed WRITE setContactSpeed NOTIFY contactSpeedChanged)
    Q_PROPERTY(bool enableWarmStarting READ enableWarmStarting WRITE setEnableWarmStarting NOTIFY enableWarmStartingChanged)
    Q_PROPERTY(float contactRecycleDistance READ contactRecycleDistance WRITE setContactRecycleDistance NOTIFY contactRecycleDistanceChanged)
    Q_PROPERTY(int workerCount READ workerCount WRITE setWorkerCount NOTIFY workerCountChanged)

public:
    explicit Box2DWorld(QObject *parent = nullptr);
    ~Box2DWorld() override;

    bool doublePrecision() const { return sizeof(b2Pos) > sizeof(b2Vec2); }
    float timeStep() const;
    void setTimeStep(float timeStep);

    bool isRunning() const;
    void setRunning(bool running);

    int subStepCount() const;
    void setSubStepCount(int count);

    QPointF gravity() const;
    void setGravity(const QPointF &gravity);

    Box2DProfile *profile() const;

    bool enableContactEvents() const;
    void setEnableContactEvents(bool enableContactEvents);

    float pixelsPerMeter() const;
    void setPixelsPerMeter(float pixelsPerMeter);

    float metersPerPixel() const;
    float pixelsPerMeterY() const;
    float metersPerPixelY() const;

    float toPixels(float length) const;
    float toMeters(float length) const;

    QPointF toPixels(const b2Vec2 &vec) const;
    b2Vec2 toMeters(const QPointF &point) const;
    b2Pos toPosition(const QPointF &point) const;
#ifdef BOX2D_DOUBLE_PRECISION
    QPointF toPixels(const b2Pos &position) const;
#endif

    void classBegin() override;
    void componentComplete() override;

    b2WorldId world() const { return mWorld; }

    bool recording() const { return mRecording != nullptr; }
    Q_INVOKABLE void startRecording();
    Q_INVOKABLE Box2DReplay *stopRecording();
    Q_INVOKABLE Box2DReplay *snapshot() const;

    Q_INVOKABLE void step();
    Q_INVOKABLE void rayCast(Box2DRayCast *rayCast,
                             const QPointF &point1,
                             const QPointF &point2);
    Q_INVOKABLE QVariantMap rayCastClosest(QPointF from, QPointF to, QVariantMap filter = {}) const;
    Q_INVOKABLE void shapeCast(Box2DRayCast *cast, QPointF from, QPointF to,
                               const QVariantList &points, float radius = 0);
    Q_INVOKABLE QList<Box2DFixture *> overlapAABB(QRectF bounds, QVariantMap filter = {}) const;
    Q_INVOKABLE QList<Box2DFixture *> overlapShape(QPointF origin, const QVariantList &points,
                                                  float radius = 0, QVariantMap filter = {}) const;
    Q_INVOKABLE float castMover(Box2DCapsule *capsule, QPointF position, QPointF delta,
                                QVariantMap filter = {}) const;
    Q_INVOKABLE QVariantMap moveCapsule(Box2DCapsule *capsule, QPointF position, QPointF delta,
                                        QVariantMap filter = {}) const;
    Q_INVOKABLE void explode(QPointF position, float radius, float impulsePerLength,
                             float falloff = 0, QVariantMap filter = {});
    static Box2DWorld *defaultWorld();

    bool enableSleeping() const { return mWorldDef.enableSleep; }
    void setEnableSleeping(bool value);

    bool enableContinuous() const { return mWorldDef.enableContinuous; }
    void setEnableContinuous(bool value);

    bool enableRestitutionPropagation() const { return mWorldDef.enableRestitutionPropagation; }
    void setEnableRestitutionPropagation(bool value);

    int restitutionIterations() const { return mWorldDef.restitutionIterations; }
    void setRestitutionIterations(int value);

    float restitutionThreshold() const { return mWorldDef.restitutionThreshold; }
    void setRestitutionThreshold(float value);

    float hitEventThreshold() const { return mWorldDef.hitEventThreshold; }
    void setHitEventThreshold(float value);

    float maxLinearSpeed() const { return mWorldDef.maximumLinearSpeed; }
    void setMaxLinearSpeed(float value);

    float contactHertz() const { return mWorldDef.contactHertz; }
    void setContactHertz(float value);

    float contactDampingRatio() const { return mWorldDef.contactDampingRatio; }
    void setContactDampingRatio(float value);

    float contactSpeed() const { return mWorldDef.contactSpeed; }
    void setContactSpeed(float value);

    bool enableWarmStarting() const { return B2_IS_NON_NULL(mWorld) && b2World_IsWarmStartingEnabled(mWorld); }
    void setEnableWarmStarting(bool value);

    float contactRecycleDistance() const { return B2_IS_NON_NULL(mWorld) ? b2World_GetContactRecycleDistance(mWorld) : 0; }
    void setContactRecycleDistance(float value);

    int workerCount() const { return B2_IS_NON_NULL(mWorld) ? b2World_GetWorkerCount(mWorld) : 0; }
    void setWorkerCount(int value);

    Q_INVOKABLE QVariantMap getCounters() const;
    Q_INVOKABLE QString getStateHash() const;
    Q_INVOKABLE QRectF getBounds() const;

signals:
    void enableSleepingChanged();
    void enableContinuousChanged();
    void enableRestitutionPropagationChanged();
    void restitutionIterationsChanged();
    void restitutionThresholdChanged();
    void hitEventThresholdChanged();
    void maxLinearSpeedChanged();
    void contactHertzChanged();
    void contactDampingRatioChanged();
    void contactSpeedChanged();
    void enableWarmStartingChanged();
    void contactRecycleDistanceChanged();
    void workerCountChanged();
    void timeStepChanged();
    void subStepCountChanged();
    void gravityChanged();
    void runningChanged();
    void recordingChanged();
    void stepped();
    void enableContactEventsChanged();
    void pixelsPerMeterChanged();

private:
    friend class Box2DBody;
    friend class Box2DJoint;
    friend class Box2DDebugDraw;
    int mCharacterJointCount = 0;
    QList<QPointer<Box2DBody>> mBodies;
    b2WorldDef mWorldDef = b2DefaultWorldDef();
    b2WorldId mWorld;
    b2Recording *mRecording = nullptr;
    bool mStepping = false;
    float mTimeStep;
    int mSubStepCount;
    bool mComponentComplete;
    bool mIsRunning;
    StepDriver *mStepDriver;
    Box2DProfile *mProfile;
    bool mEnableContactEvents;
    float mPixelsPerMeter;
};

inline float Box2DWorld::timeStep() const
{
    return mTimeStep;
}

inline bool Box2DWorld::isRunning() const
{
    return mIsRunning;
}

inline int Box2DWorld::subStepCount() const
{
    return mSubStepCount;
}

inline Box2DProfile *Box2DWorld::profile() const
{
    return mProfile;
}

inline bool Box2DWorld::enableContactEvents() const
{
    return mEnableContactEvents;
}

inline float Box2DWorld::pixelsPerMeter() const
{
    return mPixelsPerMeter;
}

inline float Box2DWorld::metersPerPixel() const
{
    return 1.0f / pixelsPerMeter();
}

inline float Box2DWorld::pixelsPerMeterY() const
{
    return -pixelsPerMeter(); // Y-axis inverted
}

inline float Box2DWorld::metersPerPixelY() const
{
    return -metersPerPixel();
}

/**
 * Converts lengths from Box2D to QML units.
 */
inline float Box2DWorld::toPixels(float length) const
{
    return length * pixelsPerMeter();
}

/**
 * Converts lengths from QML to Box2D units.
 */
inline float Box2DWorld::toMeters(float length) const
{
    return length * metersPerPixel();
}

/**
 * Converts positions and sizes from Box2D to QML coordinates.
 */
inline QPointF Box2DWorld::toPixels(const b2Vec2 &vec) const
{
    return QPointF(vec.x * pixelsPerMeter(),
                   vec.y * pixelsPerMeterY());
}

/**
 * Converts positions and sizes from QML to Box2D coordinates.
 */
inline b2Vec2 Box2DWorld::toMeters(const QPointF &point) const
{
    return {float(point.x()) * metersPerPixel(), float(point.y()) * metersPerPixelY()};
}

// Keep absolute coordinates in the precision selected by the Box2D build.
// Local offsets, dimensions and velocities always use b2Vec2.
inline b2Pos Box2DWorld::toPosition(const QPointF &point) const
{
    using Scalar = decltype(b2Pos::x);
    return {Scalar(point.x() / pixelsPerMeter()), Scalar(-point.y() / pixelsPerMeter())};
}

#ifdef BOX2D_DOUBLE_PRECISION
inline QPointF Box2DWorld::toPixels(const b2Pos &position) const
{
    return QPointF(position.x * pixelsPerMeter(), -position.y * pixelsPerMeter());
}
#endif

/**
 * Inverts the y-axis as required for forces and velocities.
 */
inline QPointF invertY(const b2Vec2 &vec)
{
    return QPointF(vec.x, -vec.y);
}

/**
 * Inverts the y-axis as required for forces and velocities.
 */
inline b2Vec2 invertY(const QPointF &vec)
{
    return {float(vec.x()), -float(vec.y())};
}

/**
 * Converts angles from Box2D to QML values.
 */
inline float toDegrees(float radians)
{
    return -radians * 180 / B2_PI;
}

/**
 * Converts angles from QML to Box2D values.
 */
inline float toRadians(float degrees)
{
    return -degrees * B2_PI / 180;
}

#endif // BOX2DWORLD_H
