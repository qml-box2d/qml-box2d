// SPDX-License-Identifier: Zlib

#include "box2dreplay.h"

#include "box2dworld.h"

#include <utility>

// Replaying into a separate world keeps live QML objects and their native
// user data intact. Only accept bytes captured by this plugin.
Box2DReplay::Box2DReplay(const Box2DWorld &source, QByteArray data, bool snapshot)
    : mData(std::move(data))
    , mPixelsPerMeter(source.pixelsPerMeter())
    , mTimeStep(source.timeStep())
    , mSubStepCount(source.subStepCount())
{
    if (snapshot) {
        const auto *image = reinterpret_cast<const uint8_t *>(mData.constData());
        mSnapshotWorld = b2CreateWorldFromSnapshot(image, mData.size(), 1);
    } else {
        mReplay = b2CreateReplay(mData.constData(), mData.size(), 1);
    }
}

Box2DReplay::~Box2DReplay()
{
    if (mReplay)
        b2DestroyReplay(mReplay);
    if (B2_IS_NON_NULL(mSnapshotWorld))
        b2DestroyWorld(mSnapshotWorld);
}

b2WorldId Box2DReplay::world() const
{
    return mReplay ? b2Replay_GetWorldId(mReplay) : mSnapshotWorld;
}

int Box2DReplay::frame() const
{
    return mReplay ? b2Replay_GetFrame(mReplay) : mFrame;
}

int Box2DReplay::frameCount() const
{
    return mReplay ? b2Replay_GetInfo(mReplay).frameCount : 0;
}

int Box2DReplay::queryCount() const
{
    return mReplay ? b2Replay_GetFrameQueryCount(mReplay) : 0;
}

bool Box2DReplay::step()
{
    if (mReplay) {
        if (!b2Replay_StepFrame(mReplay))
            return false;
    } else {
        b2World_Step(mSnapshotWorld, mTimeStep, mSubStepCount);
        ++mFrame;
    }
    emit frameChanged();
    return true;
}

void Box2DReplay::restart()
{
    if (mReplay) {
        b2Replay_Restart(mReplay);
    } else {
        const auto *image = reinterpret_cast<const uint8_t *>(mData.constData());
        b2World_RestoreFromSnapshot(mSnapshotWorld, image, mData.size());
        mFrame = 0;
    }
    emit frameChanged();
}

void Box2DReplay::seekFrame(int frame)
{
    if (!mReplay)
        return;
    b2Replay_SeekFrame(mReplay, frame);
    emit frameChanged();
}

QString Box2DReplay::getStateHash() const
{
    return QString::number(b2World_GetStateHash(world()), 16);
}
