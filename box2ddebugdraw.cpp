/*
 * box2ddebugdraw.cpp
 * Copyright (c) 2010 Thorbjørn Lindeijer <thorbjorn@lindeijer.nl>
 * Copyright (c) 2014 Moukhlynin Ruslan <ruslan@khvmntk.ru>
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

#define CIRCLE_SEGMENTS_COUNT 32
#define LINE_WIDTH 1

#include "box2ddebugdraw.h"

#include "box2dworld.h"
#include "box2dreplay.h"

#include <box2d/box2d.h>

#include <QPainter>
#include <QSGNode>
#include <QSGFlatColorMaterial>
#include <QSGSimpleRectNode>
#include <QtCore/qmath.h>
#include <QVarLengthArray>

#include <cmath>

class DebugDraw
{
public:
    DebugDraw(QSGNode *root, float pixelsPerMeter);

    void draw(Box2DDebugDraw::DebugFlags flags, b2WorldId world, b2Replay *replay);

    void DrawPolygon(b2WorldTransform xf, const b2Vec2 *vertices, int vertexCount,
                     b2HexColor color);
    void DrawSolidPolygon(b2WorldTransform xf, const b2Vec2 *vertices, int vertexCount,
                          b2HexColor color);
    void DrawRoundedPolygon(b2WorldTransform xf, const b2Vec2 *vertices, int count,
                            float radius, b2HexColor color);
    void DrawCircle(const b2Pos &center, float radius,
                    b2HexColor color);
    void DrawSolidCircle(const b2Pos &center, float radius,
                         const b2Vec2 &axis, b2HexColor color);
    void DrawSegment(const b2Pos &p1, const b2Pos &p2,
                     b2HexColor color);
    void DrawTransform(const b2WorldTransform &xf);
    void DrawPoint(const b2Pos &p, float size, b2HexColor color);

    void setAxisScale(qreal axisScale);

private:
    QSGNode *mRoot;
    float mPixelsPerMeter;
    float toPixels(float length) const { return length * mPixelsPerMeter; }

    template<typename Point>
    QPointF toPixels(Point p) const
    {
        return {p.x * mPixelsPerMeter, -p.y * mPixelsPerMeter};
    }

    qreal mAxisScale;

    QSGNode *createNode(QSGGeometry *geometry, const QColor &color, QSGNode *parent = nullptr);
};

DebugDraw::DebugDraw(QSGNode *root, float pixelsPerMeter) :
    mRoot(root),
    mPixelsPerMeter(pixelsPerMeter)
{
}

void DebugDraw::draw(Box2DDebugDraw::DebugFlags flags, b2WorldId world, b2Replay *replay)
{
    auto draw = b2DefaultDebugDraw();
    draw.context = this;
    draw.drawShapes = flags.testFlag(Box2DDebugDraw::Shape);
    draw.drawJoints = flags.testFlag(Box2DDebugDraw::Joint);
    draw.drawBounds = flags.testFlag(Box2DDebugDraw::AABB);
    draw.drawContacts = flags.testAnyFlags(Box2DDebugDraw::Pair | Box2DDebugDraw::GraphColors
                                           | Box2DDebugDraw::ContactNormals | Box2DDebugDraw::ContactForces
                                           | Box2DDebugDraw::FrictionForces);
    draw.drawChainNormals = flags.testFlag(Box2DDebugDraw::ChainNormals);
    draw.drawJointExtras = flags.testFlag(Box2DDebugDraw::JointExtras);
    draw.drawGraphColors = flags.testFlag(Box2DDebugDraw::GraphColors);
    draw.drawContactNormals = flags.testFlag(Box2DDebugDraw::ContactNormals);
    draw.drawContactForces = flags.testFlag(Box2DDebugDraw::ContactForces);
    draw.drawFrictionForces = flags.testFlag(Box2DDebugDraw::FrictionForces);
    draw.drawIslands = flags.testFlag(Box2DDebugDraw::Islands);
    draw.drawMass = flags.testFlag(Box2DDebugDraw::CenterOfMass);

    draw.DrawPolygonFcn = [](b2WorldTransform xf, const b2Vec2 *vertices, int count,
                             b2HexColor color, void *ctx) {
        static_cast<DebugDraw *>(ctx)->DrawPolygon(xf, vertices, count, color);
    };
    draw.DrawSolidPolygonFcn = [](b2WorldTransform xf, const b2Vec2 *vertices, int count,
                                  float radius, b2HexColor color, void *ctx) {
        auto *draw = static_cast<DebugDraw *>(ctx);
        if (radius > 0)
            draw->DrawRoundedPolygon(xf, vertices, count, radius, color);
        else
            draw->DrawSolidPolygon(xf, vertices, count, color);
    };
    draw.DrawCircleFcn = [](b2Pos center, float radius, b2HexColor color, void *ctx) {
        static_cast<DebugDraw *>(ctx)->DrawCircle(center, radius, color);
    };
    draw.DrawSolidCircleFcn = [](b2WorldTransform xf, b2Vec2 center, float radius,
                                 b2HexColor color, void *ctx) {
        static_cast<DebugDraw *>(ctx)->DrawSolidCircle(b2TransformWorldPoint(xf, center), radius,
                                                      b2Rot_GetXAxis(xf.q), color);
    };
    draw.DrawSolidCapsuleFcn = [](b2Pos a, b2Pos b, float radius, b2HexColor color, void *ctx) {
        const b2Vec2 ends[] = {b2Vec2_zero, b2SubPos(b, a)};
        static_cast<DebugDraw *>(ctx)->DrawRoundedPolygon({a, b2Rot_identity}, ends, 2, radius, color);
    };
    draw.DrawLineFcn = [](b2Pos a, b2Pos b, b2HexColor color, void *ctx) {
        auto *renderer = static_cast<DebugDraw *>(ctx);
        renderer->DrawSegment(a, b, color);
        renderer->DrawPoint(a, 4, color);
        renderer->DrawPoint(b, 4, color);
    };
    draw.DrawPointFcn = [](b2Pos p, float size, b2HexColor color, void *ctx) {
        static_cast<DebugDraw *>(ctx)->DrawPoint(p, size, color);
    };
    draw.DrawTransformFcn = [](b2WorldTransform xf, void *ctx) {
        static_cast<DebugDraw *>(ctx)->DrawTransform(xf);
    };
    draw.DrawBoundsFcn = [](b2AABB bounds, b2HexColor color, void *ctx) {
        const auto a = bounds.lowerBound;
        const auto b = bounds.upperBound;
        const b2Vec2 corners[] = {a, {a.x, b.y}, b, {b.x, a.y}};
        static_cast<DebugDraw *>(ctx)->DrawPolygon(b2WorldTransform_identity, corners, 4, color);
    };
    b2World_Draw(world, &draw);
    if (replay && flags.testFlag(Box2DDebugDraw::Queries))
        b2Replay_DrawFrameQueries(replay, &draw, -1);
}

static QColor toQColor(b2HexColor color)
{
    return QColor::fromRgb(color);
}

QSGNode *DebugDraw::createNode(QSGGeometry *geometry, const QColor &color, QSGNode *parent)
{
    QSGFlatColorMaterial *material = new QSGFlatColorMaterial;
    material->setColor(color);

    QSGGeometryNode *node = new QSGGeometryNode;
    node->setGeometry(geometry);
    node->setFlag(QSGNode::OwnsGeometry);
    node->setMaterial(material);
    node->setFlag(QSGNode::OwnsMaterial);

    if (parent)
        parent->appendChildNode(node);
    else
        mRoot->appendChildNode(node);
    return node;
}

void DebugDraw::DrawPolygon(b2WorldTransform xf, const b2Vec2 *vertices,
                            int vertexCount,
                            b2HexColor color)
{
    Q_ASSERT(vertexCount > 1);

    // We'd use QSGGeometry::DrawLineLoop, but it's not supported in Qt 6
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(),
                                            vertexCount + 1);
    geometry->setDrawingMode(QSGGeometry::DrawLineStrip);
    geometry->setLineWidth(LINE_WIDTH);

    QSGGeometry::Point2D *points = geometry->vertexDataAsPoint2D();
    for (int i = 0; i < vertexCount; ++i) {
        QPointF point = toPixels(b2TransformWorldPoint(xf, vertices[i]));
        points[i].set(point.x(), point.y());
    }
    points[vertexCount] = points[0];

    createNode(geometry, toQColor(color));
}

void DebugDraw::DrawSolidPolygon(b2WorldTransform xf, const b2Vec2 *vertices,
                                 int vertexCount,
                                 b2HexColor color)
{
    Q_ASSERT(vertexCount > 2);

    // We'd use QSGGeometry::DrawTriangleFan, but it's not supported in Qt 6
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(),
                                            (vertexCount - 2) * 3);
    geometry->setDrawingMode(QSGGeometry::DrawTriangles);
    geometry->setLineWidth(LINE_WIDTH);

    const QPointF origin = toPixels(b2TransformWorldPoint(xf, vertices[0]));

    QSGGeometry::Point2D *points = geometry->vertexDataAsPoint2D();
    QPointF prev = toPixels(b2TransformWorldPoint(xf, vertices[1]));
    for (int i = 2; i < vertexCount; ++i) {
        const QPointF cur = toPixels(b2TransformWorldPoint(xf, vertices[i]));

        const int triangleStart = (i - 2) * 3;
        points[triangleStart].set(origin.x(), origin.y());
        points[triangleStart + 1].set(prev.x(), prev.y());
        points[triangleStart + 2].set(cur.x(), cur.y());
        prev = cur;
    }

    createNode(geometry, toQColor(color));
}

void DebugDraw::DrawRoundedPolygon(b2WorldTransform xf, const b2Vec2 *vertices, int count,
                                   float radius, b2HexColor color)
{
    // Trace an arc between adjacent outward normals. A capsule has two semicircles.
    QVarLengthArray<b2Vec2> outline;
    for (int i = 0; i < count; ++i) {
        const auto center = vertices[i];
        const auto prev = b2RightPerp(b2Sub(center, vertices[(i + count - 1) % count]));
        const auto next = b2RightPerp(b2Sub(vertices[(i + 1) % count], center));
        const float start = std::atan2(prev.y, prev.x);
        const float arc = std::atan2(std::abs(b2Cross(prev, next)), b2Dot(prev, next));
        const int steps = qMax(1, qCeil(arc * 6));
        for (int j = 0; j <= steps; ++j) {
            const float angle = start + arc * j / steps;
            outline.append(b2MulAdd(center, radius, {std::cos(angle), std::sin(angle)}));
        }
    }
    DrawSolidPolygon(xf, outline.data(), outline.size(), color);
}

void DebugDraw::DrawCircle(const b2Pos &center,
                           float radius,
                           b2HexColor color)
{
    // We'd use QSGGeometry::DrawLineLoop, but it's not supported in Qt 6
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(),
                                            CIRCLE_SEGMENTS_COUNT + 1);
    geometry->setDrawingMode(QSGGeometry::DrawLineStrip);
    geometry->setLineWidth(LINE_WIDTH);

    QPointF centerInPixels = toPixels(center);
    qreal radiusInPixels = toPixels(radius);

    QSGGeometry::Point2D *points = geometry->vertexDataAsPoint2D();
    for (int i = 0; i <= CIRCLE_SEGMENTS_COUNT; ++i) {
        const float theta = i * 2 * M_PI / CIRCLE_SEGMENTS_COUNT;
        points[i].set(centerInPixels.x() + radiusInPixels * qCos(theta),
                      centerInPixels.y() + radiusInPixels * qSin(theta));
    }

    createNode(geometry, toQColor(color));
}

void DebugDraw::DrawSolidCircle(const b2Pos &center, float radius,
                                const b2Vec2 &axis, b2HexColor color)
{
    // We'd use QSGGeometry::DrawTriangleFan, but it's not supported in Qt 6
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(),
                                            CIRCLE_SEGMENTS_COUNT * 3);
    geometry->setDrawingMode(QSGGeometry::DrawTriangles);
    geometry->setLineWidth(LINE_WIDTH);

    QPointF centerInPixels = toPixels(center);
    QPointF axisInPixels = toPixels(axis);
    qreal radiusInPixels = toPixels(radius);
    axisInPixels.setX(centerInPixels.x() + radius * axisInPixels.x());
    axisInPixels.setY(centerInPixels.y() + radius * axisInPixels.y());

    QSGGeometry::Point2D *points = geometry->vertexDataAsPoint2D();
    QSGGeometry::Point2D lastPoint;
    lastPoint.set(centerInPixels.x() + radiusInPixels,
                  centerInPixels.y());

    for (int i = 1; i <= CIRCLE_SEGMENTS_COUNT; ++i) {
        const float theta = i * 2 * M_PI / CIRCLE_SEGMENTS_COUNT;
        QSGGeometry::Point2D currentPoint;
        currentPoint.set(centerInPixels.x() + radiusInPixels * qCos(theta),
                         centerInPixels.y() + radiusInPixels * qSin(theta));

        const int triangleStart = (i - 1) * 3;
        points[triangleStart].set(centerInPixels.x(), centerInPixels.y());
        points[triangleStart + 1] = lastPoint;
        points[triangleStart + 2] = currentPoint;
        lastPoint = currentPoint;
    }
    QSGNode *node = createNode(geometry, toQColor(color));

    QSGGeometry *axisGeometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 2);
    axisGeometry->setDrawingMode(QSGGeometry::DrawLines);
    axisGeometry->setLineWidth(LINE_WIDTH);

    axisGeometry->vertexDataAsPoint2D()[0].set(centerInPixels.x(), centerInPixels.y());
    axisGeometry->vertexDataAsPoint2D()[1].set(axisInPixels.x(), axisInPixels.y());
    createNode(axisGeometry, qRgb(200, 64, 0), node);
}

void DebugDraw::DrawSegment(const b2Pos &p1,
                            const b2Pos &p2,
                            b2HexColor color)
{
    QPointF p1InPixels = toPixels(p1);
    QPointF p2InPixels = toPixels(p2);

    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 2);
    geometry->setDrawingMode(QSGGeometry::DrawLines);
    geometry->setLineWidth(LINE_WIDTH);

    geometry->vertexDataAsPoint2D()[0].set(p1InPixels.x(), p1InPixels.y());
    geometry->vertexDataAsPoint2D()[1].set(p2InPixels.x(), p2InPixels.y());

    createNode(geometry, toQColor(color));
}

void DebugDraw::DrawTransform(const b2WorldTransform &xf)
{
    QPointF p1 = toPixels(xf.p);
    QPointF p2 = toPixels(b2Rot_GetXAxis(xf.q));
    p2 = QPointF(p1.x() + mAxisScale * p2.x(),
                 p1.y() + mAxisScale * p2.y());

    QSGGeometry *geometryX = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 2);
    geometryX->setDrawingMode(QSGGeometry::DrawLines);
    geometryX->setLineWidth(LINE_WIDTH);
    geometryX->vertexDataAsPoint2D()[0].set(p1.x(), p1.y());
    geometryX->vertexDataAsPoint2D()[1].set(p2.x(), p2.y());
    createNode(geometryX,Qt::blue);

    p2 = toPixels(b2Rot_GetYAxis(xf.q));
    p2 = QPointF(p1.x() + mAxisScale * p2.x(),
                 p1.y() + mAxisScale * p2.y());

    QSGGeometry *geometryY = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 2);
    geometryY->setDrawingMode(QSGGeometry::DrawLines);
    geometryY->setLineWidth(LINE_WIDTH);
    geometryY->vertexDataAsPoint2D()[0].set(p1.x(), p1.y());
    geometryY->vertexDataAsPoint2D()[1].set(p2.x(), p2.y());

    createNode(geometryY, Qt::yellow);
}

void DebugDraw::DrawPoint(const b2Pos &p, float size, b2HexColor color)
{
    // Box2D supplies the point size in pixels. Line width doesn't size points.
    QRectF rect(0, 0, size, size);
    rect.moveCenter(toPixels(p));
    mRoot->appendChildNode(new QSGSimpleRectNode(rect, toQColor(color)));
}

void DebugDraw::setAxisScale(qreal axisScale)
{
    mAxisScale = axisScale;
}

Box2DDebugDraw::Box2DDebugDraw(QQuickItem *parent) :
    QQuickItem(parent),
    mWorld(nullptr),
    mAxisScale(0.5),
    mFlags(Shape | Joint | AABB | Pair | CenterOfMass)
{
    setFlag(QQuickItem::ItemHasContents, true);
    connect(this, &QQuickItem::visibleChanged, this, &Box2DDebugDraw::updateIfVisible);
    connect(this, &QQuickItem::opacityChanged, this, &Box2DDebugDraw::updateIfVisible);
    setWorld(Box2DWorld::defaultWorld());
}

Box2DWorld *Box2DDebugDraw::world() const
{
    return mWorld;
}

void Box2DDebugDraw::setAxisScale(qreal axisScale)
{
    if (mAxisScale != axisScale) {
        mAxisScale = axisScale;
        update();
        emit axisScaleChanged();
    }
}

void Box2DDebugDraw::setFlags(DebugFlags flags)
{
    if (mFlags != flags) {
        mFlags = flags;
        update();
        emit flagsChanged();
    }
}

void Box2DDebugDraw::setWorld(Box2DWorld *world)
{
    if (mWorld == world)
        return;

    if (mWorld)
        disconnect(mWorld, &Box2DWorld::stepped, this, &Box2DDebugDraw::updateIfVisible);

    mWorld = world;

    if (mWorld)
        connect(mWorld, &Box2DWorld::stepped, this, &Box2DDebugDraw::updateIfVisible);

    update();
    emit worldChanged();
}

Box2DReplay *Box2DDebugDraw::replay() const
{
    return mReplay;
}

void Box2DDebugDraw::setReplay(Box2DReplay *replay)
{
    if (replay == mReplay)
        return;
    if (mReplay)
        disconnect(mReplay, nullptr, this, nullptr);
    mReplay = replay;
    if (replay) {
        connect(replay, &Box2DReplay::frameChanged, this, &Box2DDebugDraw::updateIfVisible);
        connect(replay, &QObject::destroyed, this, [this] {
            update();
            emit replayChanged();
        });
    }
    update();
    emit replayChanged();
}

QSGNode *Box2DDebugDraw::updatePaintNode(QSGNode *oldNode, QQuickItem::UpdatePaintNodeData *)
{
    if (oldNode)
        delete oldNode;

    if (!mReplay && (!mWorld || B2_IS_NULL(mWorld->world())))
        return nullptr;

    QSGTransformNode *root = new QSGTransformNode;
    DebugDraw debugDraw(root, mReplay ? mReplay->pixelsPerMeter() : mWorld->pixelsPerMeter());
    debugDraw.setAxisScale(mAxisScale);
    // Joint extras ask Box2D for torque on every joint. Its 3.2.0
    // implementation asserts for mover and pogo joints. Replay worlds
    // have no QML joint list to check, so omit extras there as well.
    auto flags = mFlags;
    if (mReplay || mWorld->mCharacterJointCount > 0)
        flags.setFlag(JointExtras, false);
    debugDraw.draw(flags, mReplay ? mReplay->world() : mWorld->world(),
                   mReplay ? mReplay->replay() : nullptr);
    return root;
}

void Box2DDebugDraw::updateIfVisible()
{
    if (isVisible() && opacity() > 0)
        update();
}

#include "moc_box2ddebugdraw.cpp"
