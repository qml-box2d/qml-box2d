/*
 * box2dmotorjoint.h
 * Copyright (c) 2011 Joonas Erkinheimo <joonas.erkinheimo@nokia.com>
 * Copyright (c) 2011 Markus Kivioja <markus.kivioja@digia.com>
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

#ifndef BOX2DMOTORJOINT_H
#define BOX2DMOTORJOINT_H

#include "box2djoint.h"

class Box2DMotorJoint : public Box2DJoint
{
    Q_OBJECT
    QML_NAMED_ELEMENT(MotorJoint)

    Q_PROPERTY(QPointF linearOffset READ linearOffset WRITE setLinearOffset NOTIFY linearOffsetChanged)
    Q_PROPERTY(float angularOffset READ angularOffset WRITE setAngularOffset NOTIFY angularOffsetChanged)
    Q_PROPERTY(float maxForce READ maxForce WRITE setMaxForce NOTIFY maxForceChanged)
    Q_PROPERTY(float maxTorque READ maxTorque WRITE setMaxTorque NOTIFY maxTorqueChanged)
    Q_PROPERTY(float linearHertz READ linearHertz WRITE setLinearHertz NOTIFY linearHertzChanged)
    Q_PROPERTY(float linearDampingRatio READ linearDampingRatio WRITE setLinearDampingRatio NOTIFY linearDampingRatioChanged)
    Q_PROPERTY(float angularHertz READ angularHertz WRITE setAngularHertz NOTIFY angularHertzChanged)
    Q_PROPERTY(float angularDampingRatio READ angularDampingRatio WRITE setAngularDampingRatio NOTIFY angularDampingRatioChanged)

public:
    explicit Box2DMotorJoint(QObject *parent = nullptr);

    QPointF linearOffset() const { return mLinearOffset; }
    void setLinearOffset(QPointF value);

    float angularOffset() const { return mAngularOffset; }
    void setAngularOffset(float value);

    float maxForce() const { return mMaxForce; }
    void setMaxForce(float value);

    float maxTorque() const { return mMaxTorque; }
    void setMaxTorque(float value);

    float linearHertz() const { return mLinearHertz; }
    void setLinearHertz(float value);

    float linearDampingRatio() const { return mLinearDampingRatio; }
    void setLinearDampingRatio(float value);

    float angularHertz() const { return mAngularHertz; }
    void setAngularHertz(float value);

    float angularDampingRatio() const { return mAngularDampingRatio; }
    void setAngularDampingRatio(float value);

signals:
    void linearOffsetChanged();
    void angularOffsetChanged();
    void maxForceChanged();
    void maxTorqueChanged();
    void linearHertzChanged();
    void linearDampingRatioChanged();
    void angularHertzChanged();
    void angularDampingRatioChanged();

protected:
    b2JointId createJoint() override;

private:
    QPointF mLinearOffset = {};
    bool mDefaultLinearOffset = true;
    float mAngularOffset = 0;
    bool mDefaultAngularOffset = true;
    float mMaxForce = 1;
    float mMaxTorque = 1;
    float mLinearHertz = 10;
    float mLinearDampingRatio = 1;
    float mAngularHertz = 10;
    float mAngularDampingRatio = 1;
};

#endif // BOX2DMOTORJOINT_H
