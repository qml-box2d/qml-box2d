/*
 * box2drevolutejoint.h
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

#ifndef BOX2DREVOLUTEJOINT_H
#define BOX2DREVOLUTEJOINT_H

#include "box2djoint.h"

class Box2DRevoluteJoint : public Box2DAnchoredJoint
{
    Q_OBJECT
    QML_NAMED_ELEMENT(RevoluteJoint)

    Q_PROPERTY(float referenceAngle READ referenceAngle WRITE setReferenceAngle NOTIFY referenceAngleChanged)
    Q_PROPERTY(bool enableLimit READ enableLimit WRITE setEnableLimit NOTIFY enableLimitChanged)
    Q_PROPERTY(float lowerAngle READ lowerAngle WRITE setLowerAngle NOTIFY lowerAngleChanged)
    Q_PROPERTY(float upperAngle READ upperAngle WRITE setUpperAngle NOTIFY upperAngleChanged)
    Q_PROPERTY(bool enableMotor READ enableMotor WRITE setEnableMotor NOTIFY enableMotorChanged)
    Q_PROPERTY(float motorSpeed READ motorSpeed WRITE setMotorSpeed NOTIFY motorSpeedChanged)
    Q_PROPERTY(float maxMotorTorque READ maxMotorTorque WRITE setMaxMotorTorque NOTIFY maxMotorTorqueChanged)

    Q_PROPERTY(bool enableSpring READ enableSpring WRITE setEnableSpring NOTIFY enableSpringChanged)
    Q_PROPERTY(float hertz READ hertz WRITE setHertz NOTIFY hertzChanged)
    Q_PROPERTY(float dampingRatio READ dampingRatio WRITE setDampingRatio NOTIFY dampingRatioChanged)
    Q_PROPERTY(float targetAngle READ targetAngle WRITE setTargetAngle NOTIFY targetAngleChanged)

public:
    explicit Box2DRevoluteJoint(QObject *parent = nullptr);

    float referenceAngle() const { return mReferenceAngle; }
    void setReferenceAngle(float value);

    bool enableLimit() const { return mEnableLimit; }
    void setEnableLimit(bool value);

    float lowerAngle() const { return mLowerAngle; }
    void setLowerAngle(float value);

    float upperAngle() const { return mUpperAngle; }
    void setUpperAngle(float value);

    bool enableMotor() const { return mEnableMotor; }
    void setEnableMotor(bool value);

    float motorSpeed() const { return mMotorSpeed; }
    void setMotorSpeed(float value);

    float maxMotorTorque() const { return mMaxMotorTorque; }
    void setMaxMotorTorque(float value);

    Q_INVOKABLE float getJointAngle() const;
    Q_INVOKABLE float getJointSpeed() const;

    bool enableSpring() const { return mEnableSpring; }
    void setEnableSpring(bool value);

    float hertz() const { return mHertz; }
    void setHertz(float value);

    float dampingRatio() const { return mDampingRatio; }
    void setDampingRatio(float value);

    float targetAngle() const { return mTargetAngle; }
    void setTargetAngle(float value);

    Q_INVOKABLE float getMotorTorque() const;

signals:
    void enableSpringChanged();
    void hertzChanged();
    void dampingRatioChanged();
    void targetAngleChanged();
    void referenceAngleChanged();
    void enableLimitChanged();
    void lowerAngleChanged();
    void upperAngleChanged();
    void enableMotorChanged();
    void motorSpeedChanged();
    void maxMotorTorqueChanged();

protected:
    b2JointId createJoint() override;

private:
    bool mEnableSpring = false;
    float mHertz = 0;
    float mDampingRatio = 0;
    float mTargetAngle = 0;
    float mReferenceAngle = 0;
    bool mDefaultReferenceAngle = true;
    bool mEnableLimit = false;
    float mLowerAngle = 0;
    float mUpperAngle = 0;
    bool mEnableMotor = false;
    float mMotorSpeed = 0;
    float mMaxMotorTorque = 0;
};

#endif // BOX2DREVOLUTEJOINT_H
