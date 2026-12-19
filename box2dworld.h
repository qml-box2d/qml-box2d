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
#include <QQmlParserStatus>

#include <box2d/box2d.h>

class Box2DBody;
class Box2DWorld;
class Box2DRayCast;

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
    Q_PROPERTY(float synchronize READ synchronize NOTIFY changed)
    Q_PROPERTY(float emitSignals READ emitSignals NOTIFY changed)

public:
    using QObject::QObject;

    float step() const { return mProfile.step; }
    float collide() const { return mProfile.collide; }
    float solve() const { return mProfile.solve; }
    float pairs() const { return mProfile.pairs; }
    float sensors() const { return mProfile.sensors; }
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

    Q_PROPERTY(bool running READ isRunning WRITE setRunning NOTIFY runningChanged)
    Q_PROPERTY(float timeStep READ timeStep WRITE setTimeStep NOTIFY timeStepChanged)
    Q_PROPERTY(int subStepCount READ subStepCount WRITE setSubStepCount NOTIFY subStepCountChanged)
    Q_PROPERTY(QPointF gravity READ gravity WRITE setGravity NOTIFY gravityChanged)
    Q_PROPERTY(Box2DProfile *profile READ profile NOTIFY stepped)
    Q_PROPERTY(float pixelsPerMeter READ pixelsPerMeter WRITE setPixelsPerMeter NOTIFY pixelsPerMeterChanged)
    Q_PROPERTY(bool enableContactEvents READ enableContactEvents WRITE setEnableContactEvents NOTIFY enableContactEventsChanged)

    Q_INTERFACES(QQmlParserStatus)

public:
    explicit Box2DWorld(QObject *parent = nullptr);
    ~Box2DWorld() override;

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

    void classBegin() override;
    void componentComplete() override;

    b2WorldId world() const { return mWorld; }

    Q_INVOKABLE void step();
    Q_INVOKABLE void rayCast(Box2DRayCast *rayCast,
                             const QPointF &point1,
                             const QPointF &point2);
    static Box2DWorld *defaultWorld();

signals:
    void timeStepChanged();
    void subStepCountChanged();
    void gravityChanged();
    void runningChanged();
    void stepped();
    void enableContactEventsChanged();
    void pixelsPerMeterChanged();

private:
    friend class Box2DBody;
    QList<QPointer<Box2DBody>> mBodies;
    b2WorldId mWorld;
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
