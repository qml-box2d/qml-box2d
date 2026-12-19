// SPDX-License-Identifier: Zlib

#ifndef BOX2DPOGOJOINT_H
#define BOX2DPOGOJOINT_H

#include "box2djoint.h"

class Box2DPogoJoint : public Box2DAnchoredJoint
{
    Q_OBJECT
    QML_NAMED_ELEMENT(PogoJoint)

    Q_PROPERTY(QPointF normal READ normal WRITE setNormal NOTIFY normalChanged)
    Q_PROPERTY(float localAngleB READ localAngleB WRITE setLocalAngleB NOTIFY localAngleBChanged)
    Q_PROPERTY(float hertz READ hertz WRITE setHertz NOTIFY hertzChanged)
    Q_PROPERTY(float dampingRatio READ dampingRatio WRITE setDampingRatio NOTIFY dampingRatioChanged)
    Q_PROPERTY(float restLength READ restLength WRITE setRestLength NOTIFY restLengthChanged)
    Q_PROPERTY(float maxTensionForce READ maxTensionForce WRITE setMaxTensionForce NOTIFY maxTensionForceChanged)
    Q_PROPERTY(float maxCompressionForce READ maxCompressionForce WRITE setMaxCompressionForce NOTIFY maxCompressionForceChanged)
    Q_PROPERTY(float initialImpulse READ initialImpulse WRITE setInitialImpulse NOTIFY initialImpulseChanged)
    Q_PROPERTY(float initialVelocity READ initialVelocity WRITE setInitialVelocity NOTIFY initialVelocityChanged)

public:
    explicit Box2DPogoJoint(QObject *parent = nullptr);

    QPointF normal() const { return mNormal; }
    void setNormal(QPointF value);

    float localAngleB() const { return mLocalAngleB; }
    void setLocalAngleB(float value);

    float hertz() const { return mHertz; }
    void setHertz(float value);

    float dampingRatio() const { return mDampingRatio; }
    void setDampingRatio(float value);

    float restLength() const { return mRestLength; }
    void setRestLength(float value);

    float maxTensionForce() const { return mMaxTensionForce; }
    void setMaxTensionForce(float value);

    float maxCompressionForce() const { return mMaxCompressionForce; }
    void setMaxCompressionForce(float value);

    float initialImpulse() const { return mInitialImpulse; }
    void setInitialImpulse(float value);

    float initialVelocity() const { return mInitialVelocity; }
    void setInitialVelocity(float value);

    Q_INVOKABLE float getCurrentLength() const;
    Q_INVOKABLE float getCurrentSpeed() const;
    Q_INVOKABLE float getImpulse() const;

signals:
    void normalChanged();
    void localAngleBChanged();
    void hertzChanged();
    void dampingRatioChanged();
    void restLengthChanged();
    void maxTensionForceChanged();
    void maxCompressionForceChanged();
    void initialImpulseChanged();
    void initialVelocityChanged();

protected:
    b2JointId createJoint() override;

private:
    QPointF mNormal = {0, -1};
    float mLocalAngleB = 0;
    float mHertz = 0;
    float mDampingRatio = 0;
    float mRestLength = 0;
    float mMaxTensionForce = 0;
    float mMaxCompressionForce = 0;
    float mInitialImpulse = 0;
    float mInitialVelocity = 0;
};

#endif // BOX2DPOGOJOINT_H
