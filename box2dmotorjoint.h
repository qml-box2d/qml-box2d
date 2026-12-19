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

class Box2DMotorJoint : public Box2DAnchoredJoint
{
    Q_OBJECT
    QML_NAMED_ELEMENT(MotorJoint)

    Q_PROPERTY(float localAngleA READ localAngleA WRITE setLocalAngleA NOTIFY localAngleAChanged)
    Q_PROPERTY(float localAngleB READ localAngleB WRITE setLocalAngleB NOTIFY localAngleBChanged)
    Q_PROPERTY(QPointF linearVelocity READ linearVelocity WRITE setLinearVelocity NOTIFY linearVelocityChanged)
    Q_PROPERTY(float angularVelocity READ angularVelocity WRITE setAngularVelocity NOTIFY angularVelocityChanged)
    Q_PROPERTY(float maxVelocityForce READ maxVelocityForce WRITE setMaxVelocityForce NOTIFY maxVelocityForceChanged)
    Q_PROPERTY(float maxVelocityTorque READ maxVelocityTorque WRITE setMaxVelocityTorque NOTIFY maxVelocityTorqueChanged)
    Q_PROPERTY(float linearHertz READ linearHertz WRITE setLinearHertz NOTIFY linearHertzChanged)
    Q_PROPERTY(float linearDampingRatio READ linearDampingRatio WRITE setLinearDampingRatio NOTIFY linearDampingRatioChanged)
    Q_PROPERTY(float maxSpringForce READ maxSpringForce WRITE setMaxSpringForce NOTIFY maxSpringForceChanged)
    Q_PROPERTY(float angularHertz READ angularHertz WRITE setAngularHertz NOTIFY angularHertzChanged)
    Q_PROPERTY(float angularDampingRatio READ angularDampingRatio WRITE setAngularDampingRatio NOTIFY angularDampingRatioChanged)
    Q_PROPERTY(float maxSpringTorque READ maxSpringTorque WRITE setMaxSpringTorque NOTIFY maxSpringTorqueChanged)

public:
    explicit Box2DMotorJoint(QObject *parent = nullptr);

    float localAngleA() const { return mLocalAngleA; }
    void setLocalAngleA(float value);

    float localAngleB() const { return mLocalAngleB; }
    void setLocalAngleB(float value);

    QPointF linearVelocity() const { return mLinearVelocity; }
    void setLinearVelocity(QPointF value);

    float angularVelocity() const { return mAngularVelocity; }
    void setAngularVelocity(float value);

    float maxVelocityForce() const { return mMaxVelocityForce; }
    void setMaxVelocityForce(float value);

    float maxVelocityTorque() const { return mMaxVelocityTorque; }
    void setMaxVelocityTorque(float value);

    float linearHertz() const { return mLinearHertz; }
    void setLinearHertz(float value);

    float linearDampingRatio() const { return mLinearDampingRatio; }
    void setLinearDampingRatio(float value);

    float maxSpringForce() const { return mMaxSpringForce; }
    void setMaxSpringForce(float value);

    float angularHertz() const { return mAngularHertz; }
    void setAngularHertz(float value);

    float angularDampingRatio() const { return mAngularDampingRatio; }
    void setAngularDampingRatio(float value);

    float maxSpringTorque() const { return mMaxSpringTorque; }
    void setMaxSpringTorque(float value);

signals:
    void localAngleAChanged();
    void localAngleBChanged();
    void linearVelocityChanged();
    void angularVelocityChanged();
    void maxVelocityForceChanged();
    void maxVelocityTorqueChanged();
    void linearHertzChanged();
    void linearDampingRatioChanged();
    void maxSpringForceChanged();
    void angularHertzChanged();
    void angularDampingRatioChanged();
    void maxSpringTorqueChanged();

protected:
    b2JointId createJoint() override;

private:
    float mLocalAngleA = 0;
    float mLocalAngleB = 0;
    QPointF mLinearVelocity = {};
    float mAngularVelocity = 0;
    float mMaxVelocityForce = 0;
    float mMaxVelocityTorque = 0;
    float mLinearHertz = 0;
    float mLinearDampingRatio = 0;
    float mMaxSpringForce = 0;
    float mAngularHertz = 0;
    float mAngularDampingRatio = 0;
    float mMaxSpringTorque = 0;
};

#endif // BOX2DMOTORJOINT_H
