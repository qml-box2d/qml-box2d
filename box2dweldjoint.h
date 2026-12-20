/*
 * box2dweldjoint.h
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

#ifndef BOX2DWELDJOINT_H
#define BOX2DWELDJOINT_H

#include "box2djoint.h"

class Box2DWeldJoint : public Box2DAnchoredJoint
{
    Q_OBJECT
    QML_NAMED_ELEMENT(WeldJoint)

    Q_PROPERTY(float referenceAngle READ referenceAngle WRITE setReferenceAngle NOTIFY referenceAngleChanged)
    Q_PROPERTY(float linearHertz READ linearHertz WRITE setLinearHertz NOTIFY linearHertzChanged)
    Q_PROPERTY(float linearDampingRatio READ linearDampingRatio WRITE setLinearDampingRatio NOTIFY linearDampingRatioChanged)
    Q_PROPERTY(float angularHertz READ angularHertz WRITE setAngularHertz NOTIFY angularHertzChanged)
    Q_PROPERTY(float angularDampingRatio READ angularDampingRatio WRITE setAngularDampingRatio NOTIFY angularDampingRatioChanged)

public:
    explicit Box2DWeldJoint(QObject *parent = nullptr);

    float referenceAngle() const { return mReferenceAngle; }
    void setReferenceAngle(float value);

    float linearHertz() const { return mLinearHertz; }
    void setLinearHertz(float value);

    float linearDampingRatio() const { return mLinearDampingRatio; }
    void setLinearDampingRatio(float value);

    float angularHertz() const { return mAngularHertz; }
    void setAngularHertz(float value);

    float angularDampingRatio() const { return mAngularDampingRatio; }
    void setAngularDampingRatio(float value);

signals:
    void referenceAngleChanged();
    void linearHertzChanged();
    void linearDampingRatioChanged();
    void angularHertzChanged();
    void angularDampingRatioChanged();

protected:
    b2JointId createJoint() override;

private:
    float mReferenceAngle = 0;
    bool mDefaultReferenceAngle = true;
    float mLinearHertz = 0;
    float mLinearDampingRatio = 0;
    float mAngularHertz = 0;
    float mAngularDampingRatio = 0;
};

#endif // BOX2DWELDJOINT_H
