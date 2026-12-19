/*
 * box2draycast.cpp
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

#include "box2draycast.h"

#include "box2dfixture.h"
#include "box2dworld.h"

#include <utility>

Box2DRayCast::Box2DRayCast(QObject *parent) :
    QObject(parent),
    mMaxFraction(-1.0f)
{
}

void Box2DRayCast::cast(Box2DWorld &world, b2Pos origin, b2Vec2 translation,
                        b2QueryFilter query, const b2ShapeProxy *proxy)
{
    // Do not invoke QML while Box2D is traversing the broad phase.
    struct Hit {
        b2ShapeId shape;
        b2Pos point;
        b2Vec2 normal;
        float fraction;
    };
    QList<Hit> hits;
    auto collect = [](b2ShapeId shape, b2Pos point, b2Vec2 normal, float fraction, void *data) {
        static_cast<QList<Hit> *>(data)->append({shape, point, normal, fraction});
        return 1.0f;
    };
    if (proxy)
        b2World_CastShape(world.world(), origin, proxy, translation, query, collect, &hits);
    else
        b2World_CastRay(world.world(), origin, translation, query, collect, &hits);

    float limit = 1;
    for (const Hit &hit : std::as_const(hits)) {
        auto *fixture = toBox2DFixture(hit.shape);
        if (!fixture || hit.fraction > limit)
            continue;
        mMaxFraction = -1;
        emit fixtureReported(fixture, world.toPixels(hit.point), invertY(hit.normal), hit.fraction);
        if (mMaxFraction == 0)
            break;
        if (mMaxFraction > 0)
            limit = qMin(limit, mMaxFraction);
    }
}
