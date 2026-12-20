/*
 * box2dfixture.h
 * Copyright (c) 2010-2011 Thorbjørn Lindeijer <thorbjorn@lindeijer.nl>
 * Copyright (c) 2011 Daker Fernandes Pinheiro <daker.pinheiro@openbossa.org>
 * Copyright (c) 2011 Alessandro Portale <alessandro.portale@nokia.com>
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

#ifndef BOX2DFIXTURE_H
#define BOX2DFIXTURE_H

#include <QPointer>
#include <QVarLengthArray>
#include <QtQml/qqmlregistration.h>
#include <QQuickItem>
#include <QFlags>

#include <box2d/box2d.h>

class Box2DBody;
class Box2DWorld;
Q_MOC_INCLUDE("box2dbody.h")

class Box2DContact
{
    Q_GADGET
    QML_VALUE_TYPE(contact)

public:
    Box2DContact() = default;
    Box2DContact(Box2DWorld *world, b2ContactId id, bool reverse);

    Q_INVOKABLE QVariant manifold() const;

private:
    QPointer<Box2DWorld> mWorld;
    b2WorldId mWorldId = {};
    b2ContactId mId = {};
    bool mReverse = false;
};

class Box2DFixture : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Fixture)
    QML_UNCREATABLE("Base type for Box, Circle etc.")

    Q_PROPERTY(float density READ density WRITE setDensity NOTIFY densityChanged)
    Q_PROPERTY(float friction READ friction WRITE setFriction NOTIFY frictionChanged)
    Q_PROPERTY(float restitution READ restitution WRITE setRestitution NOTIFY restitutionChanged)
    Q_PROPERTY(float tangentSpeed READ tangentSpeed WRITE setTangentSpeed NOTIFY tangentSpeedChanged)
    Q_PROPERTY(bool sensor READ isSensor WRITE setSensor NOTIFY sensorChanged)
    Q_PROPERTY(CategoryFlags categories READ categories WRITE setCategories NOTIFY categoriesChanged)
    Q_PROPERTY(CategoryFlags collidesWith READ collidesWith WRITE setCollidesWith NOTIFY collidesWithChanged)
    Q_PROPERTY(QString categoryBits READ categoryBits WRITE setCategoryBits NOTIFY categoriesChanged)
    Q_PROPERTY(QString maskBits READ maskBits WRITE setMaskBits NOTIFY collidesWithChanged)
    Q_PROPERTY(int groupIndex READ groupIndex WRITE setGroupIndex NOTIFY groupIndexChanged)

    Q_PROPERTY(float rollingResistance READ rollingResistance WRITE setRollingResistance NOTIFY rollingResistanceChanged)
    Q_PROPERTY(bool enableSensorEvents READ enableSensorEvents WRITE setEnableSensorEvents NOTIFY enableSensorEventsChanged)
    Q_PROPERTY(bool enableContactEvents READ enableContactEvents WRITE setEnableContactEvents NOTIFY enableContactEventsChanged)
    Q_PROPERTY(bool enableHitEvents READ enableHitEvents WRITE setEnableHitEvents NOTIFY enableHitEventsChanged)

public:
    explicit Box2DFixture(QObject *parent = nullptr);
    ~Box2DFixture() override;

    enum CategoryFlag {Category1 = 0x0001, Category2 = 0x0002, Category3 = 0x0004, Category4 = 0x0008,
                       Category5 = 0x0010, Category6 = 0x0020, Category7 = 0x0040, Category8 = 0x0080,
                       Category9 = 0x0100, Category10 = 0x0200, Category11 = 0x0400, Category12 = 0x0800,
                       Category13 = 0x1000, Category14 = 0x2000, Category15 = 0x4000, Category16 = 0x8000,
                       All = 0xFFFF, None=0x0000};
    Q_ENUM(CategoryFlag)

    Q_DECLARE_FLAGS(CategoryFlags, CategoryFlag)
    Q_FLAG(CategoryFlags)

    float density() const;
    void setDensity(float density);

    float friction() const;
    void setFriction(float friction);

    float restitution() const;
    void setRestitution(float restitution);

    float tangentSpeed() const { return mFixtureDef.material.tangentSpeed; }
    void setTangentSpeed(float speed);

    bool isSensor() const;
    void setSensor(bool sensor);

    CategoryFlags categories() const;
    void setCategories(CategoryFlags layers);

    CategoryFlags collidesWith() const;
    void setCollidesWith(CategoryFlags layers);

    QString categoryBits() const;
    void setCategoryBits(const QString &bits);
    QString maskBits() const;
    void setMaskBits(const QString &bits);

    int groupIndex() const;
    void setGroupIndex(int groupIndex);

    void initialize(Box2DBody *body);
    void recreateFixture();
    void nullifyFixture() { mShapes.clear(); mChain = {}; }

    Q_INVOKABLE Box2DBody *getBody() const;

    float rollingResistance() const { return mFixtureDef.material.rollingResistance; }
    void setRollingResistance(float value);

    bool enableSensorEvents() const { return mFixtureDef.enableSensorEvents; }
    void setEnableSensorEvents(bool value);

    bool enableContactEvents() const { return mFixtureDef.enableContactEvents; }
    void setEnableContactEvents(bool value);

    bool enableHitEvents() const { return mFixtureDef.enableHitEvents; }
    void setEnableHitEvents(bool value);

    Q_INVOKABLE void applyWind(QPointF wind, float drag, float lift, bool wake = true);
    Q_INVOKABLE bool contains(QPointF point) const;
    Q_INVOKABLE QPointF closestPoint(QPointF point) const;
    Q_INVOKABLE QList<Box2DFixture *> sensorOverlaps() const;

signals:
    void rollingResistanceChanged();
    void enableSensorEventsChanged();
    void enableContactEventsChanged();
    void enableHitEventsChanged();
    void densityChanged();
    void frictionChanged();
    void restitutionChanged();
    void tangentSpeedChanged();
    void sensorChanged();
    void categoriesChanged();
    void collidesWithChanged();
    void groupIndexChanged();

    void beginContact(Box2DFixture *other, const Box2DContact &contact);
    void endContact(Box2DFixture *other, const Box2DContact &contact);
    void hit(Box2DFixture *other, QPointF point, QPointF normal, float approachSpeed,
             const Box2DContact &contact);

protected:
    virtual void createShape() = 0;
    void destroyShape();
    void updateMaterial();
    void updateFilter();

    void addShape(b2ShapeId shape);

    QVarLengthArray<b2ShapeId, 1> mShapes;
    b2ChainId mChain = {};
    b2ShapeDef mFixtureDef = b2DefaultShapeDef();
    QPointer<Box2DBody> mBody;
};

Q_DECLARE_OPERATORS_FOR_FLAGS(Box2DFixture::CategoryFlags)

class Box2DBox : public Box2DFixture
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Box)

    Q_PROPERTY(qreal x READ x WRITE setX NOTIFY xChanged)
    Q_PROPERTY(qreal y READ y WRITE setY NOTIFY yChanged)
    Q_PROPERTY(qreal width READ width WRITE setWidth NOTIFY widthChanged)
    Q_PROPERTY(qreal height READ height WRITE setHeight NOTIFY heightChanged)
    Q_PROPERTY(qreal rotation READ rotation WRITE setRotation NOTIFY rotationChanged)

    Q_PROPERTY(float radius READ radius WRITE setRadius NOTIFY radiusChanged)

public:
    explicit Box2DBox(QQuickItem *parent = nullptr)
        : Box2DFixture(parent)
        , mPosition(0, 0)
        , mSize(0, 0)
        , mRotation(0)
    {}

    qreal x() const { return mPosition.x(); }
    void setX(qreal x);

    qreal y() const { return mPosition.y(); }
    void setY(qreal y);

    qreal width() const { return mSize.width(); }
    void setWidth(qreal width);

    qreal height() const { return mSize.height(); }
    void setHeight(qreal height);

    qreal rotation() const { return mRotation; }
    void setRotation(qreal rotation);

    float radius() const { return mRadius; }
    void setRadius(float value);

signals:
    void radiusChanged();
    void xChanged();
    void yChanged();
    void widthChanged();
    void heightChanged();
    void rotationChanged();

protected:
    void createShape() override;

private:
    float mRadius = 0;
    QPointF mPosition;
    QSizeF mSize;
    qreal mRotation;
};


class Box2DCircle : public Box2DFixture
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Circle)

    Q_PROPERTY(qreal x READ x WRITE setX NOTIFY xChanged)
    Q_PROPERTY(qreal y READ y WRITE setY NOTIFY yChanged)
    Q_PROPERTY(float radius READ radius WRITE setRadius NOTIFY radiusChanged)

public:
    explicit Box2DCircle(QQuickItem *parent = nullptr)
        : Box2DFixture(parent)
        , mPosition(0, 0)
        , mRadius(32)
    { }

    qreal x() const { return mPosition.x(); }
    void setX(qreal x);

    qreal y() const { return mPosition.y(); }
    void setY(qreal y);

    QPointF position() const { return mPosition; }

    float radius() const { return mRadius; }
    void setRadius(float radius);

signals:
    void xChanged();
    void yChanged();
    void radiusChanged();

protected:
    void createShape() override;

private:
    QPointF mPosition;
    float mRadius;
};


class Box2DCapsule : public Box2DFixture
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Capsule)

    Q_PROPERTY(float radius READ radius WRITE setRadius NOTIFY radiusChanged)
    Q_PROPERTY(QPointF point1 READ point1 WRITE setPoint1 NOTIFY point1Changed)
    Q_PROPERTY(QPointF point2 READ point2 WRITE setPoint2 NOTIFY point2Changed)

public:
    using Box2DFixture::Box2DFixture;

    float radius() const { return mRadius; }
    void setRadius(float value);

    b2Capsule geometry(const Box2DWorld &world) const;

    QPointF point1() const { return mPoint1; }
    void setPoint1(QPointF value);

    QPointF point2() const { return mPoint2; }
    void setPoint2(QPointF value);

signals:
    void radiusChanged();
    void point1Changed();
    void point2Changed();

protected:
    void createShape() override;

private:
    float mRadius = 0;
    QPointF mPoint1;
    QPointF mPoint2;
};

class Box2DPolygon : public Box2DFixture
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Polygon)

    Q_PROPERTY(QVariantList vertices READ vertices WRITE setVertices NOTIFY verticesChanged)

    Q_PROPERTY(float radius READ radius WRITE setRadius NOTIFY radiusChanged)

public:
    explicit Box2DPolygon(QQuickItem *parent = nullptr) :
        Box2DFixture(parent)
    { }

    QVariantList vertices() const { return mVertices; }
    void setVertices(const QVariantList &vertices);

    float radius() const { return mRadius; }
    void setRadius(float value);

signals:
    void radiusChanged();
    void verticesChanged();

protected:
    void createShape() override;

private:
    float mRadius = 0;
    QVariantList mVertices;
};


class Box2DChain : public Box2DFixture
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Chain)

    Q_PROPERTY(QVariantList vertices READ vertices WRITE setVertices NOTIFY verticesChanged)
    Q_PROPERTY(bool loose READ loose WRITE setLoose NOTIFY looseChanged)
    Q_PROPERTY(bool loop READ loop WRITE setLoop NOTIFY loopChanged)
    Q_PROPERTY(QPointF prevVertex READ prevVertex WRITE setPrevVertex NOTIFY prevVertexChanged)
    Q_PROPERTY(QPointF nextVertex READ nextVertex WRITE setNextVertex NOTIFY nextVertexChanged)

public:
    explicit Box2DChain(QQuickItem *parent = nullptr);

    QVariantList vertices() const { return mVertices; }
    void setVertices(const QVariantList &vertices);

    bool loose() const { return mLoose; }
    void setLoose(bool loose);

    bool loop() const { return mLoop; }
    void setLoop(bool loop);

    QPointF prevVertex() const { return mPrevVertex; }
    void setPrevVertex(const QPointF &prevVertex);

    QPointF nextVertex() const { return mNextVertex; }
    void setNextVertex(const QPointF &nextVertex);

signals:
    void verticesChanged();
    void looseChanged();
    void loopChanged();
    void prevVertexChanged();
    void nextVertexChanged();

protected:
    void createShape() override;

private:
    QVariantList mVertices;
    QPointF mPrevVertex;
    QPointF mNextVertex;
    bool mLoose = false;
    bool mLoop;
    bool mPrevVertexFlag;
    bool mNextVertexFlag;
};


class Box2DEdge : public Box2DFixture
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Edge)

    Q_PROPERTY(QVariantList vertices READ vertices WRITE setVertices NOTIFY verticesChanged)

public:
    explicit Box2DEdge(QQuickItem *parent = nullptr) :
        Box2DFixture(parent)
    { }

    QVariantList vertices() const { return mVertices; }
    void setVertices(const QVariantList &vertices);

signals:
    void verticesChanged();

protected:
    void createShape() override;

private:
    QVariantList mVertices;
};


inline Box2DFixture *toBox2DFixture(b2ShapeId shape)
{
    if (!b2Shape_IsValid(shape))
        return nullptr;
    return static_cast<Box2DFixture *>(b2Shape_GetUserData(shape));
}

#endif // BOX2DFIXTURE_H
