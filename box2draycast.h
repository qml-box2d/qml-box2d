/*
 * box2draycast.h
 * Copyright (c) 2014 Moukhlynin Ruslan <ruslan@khvmntk.ru>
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

#ifndef BOX2DRAYCAST_H
#define BOX2DRAYCAST_H

#include <QtQml/qqmlregistration.h>
#include <QObject>
#include <QPointF>
#include <QVariantMap>

#include <box2d/box2d.h>

class Box2DFixture;
class Box2DWorld;
Q_MOC_INCLUDE("box2dfixture.h")

class Box2DRayCast : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(RayCast)

    Q_PROPERTY(QVariantMap filter MEMBER filter NOTIFY filterChanged)
    Q_PROPERTY(float maxFraction READ maxFraction WRITE setMaxFraction)

public:
    Box2DRayCast(QObject *parent = nullptr);

    QVariantMap filter;
    void cast(Box2DWorld &world, b2Pos origin, b2Vec2 translation,
              b2QueryFilter query, const b2ShapeProxy *proxy = nullptr);

    float maxFraction() const;
    void setMaxFraction(float maxFraction);

signals:
    void filterChanged();
    void fixtureReported(Box2DFixture *fixture,
                         const QPointF &point,
                         const QPointF &normal,
                         qreal fraction);

private:
    float mMaxFraction;
};

inline float Box2DRayCast::maxFraction() const
{
    return mMaxFraction;
}

inline void Box2DRayCast::setMaxFraction(float maxFraction)
{
    mMaxFraction = maxFraction;
}

#endif // BOX2DRAYCAST_H
