/*
 * box2ddebugdraw.h
 * Copyright (c) 2010 Thorbjørn Lindeijer <thorbjorn@lindeijer.nl>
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

#ifndef BOX2DDEBUGDRAW_H
#define BOX2DDEBUGDRAW_H

#include <QPointer>
#include <QtQml/qqmlregistration.h>
#include <QQuickItem>

class Box2DWorld;
class Box2DReplay;
Q_MOC_INCLUDE("box2dreplay.h")

class Box2DDebugDraw : public QQuickItem
{
    Q_OBJECT
    QML_NAMED_ELEMENT(DebugDraw)

    Q_PROPERTY(qreal axisScale READ axisScale WRITE setAxisScale NOTIFY axisScaleChanged)
    Q_PROPERTY(DebugFlags flags READ flags WRITE setFlags NOTIFY flagsChanged)
    Q_PROPERTY(Box2DReplay *replay READ replay WRITE setReplay NOTIFY replayChanged)
    Q_PROPERTY(Box2DWorld *world READ world WRITE setWorld NOTIFY worldChanged)

public:
    enum DebugFlag {
        Shape = 1,
        Joint = 2,
        AABB = 4,
        Pair = 8,
        CenterOfMass = 16,
        ChainNormals = 32,
        JointExtras = 64,
        GraphColors = 128,
        ContactNormals = 256,
        ContactForces = 512,
        FrictionForces = 1024,
        Islands = 2048,
        Queries = 4096,
        Everything = 8191
    };
    Q_ENUM(DebugFlag)
    Q_DECLARE_FLAGS(DebugFlags, DebugFlag)
    Q_FLAG(DebugFlags)

    explicit Box2DDebugDraw(QQuickItem *parent = nullptr);

    qreal axisScale() const;
    void setAxisScale(qreal _axisScale);

    DebugFlags flags() const;
    void setFlags(DebugFlags flags);

    Box2DReplay *replay() const;
    void setReplay(Box2DReplay *replay);

    Box2DWorld *world() const;
    void setWorld(Box2DWorld *world);

protected:
    QSGNode *updatePaintNode(QSGNode * oldNode, UpdatePaintNodeData *) override;

signals:
    void axisScaleChanged();
    void flagsChanged();
    void worldChanged();
    void replayChanged();

private:
    void updateIfVisible();

    QPointer<Box2DReplay> mReplay;
    QPointer<Box2DWorld> mWorld;
    qreal mAxisScale;
    DebugFlags mFlags;
};

Q_DECLARE_OPERATORS_FOR_FLAGS(Box2DDebugDraw::DebugFlags)

inline qreal Box2DDebugDraw::axisScale() const
{
    return mAxisScale;
}

inline Box2DDebugDraw::DebugFlags Box2DDebugDraw::flags() const
{
    return mFlags;
}

#endif // BOX2DDEBUGDRAW_H
