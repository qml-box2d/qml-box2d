/*
 * box2djoint.h
 * Copyright (c) 2011 Joonas Erkinheimo <joonas.erkinheimo@nokia.com>
 * Copyright (c) 2011 Thorbjørn Lindeijer <thorbjorn@lindeijer.nl>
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

#ifndef BOX2DJOINT_H
#define BOX2DJOINT_H

#include <QPointer>
#include <QtQml/qqmlregistration.h>
#include <QObject>
#include <QPointF>
#include <QQmlParserStatus>

#include <box2d/box2d.h>

class Box2DBody;
class Box2DWorld;

class Box2DJoint : public QObject, public QQmlParserStatus
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Joint)
    QML_UNCREATABLE("Base type for DistanceJoint, RevoluteJoint etc.")
    Q_INTERFACES(QQmlParserStatus)

    Q_PROPERTY(JointType jointType READ jointType CONSTANT)
    Q_PROPERTY(bool collideConnected READ collideConnected WRITE setCollideConnected NOTIFY collideConnectedChanged)
    Q_PROPERTY(Box2DBody *bodyA READ bodyA WRITE setBodyA NOTIFY bodyAChanged)
    Q_PROPERTY(Box2DBody *bodyB READ bodyB WRITE setBodyB NOTIFY bodyBChanged)

public:
    enum JointType {
        UnknownJoint,
        RevoluteJoint,
        PrismaticJoint,
        DistanceJoint,
        MouseJoint,
        WheelJoint,
        WeldJoint,
        FrictionJoint,
        MotorJoint
    };
    Q_ENUM(JointType)

    Box2DJoint(JointType jointType, QObject *parent = nullptr);
    ~Box2DJoint() override;

    JointType jointType() const;

    bool collideConnected() const;
    void setCollideConnected(bool collideConnected);

    Box2DBody *bodyA() const;
    void setBodyA(Box2DBody *bodyA);

    Box2DBody *bodyB() const;
    void setBodyB(Box2DBody *bodyB);

    void initialize();

    void nullifyJoint();
    Box2DWorld *world() const;
    b2JointId joint() const { return mJoint; }
    bool hasJoint() const { return B2_IS_NON_NULL(mJoint); }

    Q_INVOKABLE QPointF getReactionForce() const;
    Q_INVOKABLE float getReactionTorque() const;

    // QQmlParserStatus interface
    void classBegin() override {}
    void componentComplete() override;

protected:
    virtual b2JointId createJoint() = 0;
    void initializeJointDef(b2JointDef &def);
    void wakeBodies() const;

signals:
    void collideConnectedChanged();
    void bodyAChanged();
    void bodyBChanged();
    void created();

private:
    QMetaObject::Connection mBodyACreated;
    QMetaObject::Connection mBodyBCreated;
    JointType mJointType;
    bool mCollideConnected;
    bool mComponentComplete;
    QPointer<Box2DBody> mBodyA;
    QPointer<Box2DBody> mBodyB;
    QPointer<Box2DWorld> mWorld;
    b2JointId mJoint = {};
};

inline Box2DJoint::JointType Box2DJoint::jointType() const
{
    return mJointType;
}

inline bool Box2DJoint::collideConnected() const
{
    return mCollideConnected;
}

class Box2DAnchoredJoint : public Box2DJoint
{
    Q_OBJECT
    QML_ANONYMOUS
    Q_PROPERTY(QPointF localAnchorA READ localAnchorA WRITE setLocalAnchorA NOTIFY localAnchorAChanged)
    Q_PROPERTY(QPointF localAnchorB READ localAnchorB WRITE setLocalAnchorB NOTIFY localAnchorBChanged)

public:
    using Box2DJoint::Box2DJoint;

    QPointF localAnchorA() const { return mAnchorA; }
    QPointF localAnchorB() const { return mAnchorB; }
    void setLocalAnchorA(QPointF point);
    void setLocalAnchorB(QPointF point);

signals:
    void localAnchorAChanged();
    void localAnchorBChanged();

protected:
    enum AnchorMode { Coincident, Centers };
    void initializeFrames(b2JointDef &def, AnchorMode mode = Coincident);
    void setReference(b2JointDef &def, bool automatic, float degrees) const;

private:
    QPointF mAnchorA;
    QPointF mAnchorB;
    bool mDefaultAnchorA = true;
    bool mDefaultAnchorB = true;
};

#endif // BOX2DJOINT_H
