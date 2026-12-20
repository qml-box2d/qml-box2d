// SPDX-License-Identifier: Zlib

#ifndef BOX2DFILTERJOINT_H
#define BOX2DFILTERJOINT_H

#include "box2djoint.h"

class Box2DFilterJoint : public Box2DJoint
{
    Q_OBJECT
    QML_NAMED_ELEMENT(FilterJoint)

public:
    explicit Box2DFilterJoint(QObject *parent = nullptr);

protected:
    b2JointId createJoint() override;
};

#endif // BOX2DFILTERJOINT_H
