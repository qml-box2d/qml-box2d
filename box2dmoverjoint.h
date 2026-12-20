// SPDX-License-Identifier: Zlib

#ifndef BOX2DMOVERJOINT_H
#define BOX2DMOVERJOINT_H

#include "box2djoint.h"

class Box2DMoverJoint : public Box2DJoint
{
    Q_OBJECT
    QML_NAMED_ELEMENT(MoverJoint)

    Q_PROPERTY(QPointF linearVelocity READ linearVelocity WRITE setLinearVelocity NOTIFY linearVelocityChanged)
    Q_PROPERTY(QPointF maxVelocityForce READ maxVelocityForce WRITE setMaxVelocityForce NOTIFY maxVelocityForceChanged)

public:
    explicit Box2DMoverJoint(QObject *parent = nullptr);

    QPointF linearVelocity() const { return mLinearVelocity; }
    void setLinearVelocity(QPointF value);

    QPointF maxVelocityForce() const { return mMaxVelocityForce; }
    void setMaxVelocityForce(QPointF value);

signals:
    void linearVelocityChanged();
    void maxVelocityForceChanged();

protected:
    b2JointId createJoint() override;

private:
    QPointF mLinearVelocity = {};
    QPointF mMaxVelocityForce = {};
};

#endif // BOX2DMOVERJOINT_H
