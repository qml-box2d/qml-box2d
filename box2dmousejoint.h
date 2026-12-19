/*
 * box2dmousejoint.h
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

#ifndef BOX2DMOUSEJOINT_H
#define BOX2DMOUSEJOINT_H

#include "box2djoint.h"

class Box2DMouseJoint : public Box2DJoint
{
    Q_OBJECT
    QML_NAMED_ELEMENT(MouseJoint)

    Q_PROPERTY(QPointF target READ target WRITE setTarget NOTIFY targetChanged)
    Q_PROPERTY(float maxForce READ maxForce WRITE setMaxForce NOTIFY maxForceChanged)
    Q_PROPERTY(float hertz READ hertz WRITE setHertz NOTIFY hertzChanged)
    Q_PROPERTY(float dampingRatio READ dampingRatio WRITE setDampingRatio NOTIFY dampingRatioChanged)

public:
    explicit Box2DMouseJoint(QObject *parent = nullptr);

    QPointF target() const { return mTarget; }
    void setTarget(QPointF value);

    float maxForce() const { return mMaxForce; }
    void setMaxForce(float value);

    float hertz() const { return mHertz; }
    void setHertz(float value);

    float dampingRatio() const { return mDampingRatio; }
    void setDampingRatio(float value);

signals:
    void targetChanged();
    void maxForceChanged();
    void hertzChanged();
    void dampingRatioChanged();

protected:
    b2JointId createJoint() override;

private:
    QPointF mTarget = {};
    float mMaxForce = 0;
    float mHertz = 5;
    float mDampingRatio = 0.8f;
};

#endif // BOX2DMOUSEJOINT_H
