/*
 * box2dprismaticjoint.h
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

#ifndef BOX2DPRISMATICJOINT_H
#define BOX2DPRISMATICJOINT_H

#include "box2djoint.h"

class Box2DPrismaticJoint : public Box2DAnchoredJoint
{
    Q_OBJECT
    QML_NAMED_ELEMENT(PrismaticJoint)

    Q_PROPERTY(QPointF localAxisA READ localAxisA WRITE setLocalAxisA NOTIFY localAxisAChanged)
    Q_PROPERTY(float referenceAngle READ referenceAngle WRITE setReferenceAngle NOTIFY referenceAngleChanged)
    Q_PROPERTY(bool enableLimit READ enableLimit WRITE setEnableLimit NOTIFY enableLimitChanged)
    Q_PROPERTY(float lowerTranslation READ lowerTranslation WRITE setLowerTranslation NOTIFY lowerTranslationChanged)
    Q_PROPERTY(float upperTranslation READ upperTranslation WRITE setUpperTranslation NOTIFY upperTranslationChanged)
    Q_PROPERTY(bool enableMotor READ enableMotor WRITE setEnableMotor NOTIFY enableMotorChanged)
    Q_PROPERTY(float motorSpeed READ motorSpeed WRITE setMotorSpeed NOTIFY motorSpeedChanged)
    Q_PROPERTY(float maxMotorForce READ maxMotorForce WRITE setMaxMotorForce NOTIFY maxMotorForceChanged)

    Q_PROPERTY(bool enableSpring READ enableSpring WRITE setEnableSpring NOTIFY enableSpringChanged)
    Q_PROPERTY(float hertz READ hertz WRITE setHertz NOTIFY hertzChanged)
    Q_PROPERTY(float dampingRatio READ dampingRatio WRITE setDampingRatio NOTIFY dampingRatioChanged)
    Q_PROPERTY(float targetTranslation READ targetTranslation WRITE setTargetTranslation NOTIFY targetTranslationChanged)

public:
    explicit Box2DPrismaticJoint(QObject *parent = nullptr);

    QPointF localAxisA() const { return mLocalAxisA; }
    void setLocalAxisA(QPointF value);

    float referenceAngle() const { return mReferenceAngle; }
    void setReferenceAngle(float value);

    bool enableLimit() const { return mEnableLimit; }
    void setEnableLimit(bool value);

    float lowerTranslation() const { return mLowerTranslation; }
    void setLowerTranslation(float value);

    float upperTranslation() const { return mUpperTranslation; }
    void setUpperTranslation(float value);

    bool enableMotor() const { return mEnableMotor; }
    void setEnableMotor(bool value);

    float motorSpeed() const { return mMotorSpeed; }
    void setMotorSpeed(float value);

    float maxMotorForce() const { return mMaxMotorForce; }
    void setMaxMotorForce(float value);

    Q_INVOKABLE float getJointTranslation() const;
    Q_INVOKABLE float getJointSpeed() const;

    bool enableSpring() const { return mEnableSpring; }
    void setEnableSpring(bool value);

    float hertz() const { return mHertz; }
    void setHertz(float value);

    float dampingRatio() const { return mDampingRatio; }
    void setDampingRatio(float value);

    float targetTranslation() const { return mTargetTranslation; }
    void setTargetTranslation(float value);

    Q_INVOKABLE float getMotorForce() const;

signals:
    void enableSpringChanged();
    void hertzChanged();
    void dampingRatioChanged();
    void targetTranslationChanged();
    void localAxisAChanged();
    void referenceAngleChanged();
    void enableLimitChanged();
    void lowerTranslationChanged();
    void upperTranslationChanged();
    void enableMotorChanged();
    void motorSpeedChanged();
    void maxMotorForceChanged();

protected:
    b2JointId createJoint() override;

private:
    bool mEnableSpring = false;
    float mHertz = 0;
    float mDampingRatio = 0;
    float mTargetTranslation = 0;
    QPointF mLocalAxisA = {1, 0};
    float mReferenceAngle = 0;
    bool mDefaultReferenceAngle = true;
    bool mEnableLimit = false;
    float mLowerTranslation = 0;
    float mUpperTranslation = 0;
    bool mEnableMotor = false;
    float mMotorSpeed = 0;
    float mMaxMotorForce = 0;
};

#endif // BOX2DPRISMATICJOINT_H
