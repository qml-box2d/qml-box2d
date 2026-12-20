/*
 * box2dfixture.cpp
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

#include "box2dfixture.h"

#include "box2dbody.h"
#include "box2dworld.h"

#include <QDebug>

#include <limits>
#include <utility>

Box2DContact::Box2DContact(Box2DWorld *world, b2ContactId id, bool reverse)
    : mWorld(world)
    , mWorldId(world->world())
    , mId(id)
    , mReverse(reverse)
{}

QVariant Box2DContact::manifold() const
{
    // Changing workerCount recreates the native world and can reuse contact IDs.
    if (B2_IS_NULL(mId) || !mWorld || !b2World_IsValid(mWorldId) || !b2Contact_IsValid(mId))
        return QVariant::fromValue(nullptr);

    const auto data = b2Contact_GetData(mId);
    const auto &manifold = data.manifold;
    if (!manifold.pointCount)
        return QVariant::fromValue(nullptr);

    // Match Box2D's hit events. A static body's anchor stays in place during the step.
    const auto bodyA = b2Shape_GetBody(data.shapeIdA);
    const auto bodyB = b2Shape_GetBody(data.shapeIdB);
    const bool useB = b2Body_GetType(bodyA) != b2_staticBody
            && b2Body_GetType(bodyB) == b2_staticBody;
    const auto center = b2Body_GetWorldCenter(useB ? bodyB : bodyA);
    QVariantList points;
    points.reserve(manifold.pointCount);
    for (int i = 0; i < manifold.pointCount; ++i) {
        const auto &p = manifold.points[i];
        const auto position = b2OffsetPos(center, useB ? p.anchorB : p.anchorA);
        points.append(QVariantMap{
            {QStringLiteral("position"), mWorld->toPixels(position)},
            {QStringLiteral("anchor"), mWorld->toPixels(mReverse ? p.anchorB : p.anchorA)},
            {QStringLiteral("otherAnchor"), mWorld->toPixels(mReverse ? p.anchorA : p.anchorB)},
            {QStringLiteral("separation"), mWorld->toPixels(p.separation)},
            {QStringLiteral("normalImpulse"), p.normalImpulse},
            {QStringLiteral("tangentImpulse"), p.tangentImpulse},
            {QStringLiteral("totalNormalImpulse"), p.totalNormalImpulse},
            {QStringLiteral("normalVelocity"), p.normalVelocity},
            {QStringLiteral("id"), p.id},
            {QStringLiteral("persisted"), p.persisted},
        });
    }

    const QPointF normal = invertY(manifold.normal);
    return QVariantMap{
        {QStringLiteral("normal"), mReverse ? -normal : normal},
        {QStringLiteral("rollingImpulse"), mReverse ? -manifold.rollingImpulse : manifold.rollingImpulse},
        {QStringLiteral("points"), points},
    };
}

Box2DFixture::Box2DFixture(QObject *parent) :
    QObject(parent)
{
    mFixtureDef.userData = this;
    mFixtureDef.density = 0;
    mFixtureDef.material.friction = 0.2f;
    mFixtureDef.enableContactEvents = true;
    mFixtureDef.enableSensorEvents = true;
    mFixtureDef.enableHitEvents = true;
}

Box2DFixture::~Box2DFixture()
{
    destroyShape();
}

void Box2DFixture::addShape(b2ShapeId shape)
{
    if (B2_IS_NON_NULL(shape))
        mShapes.append(shape);
}

void Box2DFixture::destroyShape()
{
    if (B2_IS_NON_NULL(mChain)) {
        b2DestroyChain(mChain);
    } else {
        for (auto shape : std::as_const(mShapes))
            b2DestroyShape(shape, true);
    }
    nullifyFixture();
}

void Box2DFixture::updateMaterial()
{
    for (auto shape : std::as_const(mShapes))
        b2Shape_SetSurfaceMaterial(shape, &mFixtureDef.material);
}

void Box2DFixture::updateFilter()
{
    for (auto shape : std::as_const(mShapes))
        b2Shape_SetFilter(shape, mFixtureDef.filter);
}

void Box2DFixture::setRollingResistance(float value)
{
    if (!qIsFinite(value) || value < 0 || rollingResistance() == value)
        return;
    mFixtureDef.material.rollingResistance = value;
    updateMaterial();
    emit rollingResistanceChanged();
}

void Box2DFixture::setEnableSensorEvents(bool value)
{
    if (enableSensorEvents() == value)
        return;
    mFixtureDef.enableSensorEvents = value;
    for (auto shape : std::as_const(mShapes))
        b2Shape_EnableSensorEvents(shape, value);
    emit enableSensorEventsChanged();
}

void Box2DFixture::setEnableContactEvents(bool value)
{
    if (enableContactEvents() == value)
        return;
    mFixtureDef.enableContactEvents = value;
    for (auto shape : std::as_const(mShapes))
        b2Shape_EnableContactEvents(shape, value);
    emit enableContactEventsChanged();
}

void Box2DFixture::setEnableHitEvents(bool value)
{
    if (enableHitEvents() == value)
        return;
    mFixtureDef.enableHitEvents = value;
    for (auto shape : std::as_const(mShapes))
        b2Shape_EnableHitEvents(shape, value);
    emit enableHitEventsChanged();
}

void Box2DFixture::applyWind(QPointF wind, float drag, float lift, bool wake)
{
    if (mShapes.isEmpty() || !b2IsValidVec2(invertY(wind)) || !qIsFinite(drag) || !qIsFinite(lift))
        return;
    const auto body = mBody->body();
    if (!b2Body_IsEnabled(body) || b2Body_GetType(body) != b2_dynamicBody)
        return;

    const auto type = b2Shape_GetType(mShapes.first());
    if (type == b2_segmentShape || type == b2_chainSegmentShape)
        return;

    // In 3.2.0 b2Shape_ApplyWind takes a pointer to the sleeping body's
    // simulation data before waking it, which can move that data.
    if (wake && !b2Body_IsAwake(body))
        b2Body_SetAwake(body, true);
    for (auto shape : std::as_const(mShapes))
        b2Shape_ApplyWind(shape, invertY(wind), drag, lift, false);
}

bool Box2DFixture::contains(QPointF point) const
{
    for (auto shape : mShapes) {
        if (b2Shape_TestPoint(shape, mBody->world()->toPosition(point)))
            return true;
    }
    return false;
}

QPointF Box2DFixture::closestPoint(QPointF point) const
{
    QPointF closest;
    qreal minimum = std::numeric_limits<qreal>::max();
    for (auto shape : mShapes) {
        auto *world = mBody->world();
        const auto candidate = world->toPixels(b2Shape_GetClosestPoint(shape, world->toPosition(point)));
        const auto delta = candidate - point;
        const auto distance = QPointF::dotProduct(delta, delta);
        if (distance < minimum) {
            closest = candidate;
            minimum = distance;
        }
    }
    return closest;
}

QList<Box2DFixture *> Box2DFixture::sensorOverlaps() const
{
    QList<Box2DFixture *> result;
    for (auto shape : mShapes) {
        QVarLengthArray<b2ShapeId> ids(b2Shape_GetSensorCapacity(shape));
        const int count = b2Shape_GetSensorData(shape, ids.data(), ids.size());
        for (int i = 0; i < count; ++i) {
            auto *fixture = toBox2DFixture(ids[i]);
            if (fixture && !result.contains(fixture))
                result.append(fixture);
        }
    }
    return result;
}

void Box2DFixture::setTangentSpeed(float speed)
{
    if (tangentSpeed() == speed || !qIsFinite(speed))
        return;
    mFixtureDef.material.tangentSpeed = speed;
    updateMaterial();
    emit tangentSpeedChanged();
}

float Box2DFixture::density() const
{
    return mFixtureDef.density;
}

void Box2DFixture::setDensity(float density)
{
    if (density < 0 || !qIsFinite(density) || this->density() == density)
        return;

    mFixtureDef.density = density;
    for (auto shape : std::as_const(mShapes))
        b2Shape_SetDensity(shape, density, true);
    emit densityChanged();
}

float Box2DFixture::friction() const
{
    return mFixtureDef.material.friction;
}

void Box2DFixture::setFriction(float friction)
{
    if (friction < 0 || !qIsFinite(friction) || this->friction() == friction)
        return;

    mFixtureDef.material.friction = friction;
    updateMaterial();
    emit frictionChanged();
}

float Box2DFixture::restitution() const
{
    return mFixtureDef.material.restitution;
}

void Box2DFixture::setRestitution(float restitution)
{
    if (restitution < 0 || !qIsFinite(restitution) || this->restitution() == restitution)
        return;

    mFixtureDef.material.restitution = restitution;
    updateMaterial();
    emit restitutionChanged();
}

bool Box2DFixture::isSensor() const
{
    return mFixtureDef.isSensor;
}

void Box2DFixture::setSensor(bool sensor)
{
    if (mFixtureDef.isSensor == sensor)
        return;

    mFixtureDef.isSensor = sensor;
    recreateFixture();
    emit sensorChanged();
}

Box2DFixture::CategoryFlags Box2DFixture::categories() const
{
    return CategoryFlags::fromInt(quint16(mFixtureDef.filter.categoryBits));
}

void Box2DFixture::setCategories(CategoryFlags layers)
{
    const quint64 bits = layers == All ? B2_DEFAULT_MASK_BITS : quint16(layers.toInt());
    if (mFixtureDef.filter.categoryBits == bits)
        return;

    mFixtureDef.filter.categoryBits = bits;
    updateFilter();
    emit categoriesChanged();
}

QString Box2DFixture::categoryBits() const
{
    return QStringLiteral("0x") + QString::number(mFixtureDef.filter.categoryBits, 16);
}

void Box2DFixture::setCategoryBits(const QString &bits)
{
    bool ok;
    const auto value = bits.toULongLong(&ok, 0);
    if (!ok || mFixtureDef.filter.categoryBits == value)
        return;

    mFixtureDef.filter.categoryBits = value;
    updateFilter();
    emit categoriesChanged();
}

Box2DFixture::CategoryFlags Box2DFixture::collidesWith() const
{
    return CategoryFlags::fromInt(quint16(mFixtureDef.filter.maskBits));
}

void Box2DFixture::setCollidesWith(CategoryFlags layers)
{
    const quint64 bits = layers == All ? B2_DEFAULT_MASK_BITS : quint16(layers.toInt());
    if (mFixtureDef.filter.maskBits == bits)
        return;

    mFixtureDef.filter.maskBits = bits;
    updateFilter();
    emit collidesWithChanged();
}

QString Box2DFixture::maskBits() const
{
    return QStringLiteral("0x") + QString::number(mFixtureDef.filter.maskBits, 16);
}

void Box2DFixture::setMaskBits(const QString &bits)
{
    bool ok;
    const auto value = bits.toULongLong(&ok, 0);
    if (!ok || mFixtureDef.filter.maskBits == value)
        return;

    mFixtureDef.filter.maskBits = value;
    updateFilter();
    emit collidesWithChanged();
}

int Box2DFixture::groupIndex() const
{
    return mFixtureDef.filter.groupIndex;
}

void Box2DFixture::setGroupIndex(int groupIndex)
{
    if (mFixtureDef.filter.groupIndex == groupIndex)
        return;

    mFixtureDef.filter.groupIndex = groupIndex;
    updateFilter();

    emit groupIndexChanged();
}

void Box2DFixture::initialize(Box2DBody *body)
{
    mBody = body;
    recreateFixture();
}

void Box2DFixture::recreateFixture()
{
    destroyShape();
    if (mBody && B2_IS_NON_NULL(mBody->body()))
        createShape();
}

Box2DBody *Box2DFixture::getBody() const
{
    return mBody;
}

//=================== BOX =======================

void Box2DBox::setX(qreal x)
{
    if (mPosition.x() == x)
        return;
    mPosition.setX(x);
    recreateFixture();
    emit xChanged();
}

void Box2DBox::setY(qreal y)
{
    if (mPosition.y() == y)
        return;
    mPosition.setY(y);
    recreateFixture();
    emit yChanged();
}

void Box2DBox::setWidth(qreal width)
{
    if (mSize.width() == width)
        return;
    mSize.setWidth(width);
    recreateFixture();
    emit widthChanged();
}

void Box2DBox::setHeight(qreal height)
{
    if (mSize.height() == height)
        return;
    mSize.setHeight(height);
    recreateFixture();
    emit heightChanged();
}

void Box2DBox::setRotation(qreal rotation)
{
    if (mRotation == rotation)
        return;
    mRotation = rotation;
    recreateFixture();
    emit rotationChanged();
}

void Box2DBox::setRadius(float value)
{
    if (!qIsFinite(value) || value < 0 || radius() == value)
        return;
    mRadius = value;
    recreateFixture();
    emit radiusChanged();
}

void Box2DBox::createShape()
{
    const qreal halfWidth = width() * 0.5;
    const qreal halfHeight = height() * 0.5;
    const QPointF center(x() + halfWidth,
                         y() + halfHeight);

    if (halfWidth <= 0 || halfHeight <= 0)
        return;

    auto *world = mBody->world();
    const float hx = qMax(world->toMeters(halfWidth), B2_LINEAR_SLOP);
    const float hy = qMax(world->toMeters(halfHeight), B2_LINEAR_SLOP);
    const float radius = qMin(world->toMeters(mRadius), qMin(hx, hy) - B2_LINEAR_SLOP);
    const auto box = b2MakeOffsetRoundedBox(hx - radius, hy - radius, world->toMeters(center),
                                            b2MakeRot(toRadians(rotation())), radius);
    addShape(b2CreatePolygonShape(mBody->body(), &mFixtureDef, &box));
}

//=================== CIRCLE =======================

void Box2DCircle::setX(qreal x)
{
    if (mPosition.x() == x)
        return;
    mPosition.setX(x);
    recreateFixture();
    emit xChanged();
}

void Box2DCircle::setY(qreal y)
{
    if (mPosition.y() == y)
        return;
    mPosition.setY(y);
    recreateFixture();
    emit yChanged();
}

void Box2DCircle::setRadius(float radius)
{
    if (mRadius == radius)
        return;
    mRadius = radius;
    recreateFixture();
    emit radiusChanged();
}

void Box2DCircle::createShape()
{
    if (radius() <= 0)
        return;

    auto *world = mBody->world();
    const b2Circle circle = {world->toMeters(position() + QPointF(radius(), radius())),
                             world->toMeters(radius())};
    addShape(b2CreateCircleShape(mBody->body(), &mFixtureDef, &circle));
}

//=================== POLYGON =======================

void Box2DCapsule::setRadius(float value)
{
    if (!qIsFinite(value) || value < 0 || radius() == value)
        return;
    mRadius = value;
    recreateFixture();
    emit radiusChanged();
}

void Box2DCapsule::setPoint1(QPointF value)
{
    if (!b2IsValidVec2(invertY(value)) || point1() == value)
        return;
    mPoint1 = value;
    recreateFixture();
    emit point1Changed();
}

void Box2DCapsule::setPoint2(QPointF value)
{
    if (!b2IsValidVec2(invertY(value)) || point2() == value)
        return;
    mPoint2 = value;
    recreateFixture();
    emit point2Changed();
}

b2Capsule Box2DCapsule::geometry(const Box2DWorld &world) const
{
    return {world.toMeters(mPoint1), world.toMeters(mPoint2), world.toMeters(mRadius)};
}

void Box2DCapsule::createShape()
{
    if (mRadius <= 0)
        return;
    const auto capsule = geometry(*mBody->world());
    addShape(b2CreateCapsuleShape(mBody->body(), &mFixtureDef, &capsule));
}

void Box2DPolygon::setVertices(const QVariantList &vertices)
{
    if (vertices == mVertices)
        return;

    mVertices = vertices;
    recreateFixture();
    emit verticesChanged();
}

void Box2DPolygon::setRadius(float value)
{
    if (!qIsFinite(value) || value < 0 || radius() == value)
        return;
    mRadius = value;
    recreateFixture();
    emit radiusChanged();
}

void Box2DPolygon::createShape()
{
    const int count = mVertices.length();
    if (count < 3 || count > B2_MAX_POLYGON_VERTICES) {
        qWarning() << "Polygon: Invalid number of vertices:" << count;
        return;
    }

    b2Vec2 vertices[B2_MAX_POLYGON_VERTICES];
    for (int i = 0; i < count; ++i)
        vertices[i] = mBody->world()->toMeters(mVertices.at(i).toPointF());

    const auto hull = b2ComputeHull(vertices, count);
    if (hull.count < 3 || !b2ValidateHull(&hull)) {
        qWarning() << "Polygon: cannot form a convex hull";
        return;
    }
    const auto polygon = b2MakePolygon(&hull, mBody->world()->toMeters(mRadius));
    addShape(b2CreatePolygonShape(mBody->body(), &mFixtureDef, &polygon));
}

//=================== CHAIN =======================

Box2DChain::Box2DChain(QQuickItem *parent) :
    Box2DFixture(parent),
    mLoop(false),
    mPrevVertexFlag(false),
    mNextVertexFlag(false)
{
}

void Box2DChain::setVertices(const QVariantList &vertices)
{
    if (vertices == mVertices)
        return;

    mVertices = vertices;
    recreateFixture();
    emit verticesChanged();
}

void Box2DChain::setLoose(bool loose)
{
    if (mLoose == loose)
        return;
    mLoose = loose;
    recreateFixture();
    emit looseChanged();
}

void Box2DChain::setLoop(bool loop)
{
    if (mLoop == loop)
        return;

    mLoop = loop;
    recreateFixture();
    emit loopChanged();
}

void Box2DChain::setPrevVertex(const QPointF &prevVertex)
{
    if (mPrevVertexFlag && mPrevVertex == prevVertex)
        return;

    mPrevVertex = prevVertex;
    mPrevVertexFlag = true;
    recreateFixture();
    emit prevVertexChanged();
}

void Box2DChain::setNextVertex(const QPointF &nextVertex)
{
    if (mNextVertexFlag && mNextVertex == nextVertex)
        return;

    mNextVertex = nextVertex;
    mNextVertexFlag = true;
    recreateFixture();
    emit nextVertexChanged();
}

void Box2DChain::createShape()
{
    const int count = mVertices.length();

    if (count < 2 || (mLoop && count < 3)) {
        qWarning() << "Chain: Invalid number of vertices:" << count;
        return;
    }

    QList<b2Vec2> vertices(count);

    for (int i = 0; i < count; ++i) {
        vertices[i] = mBody->world()->toMeters(mVertices.at(i).toPointF());

        if (i > 0) {
            if (b2DistanceSquared(vertices[i - 1], vertices[i]) <= B2_LINEAR_SLOP * B2_LINEAR_SLOP) {
                qWarning() << "Chain: vertices are too close together";
                return;
            }
        }
    }

    auto def = b2DefaultChainDef();
    def.points = vertices.data();
    def.pointCount = count;
    def.isLoop = mLoop;
    def.filter = mFixtureDef.filter;
    def.userData = this;
    def.enableSensorEvents = enableSensorEvents();
    def.materials = &mFixtureDef.material;
    def.materialCount = 1;
    if (mLoop) {
        if (b2Distance(vertices[0], vertices[count - 1]) <= B2_LINEAR_SLOP) {
            qWarning() << "Chain: loop endpoints are too close together";
            return;
        }
    } else {
        // Extend the end segments unless explicit ghost vertices were supplied.
        def.ghost1 = mPrevVertexFlag ? mBody->world()->toMeters(mPrevVertex)
                                     : b2Sub(b2MulSV(2, vertices[0]), vertices[1]);
        def.ghost2 = mNextVertexFlag ? mBody->world()->toMeters(mNextVertex)
                                     : b2Sub(b2MulSV(2, vertices[count - 1]), vertices[count - 2]);
        if (b2Distance(def.ghost1, vertices[0]) <= B2_LINEAR_SLOP
            || b2Distance(def.ghost2, vertices[count - 1]) <= B2_LINEAR_SLOP) {
            qWarning() << "Chain: ghost vertex too close to endpoint";
            return;
        }
    }

    // A native chain can trigger other sensors but cannot be a sensor
    // itself. In that case create its one-sided segments individually.
    if (mLoose || isSensor()) {
        for (int i = 0; i < (mLoop ? count : count - 1); ++i) {
            b2ChainSegment segment = {};
            segment.ghost1 = i == 0 && !mLoop ? def.ghost1 : vertices[(i + count - 1) % count];
            segment.segment = {vertices[i], vertices[(i + 1) % count]};
            segment.ghost2 = i + 2 == count && !mLoop ? def.ghost2 : vertices[(i + 2) % count];
            addShape(b2CreateChainSegmentShape(mBody->body(), &mFixtureDef, &segment));
        }
        return;
    }

    mChain = b2CreateChain(mBody->body(), &def);
    if (B2_IS_NULL(mChain))
        return;
    mShapes.resize(b2Chain_GetSegmentCount(mChain));
    b2Chain_GetSegments(mChain, mShapes.data(), mShapes.size());
    for (auto segment : std::as_const(mShapes)) {
        b2Shape_EnableContactEvents(segment, enableContactEvents());
        b2Shape_EnableHitEvents(segment, enableHitEvents());
    }
}

//=================== EDGE =======================

void Box2DEdge::setVertices(const QVariantList &vertices)
{
    if (vertices == mVertices)
        return;

    mVertices = vertices;
    recreateFixture();
    emit verticesChanged();
}

void Box2DEdge::createShape()
{
    const int count = mVertices.length();
    if (count != 2) {
        qWarning() << "Edge: Invalid number of vertices:" << count;
        return;
    }
    const b2Vec2 vertex1 = mBody->world()->toMeters(mVertices.at(0).toPointF());
    const b2Vec2 vertex2 = mBody->world()->toMeters(mVertices.at(1).toPointF());
    if (b2DistanceSquared(vertex1, vertex2) <= B2_LINEAR_SLOP * B2_LINEAR_SLOP) {
        qWarning() << "Edge: vertices are too close together";
        return;
    }
    const b2Segment segment = {vertex1, vertex2};
    addShape(b2CreateSegmentShape(mBody->body(), &mFixtureDef, &segment));
}
