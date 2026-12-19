/*
 * box2ddistancejoint.h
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

#ifndef BOX2DDISTANCEJOINT_H
#define BOX2DDISTANCEJOINT_H

#include "box2djoint.h"
#include <box2d/box2d.h>

class Box2DDistanceJoint : public Box2DJoint
{
    Q_OBJECT
    QML_NAMED_ELEMENT(DistanceJoint)

    Q_PROPERTY(QPointF localAnchorA READ localAnchorA WRITE setLocalAnchorA NOTIFY localAnchorAChanged)
    Q_PROPERTY(QPointF localAnchorB READ localAnchorB WRITE setLocalAnchorB NOTIFY localAnchorBChanged)
    Q_PROPERTY(float length READ length WRITE setLength NOTIFY lengthChanged)
    Q_PROPERTY(float minLength READ minLength WRITE setMinLength NOTIFY minLengthChanged)
    Q_PROPERTY(float maxLength READ maxLength WRITE setMaxLength NOTIFY maxLengthChanged)
    Q_PROPERTY(float stiffness READ stiffness WRITE setStiffness NOTIFY stiffnessChanged)
    Q_PROPERTY(float damping READ damping WRITE setDamping NOTIFY dampingChanged)

public:
    explicit Box2DDistanceJoint(QObject *parent = nullptr);

    QPointF localAnchorA() const;
    void setLocalAnchorA(const QPointF &localAnchorA);

    QPointF localAnchorB() const;
    void setLocalAnchorB(const QPointF &localAnchorB);

    float length() const;
    void setLength(float length);

    float minLength() const;
    void setMinLength(float minLength);

    float maxLength() const;
    void setMaxLength(float maxLength);

    float stiffness() const;
    void setStiffness(float stiffness);

    float damping() const;
    void setDamping(float damping);

    b2DistanceJoint *distanceJoint() const;

    Q_INVOKABLE void setLinearStiffness(float frequencyHz, float dampingRatio);
    Q_INVOKABLE QPointF getReactionForce(float inv_dt) const;
    Q_INVOKABLE float getReactionTorque(float inv_dt) const;

signals:
    void localAnchorAChanged();
    void localAnchorBChanged();
    void lengthChanged();
    void minLengthChanged();
    void maxLengthChanged();
    void stiffnessChanged();
    void dampingChanged();

protected:
    b2Joint *createJoint() override;

private:
    float maxLengthMeters() const;
    void updateLimits();

    QPointF m_localAnchorA;
    QPointF m_localAnchorB;
    float m_length;
    float m_minLength;
    float m_maxLength;
    float m_stiffness;
    float m_damping;
    bool m_defaultLocalAnchorA;
    bool m_defaultLocalAnchorB;
    bool m_defaultLength;
};

inline QPointF Box2DDistanceJoint::localAnchorA() const
{
    return m_localAnchorA;
}

inline QPointF Box2DDistanceJoint::localAnchorB() const
{
    return m_localAnchorB;
}

inline float Box2DDistanceJoint::length() const
{
    return m_length;
}

inline float Box2DDistanceJoint::minLength() const
{
    return m_minLength;
}

inline float Box2DDistanceJoint::maxLength() const
{
    return m_maxLength;
}

inline float Box2DDistanceJoint::stiffness() const
{
    return m_stiffness;
}

inline float Box2DDistanceJoint::damping() const
{
    return m_damping;
}

inline b2DistanceJoint *Box2DDistanceJoint::distanceJoint() const
{
    return static_cast<b2DistanceJoint*>(joint());
}

#endif // BOX2DDISTANCEJOINT_H
