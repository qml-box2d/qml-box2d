/*
 * box2dfrictionjoint.h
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

#ifndef BOX2DFRICTIONJOINT_H
#define BOX2DFRICTIONJOINT_H

#include "box2djoint.h"

class Box2DFrictionJoint : public Box2DAnchoredJoint
{
    Q_OBJECT
    QML_NAMED_ELEMENT(FrictionJoint)

    Q_PROPERTY(float maxForce READ maxForce WRITE setMaxForce NOTIFY maxForceChanged)
    Q_PROPERTY(float maxTorque READ maxTorque WRITE setMaxTorque NOTIFY maxTorqueChanged)

public:
    explicit Box2DFrictionJoint(QObject *parent = nullptr);

    float maxForce() const { return mMaxForce; }
    void setMaxForce(float value);

    float maxTorque() const { return mMaxTorque; }
    void setMaxTorque(float value);

signals:
    void maxForceChanged();
    void maxTorqueChanged();

protected:
    b2JointId createJoint() override;

private:
    float mMaxForce = 0;
    float mMaxTorque = 0;
};

#endif // BOX2DFRICTIONJOINT_H
