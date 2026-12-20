// SPDX-License-Identifier: Zlib

#ifndef BOX2DREPLAY_H
#define BOX2DREPLAY_H

#include <QtQml/qqmlregistration.h>
#include <QByteArray>
#include <QObject>

#include <box2d/box2d.h>

class Box2DWorld;

class Box2DReplay : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Replay)
    QML_UNCREATABLE("Use World.stopRecording() or World.snapshot()")

    Q_PROPERTY(bool snapshot READ isSnapshot CONSTANT)
    Q_PROPERTY(int frame READ frame NOTIFY frameChanged)
    Q_PROPERTY(int frameCount READ frameCount CONSTANT)
    Q_PROPERTY(int queryCount READ queryCount NOTIFY frameChanged)
    Q_PROPERTY(QByteArray data READ data CONSTANT)

public:
    ~Box2DReplay() override;

    bool isSnapshot() const { return !mReplay; }
    int frame() const;
    int frameCount() const;
    int queryCount() const;
    QByteArray data() const { return mData; }

    Q_INVOKABLE bool step();
    Q_INVOKABLE void restart();
    Q_INVOKABLE void seekFrame(int frame);
    Q_INVOKABLE QString getStateHash() const;

    float pixelsPerMeter() const { return mPixelsPerMeter; }
    b2WorldId world() const;
    b2Replay *replay() const { return mReplay; }

signals:
    void frameChanged();

private:
    friend class Box2DWorld;
    Box2DReplay(const Box2DWorld &source, QByteArray data, bool snapshot);

    QByteArray mData;
    b2Replay *mReplay = nullptr;
    b2WorldId mSnapshotWorld = {};
    float mPixelsPerMeter;
    float mTimeStep;
    int mSubStepCount;
    int mFrame = 0;
};

#endif // BOX2DREPLAY_H
