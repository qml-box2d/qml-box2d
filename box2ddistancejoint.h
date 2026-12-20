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

class Box2DDistanceJoint : public Box2DAnchoredJoint
{
    Q_OBJECT
    QML_NAMED_ELEMENT(DistanceJoint)

    Q_PROPERTY(float length READ length WRITE setLength NOTIFY lengthChanged)
    Q_PROPERTY(float minLength READ minLength WRITE setMinLength NOTIFY minLengthChanged)
    Q_PROPERTY(float maxLength READ maxLength WRITE setMaxLength NOTIFY maxLengthChanged)
    Q_PROPERTY(bool enableSpring READ enableSpring WRITE setEnableSpring NOTIFY enableSpringChanged)
    Q_PROPERTY(bool enableLimit READ enableLimit WRITE setEnableLimit NOTIFY enableLimitChanged)
    Q_PROPERTY(float hertz READ hertz WRITE setHertz NOTIFY hertzChanged)
    Q_PROPERTY(float dampingRatio READ dampingRatio WRITE setDampingRatio NOTIFY dampingRatioChanged)

    Q_PROPERTY(float lowerSpringForce READ lowerSpringForce WRITE setLowerSpringForce NOTIFY lowerSpringForceChanged)
    Q_PROPERTY(float upperSpringForce READ upperSpringForce WRITE setUpperSpringForce NOTIFY upperSpringForceChanged)
    Q_PROPERTY(bool enableMotor READ enableMotor WRITE setEnableMotor NOTIFY enableMotorChanged)
    Q_PROPERTY(float maxMotorForce READ maxMotorForce WRITE setMaxMotorForce NOTIFY maxMotorForceChanged)
    Q_PROPERTY(float motorSpeed READ motorSpeed WRITE setMotorSpeed NOTIFY motorSpeedChanged)

public:
    explicit Box2DDistanceJoint(QObject *parent = nullptr);

    float length() const { return mLength; }
    void setLength(float value);

    float minLength() const { return mMinLength; }
    void setMinLength(float value);

    float maxLength() const { return mMaxLength; }
    void setMaxLength(float value);

    bool enableSpring() const { return mEnableSpring; }
    void setEnableSpring(bool value);

    bool enableLimit() const { return mEnableLimit; }
    void setEnableLimit(bool value);

    float hertz() const { return mHertz; }
    void setHertz(float value);

    float dampingRatio() const { return mDampingRatio; }
    void setDampingRatio(float value);

    float lowerSpringForce() const { return mLowerSpringForce; }
    void setLowerSpringForce(float value);

    float upperSpringForce() const { return mUpperSpringForce; }
    void setUpperSpringForce(float value);

    bool enableMotor() const { return mEnableMotor; }
    void setEnableMotor(bool value);

    float maxMotorForce() const { return mMaxMotorForce; }
    void setMaxMotorForce(float value);

    float motorSpeed() const { return mMotorSpeed; }
    void setMotorSpeed(float value);

    Q_INVOKABLE float getCurrentLength() const;
    Q_INVOKABLE float getMotorForce() const;
    Q_INVOKABLE float getSpringForce() const;

signals:
    void lowerSpringForceChanged();
    void upperSpringForceChanged();
    void enableMotorChanged();
    void maxMotorForceChanged();
    void motorSpeedChanged();
    void lengthChanged();
    void minLengthChanged();
    void maxLengthChanged();
    void enableSpringChanged();
    void enableLimitChanged();
    void hertzChanged();
    void dampingRatioChanged();

protected:
    b2JointId createJoint() override;

private:
    float mLowerSpringForce = -FLT_MAX;
    float mUpperSpringForce = FLT_MAX;
    bool mEnableMotor = false;
    float mMaxMotorForce = 0;
    float mMotorSpeed = 0;
    void configureLength(b2DistanceJointDef &def) const;
    void updateLength();

    float mLength = 0;
    bool mDefaultLength = true;
    float mMinLength = 0;
    float mMaxLength = B2_HUGE;
    bool mEnableSpring = false;
    bool mEnableLimit = false;
    float mHertz = 0;
    float mDampingRatio = 0;
};

#endif // BOX2DDISTANCEJOINT_H
