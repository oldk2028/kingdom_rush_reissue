#ifndef EARTHQUAKE_SMOKE_H
#define EARTHQUAKE_SMOKE_H

#include "Bullet/Bullet.h"

#include <QPixmap>
#include <QPointer>
#include <QVector>

class QGraphicsPixmapItem;

class EarthquakeSmoke : public Bullet
{
public:
    explicit EarthquakeSmoke(QGraphicsItem *parent = nullptr);

    void shoot() override;
    void setPaused(bool paused) override;

private:
    void advanceFrame();
    QPixmap fallbackPixmap() const;
    void applyFrameToAll(const QPixmap &pixmap);

private:
    QVector<QGraphicsPixmapItem *> m_smokes;
    QVector<QPixmap> m_frames;
    int m_frameIndex;
    int m_intervalMs;
    QTimer m_animationTimer;
    bool m_animationTimerWasActiveBeforePause;
};

#endif
